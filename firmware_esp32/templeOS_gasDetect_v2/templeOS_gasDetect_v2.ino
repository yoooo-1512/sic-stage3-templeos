// templeOS Smart Gas Detector
// Library: Adafruit GFX, Adafruit SSD1306, DHT sensor library, PubSubClient

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
#include "model_gas.h"
#include "konfigurasi.h"

#if PAKAI_WIFI
#include <WiFi.h>
#include <PubSubClient.h>
#endif

#define PIN_MQ2         34
#define PIN_DHT         4
#define DHTTYPE         DHT11

#define PIN_LED_HIJAU   23
#define PIN_LED_KUNING  5
#define PIN_LED_MERAH   19
#define PIN_BUZZER      26

#define SCREEN_WIDTH    128
#define SCREEN_HEIGHT   64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

DHT dht(PIN_DHT, DHTTYPE);

// 1 = cetak baris debug ADC mentah ("# ADC ...") tiap detik di Serial Monitor.
// Baris diawali '#' supaya tidak dianggap data JSON oleh dashboard.
#define DEBUG_ADC 1

// MQ-2 butuh pemanasan setelah dinyalakan. Selama waktu ini nilainya belum valid
// (sering 0 lalu melonjak), jadi AI & alarm ditahan dulu. Isi 0 untuk mematikan.
const unsigned long PEMANASAN_MS = 60000;

float gas_ema         = 0.0f;
bool ema_siap         = false;
int gas_terakhir      = 0;
int adc_min_terakhir  = 0;
int adc_max_terakhir  = 0;
float suhu_terakhir   = 30.0f;
float rh_terakhir     = 60.0f;
int status_ai         = 0;

// Tahan alarm: status naik langsung diikuti, status turun baru diikuti
// setelah prediksi yang lebih rendah bertahan selama TAHAN_TURUN_MS.
const unsigned long TAHAN_TURUN_MS = 3000;
unsigned long waktu_mulai_turun    = 0;
bool sedang_turun                  = false;

unsigned long waktu_mq2_sebelumnya    = 0;
unsigned long waktu_dht_sebelumnya    = 0;
unsigned long waktu_oled_sebelumnya   = 0;
unsigned long waktu_kirim_sebelumnya  = 0;
unsigned long waktu_buzzer_sebelumnya = 0;

const unsigned long INTERVAL_MQ2   = 100;
const unsigned long INTERVAL_DHT   = 2000;
const unsigned long INTERVAL_OLED  = 200;
const unsigned long INTERVAL_KIRIM = 1000;

bool fase_animasi = false;
bool bunyi_buzzer = false;

// Kecerahan LED hijau & kuning (0-255). Makin kecil makin hemat daya.
const int KECERAHAN_LED = 60;

const char* NAMA_STATUS[] = {"AMAN", "WASPADA", "BAHAYA"};
unsigned long boot_id = 0;   // beda tiap ESP32 menyala, dipakai dashboard untuk anti data ganda
unsigned long seq     = 0;

// WiFi & MQTT berjalan di core 0, terpisah dari sensor & alarm di core 1,
// sehingga WiFi/broker/internet mati tidak membuat alarm tertunda.
#if PAKAI_WIFI
struct DataSensor {
  int gas;
  float suhu;
  float rh;
  int status;
  unsigned long seq;
};

WiFiClient espClient;
PubSubClient client(espClient);
QueueHandle_t kotakData;
volatile bool mqtt_ok = false;

void setup_wifi() {
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.setSleep(true);
  WiFi.begin(ssid, password);
  // Jika [M] tidak muncul karena sinyal lemah, naikkan ke WIFI_POWER_11dBm / WIFI_POWER_15dBm.
  WiFi.setTxPower(WIFI_POWER_8_5dBm);
}

void reconnect() {
  String clientId = "ESP32GAS-" + String(boot_id, HEX) + String(random(0xffff), HEX);
  // Last Will: broker mengirim "offline" otomatis jika ESP32 mati mendadak
  if (client.connect(clientId.c_str(), topic_koneksi, 0, true, "offline")) {
    client.publish(topic_koneksi, "online", true);
  }
}

void kirimMqtt(DataSensor d) {
  char teks[16];
  snprintf(teks, sizeof(teks), "%d", d.gas);
  client.publish(topic_adc, teks);

  dtostrf(d.gas * 100.0 / 4095.0, 1, 2, teks);
  client.publish(topic_persentase, teks);

  client.publish(topic_status, NAMA_STATUS[d.status]);

  dtostrf(d.suhu, 1, 1, teks);
  client.publish(topic_suhu, teks);

  snprintf(teks, sizeof(teks), "%.0f", d.rh);
  client.publish(topic_kelembapan, teks);

  char json[200];
  snprintf(json, sizeof(json),
           "{\"boot\":%lu,\"seq\":%lu,\"gas\":%d,\"suhu\":%.1f,\"rh\":%.0f,\"status\":%d,\"label\":\"%s\"}",
           boot_id, d.seq, d.gas, d.suhu, d.rh, d.status, NAMA_STATUS[d.status]);
  client.publish(topic_data, json);
}

void tugasMqtt(void *parameter) {
  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
  client.setBufferSize(512);
  client.setSocketTimeout(3);

  unsigned long waktuCoba = 0;
  DataSensor data;
  for (;;) {
    if (WiFi.status() == WL_CONNECTED) {
      if (!client.connected() && millis() - waktuCoba > 5000) {
        waktuCoba = millis();
        reconnect();
      }
      client.loop();
    }
    mqtt_ok = client.connected();

    if (xQueueReceive(kotakData, &data, pdMS_TO_TICKS(100)) == pdTRUE && client.connected()) {
      kirimMqtt(data);
    }
  }
}
#endif

// Ambil 31 sampel, urutkan, lalu rata-rata 11 sampel tengah (trimmed mean).
// Sampel ekstrem 0 / 4095 akibat derau (WiFi, kabel longgar) dibuang,
// jadi satu lonjakan sesaat tidak langsung membuat nilai melompat.
// Setelah itu tetap dihaluskan dengan EMA seperti sebelumnya.
const int JUMLAH_SAMPEL = 31;
const int SAMPEL_TENGAH = 11;

int bacaGasStabil() {
  int sampel[JUMLAH_SAMPEL];
  for (int i = 0; i < JUMLAH_SAMPEL; i++) {
    sampel[i] = analogRead(PIN_MQ2);
    delayMicroseconds(300);
  }

  // insertion sort (31 data, cepat)
  for (int i = 1; i < JUMLAH_SAMPEL; i++) {
    int kunci = sampel[i];
    int j = i - 1;
    while (j >= 0 && sampel[j] > kunci) {
      sampel[j + 1] = sampel[j];
      j--;
    }
    sampel[j + 1] = kunci;
  }
  adc_min_terakhir = sampel[0];
  adc_max_terakhir = sampel[JUMLAH_SAMPEL - 1];

  int awal = (JUMLAH_SAMPEL - SAMPEL_TENGAH) / 2;
  long total = 0;
  for (int i = awal; i < awal + SAMPEL_TENGAH; i++) total += sampel[i];
  float rata_baru = (float)total / SAMPEL_TENGAH;

  if (!ema_siap) {
    gas_ema = rata_baru;
    ema_siap = true;
  } else {
    gas_ema = (0.40f * gas_ema) + (0.60f * rata_baru);
  }

  return (int)(gas_ema + 0.5f);
}

int stabilkanStatus(int prediksi, unsigned long sekarang) {
  if (prediksi >= status_ai) {
    sedang_turun = false;
    return prediksi;
  }
  if (!sedang_turun) {
    sedang_turun = true;
    waktu_mulai_turun = sekarang;
  }
  if (sekarang - waktu_mulai_turun >= TAHAN_TURUN_MS) {
    sedang_turun = false;
    return prediksi;
  }
  return status_ai;
}

bool sedangPemanasan() {
  return millis() < PEMANASAN_MS;
}

// status_kode: 0 = AMAN, 1 = WASPADA, 2 = BAHAYA
void gambarWajahRobot(int status_kode, bool kedip) {
  display.drawLine(28, 13, 28, 17, SSD1306_WHITE);
  if (status_kode == 0 || kedip) {
    display.fillCircle(28, 13, 2, SSD1306_WHITE);
  } else {
    display.drawCircle(28, 13, 2, SSD1306_WHITE);
  }

  display.drawRoundRect(4, 17, 48, 44, 6, SSD1306_WHITE);
  display.fillRect(1, 32, 3, 12, SSD1306_WHITE);
  display.fillRect(52, 32, 3, 12, SSD1306_WHITE);

  if (status_kode == 0) {
    display.drawLine(14, 32, 18, 28, SSD1306_WHITE);
    display.drawLine(18, 28, 22, 32, SSD1306_WHITE);
    display.drawLine(34, 32, 38, 28, SSD1306_WHITE);
    display.drawLine(38, 28, 42, 32, SSD1306_WHITE);

    display.drawLine(18, 46, 22, 50, SSD1306_WHITE);
    display.drawLine(22, 50, 34, 50, SSD1306_WHITE);
    display.drawLine(34, 50, 38, 46, SSD1306_WHITE);

  } else if (status_kode == 1) {
    display.drawLine(13, 24, 22, 26, SSD1306_WHITE);
    display.drawLine(34, 26, 43, 24, SSD1306_WHITE);

    display.drawCircle(18, 32, 4, SSD1306_WHITE);
    display.fillCircle(18, 32, 1, SSD1306_WHITE);
    display.drawCircle(38, 32, 4, SSD1306_WHITE);
    display.fillCircle(38, 32, 1, SSD1306_WHITE);

    display.drawLine(16, 48, 22, 46, SSD1306_WHITE);
    display.drawLine(22, 46, 28, 49, SSD1306_WHITE);
    display.drawLine(28, 49, 34, 46, SSD1306_WHITE);
    display.drawLine(34, 46, 40, 48, SSD1306_WHITE);

  } else {
    if (kedip) {
      display.drawLine(14, 27, 22, 35, SSD1306_WHITE);
      display.drawLine(22, 27, 14, 35, SSD1306_WHITE);
      display.drawLine(34, 27, 42, 35, SSD1306_WHITE);
      display.drawLine(42, 27, 34, 35, SSD1306_WHITE);
    } else {
      display.drawCircle(18, 31, 5, SSD1306_WHITE);
      display.drawCircle(38, 31, 5, SSD1306_WHITE);
    }

    display.drawRoundRect(19, 43, 18, 11, 3, SSD1306_WHITE);
    display.drawLine(23, 48, 33, 48, SSD1306_WHITE);
  }
}

void setup() {
  // setCpuFrequencyMhz(80) DIHAPUS: kode versi semalam (yang ADC-nya normal)
  // berjalan di 240 MHz default. Kembalikan kondisi itu dulu supaya ADC sama
  // seperti saat dataset direkam. Boleh diaktifkan lagi nanti kalau sudah terbukti aman.

  Serial.begin(115200);
  delay(300);

  // ADC: 12 bit (0 - 4095) + atenuasi 11 dB (rentang ~0 - 3,1 V), sama seperti dataset latih
  analogReadResolution(12);
  analogSetPinAttenuation(PIN_MQ2, ADC_11db);

  pinMode(PIN_LED_HIJAU, OUTPUT);
  pinMode(PIN_LED_KUNING, OUTPUT);
  pinMode(PIN_LED_MERAH, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);

  analogWrite(PIN_LED_HIJAU, KECERAHAN_LED);
  analogWrite(PIN_LED_KUNING, 0);
  analogWrite(PIN_LED_MERAH, 0);
  digitalWrite(PIN_BUZZER, LOW);

  dht.begin();

  // I2C eksplisit: SDA = GPIO21, SCL = GPIO22
  Wire.begin(21, 22);
  delay(250);

  // Cari alamat OLED otomatis (0x3C atau 0x3D)
  uint8_t alamat_oled = 0;
  for (uint8_t a = 0x3C; a <= 0x3D; a++) {
    Wire.beginTransmission(a);
    if (Wire.endTransmission() == 0) { alamat_oled = a; break; }
  }

  while (alamat_oled == 0 || !display.begin(SSD1306_SWITCHCAPVCC, alamat_oled)) {
    Serial.println(F("# Gagal inisialisasi OLED SSD1306! Coba lagi..."));
    analogWrite(PIN_LED_MERAH, 255); delay(300);   // LED merah kedip = OLED error
    analogWrite(PIN_LED_MERAH, 0);   delay(700);
    for (uint8_t a = 0x3C; a <= 0x3D && alamat_oled == 0; a++) {
      Wire.beginTransmission(a);
      if (Wire.endTransmission() == 0) alamat_oled = a;
    }
  }
  Serial.printf("# OLED OK di alamat 0x%02X\n", alamat_oled);
  Wire.setClock(400000);

  // Jangan pakai display.dim(true) (kontras 0 -> layar bisa hitam total)
  display.ssd1306_command(SSD1306_SETCONTRAST);
  display.ssd1306_command(0x40);   // 0x01 (redup) ... 0xFF (terang)

  // Bacaan awal
  float t_awal = dht.readTemperature();
  float h_awal = dht.readHumidity();
  if (!isnan(t_awal)) suhu_terakhir = t_awal;
  if (!isnan(h_awal)) rh_terakhir   = h_awal;
  gas_terakhir = bacaGasStabil();

  boot_id = micros() ^ ((unsigned long)gas_terakhir << 16);

#if PAKAI_WIFI
  kotakData = xQueueCreate(1, sizeof(DataSensor));
  xTaskCreatePinnedToCore(tugasMqtt, "mqtt", 8192, NULL, 1, NULL, 0);
#endif
}

void loop() {
  unsigned long sekarang = millis();
  bool pemanasan = sedangPemanasan();

  if (sekarang - waktu_mq2_sebelumnya >= INTERVAL_MQ2) {
    waktu_mq2_sebelumnya = sekarang;

    gas_terakhir = bacaGasStabil();

    if (pemanasan) {
      // Sensor belum stabil: jangan percaya prediksi, tahan di AMAN
      status_ai = 0;
      sedang_turun = false;
    } else {
      int prediksi = predict_gas((float)gas_terakhir, suhu_terakhir, rh_terakhir);
      status_ai = stabilkanStatus(prediksi, sekarang);
    }

    // LED merah saat BAHAYA tetap terang penuh agar mencolok
    analogWrite(PIN_LED_HIJAU,  status_ai == 0 ? KECERAHAN_LED : 0);
    analogWrite(PIN_LED_KUNING, status_ai == 1 ? KECERAHAN_LED : 0);
    analogWrite(PIN_LED_MERAH,  status_ai == 2 ? 255 : 0);
  }

  // Buzzer: WASPADA tiap 500 ms, BAHAYA tiap 100 ms
  if (status_ai == 0) {
    bunyi_buzzer = false;
    digitalWrite(PIN_BUZZER, LOW);
  } else {
    unsigned long jeda_buzzer = (status_ai == 1) ? 500 : 100;
    if (sekarang - waktu_buzzer_sebelumnya >= jeda_buzzer) {
      waktu_buzzer_sebelumnya = sekarang;
      bunyi_buzzer = !bunyi_buzzer;
      digitalWrite(PIN_BUZZER, bunyi_buzzer ? HIGH : LOW);
    }
  }

  if (sekarang - waktu_dht_sebelumnya >= INTERVAL_DHT) {
    waktu_dht_sebelumnya = sekarang;
    float suhu_baca = dht.readTemperature();
    float rh_baca   = dht.readHumidity();
    if (!isnan(suhu_baca)) suhu_terakhir = suhu_baca;
    if (!isnan(rh_baca))   rh_terakhir   = rh_baca;
  }

  if (sekarang - waktu_oled_sebelumnya >= INTERVAL_OLED) {
    waktu_oled_sebelumnya = sekarang;
    fase_animasi = !fase_animasi;

    const char* label_status = NAMA_STATUS[status_ai];

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(0, 1);
    display.print(F("templeOS"));
    display.setCursor(74, 1);
    display.print(F("AI:ON"));
#if PAKAI_WIFI
    display.setCursor(110, 1);
    display.print(mqtt_ok ? "[M]" : " - ");   // [M] = terhubung ke broker MQTT
#endif
    display.drawLine(0, 11, 127, 11, SSD1306_WHITE);

    gambarWajahRobot(status_ai, fase_animasi);

    if (pemanasan) {
      // Tampilkan hitung mundur pemanasan MQ-2
      display.setCursor(59, 17);
      display.print(F("WARMUP "));
      display.print((PEMANASAN_MS - sekarang) / 1000 + 1);
      display.print(F("s"));
    } else if (status_ai == 2 && fase_animasi) {
      display.fillRect(58, 15, 68, 11, SSD1306_WHITE);
      display.setTextColor(SSD1306_BLACK);
      display.setCursor(61, 17);
      display.print(label_status);
      display.setTextColor(SSD1306_WHITE);
    } else {
      display.setCursor(59, 17);
      display.print(label_status);
    }

    display.setCursor(59, 31);
    display.print(F("Gas :"));
    display.print(gas_terakhir);

    display.setCursor(59, 42);
    display.print(F("Suhu:"));
    display.print(suhu_terakhir, 1);
    display.print(F("C"));

    display.setCursor(59, 53);
    display.print(F("RH  :"));
    display.print((int)rh_terakhir);
    display.print(F("%"));

    display.display();
  }

  if (sekarang - waktu_kirim_sebelumnya >= INTERVAL_KIRIM) {
    waktu_kirim_sebelumnya = sekarang;
    seq++;

#if DEBUG_ADC
    // Data mentah 31 sampel terakhir: kalau min=0 & max=4095 berarti sinyal
    // loncat-loncat (kabel AO longgar / GND tidak menyatu / tegangan AO > 3,3 V).
    Serial.printf("# ADC min=%d max=%d hasil=%d  (~%d mV)\n",
                  adc_min_terakhir, adc_max_terakhir, gas_terakhir,
                  analogReadMilliVolts(PIN_MQ2));
#endif

    Serial.printf("{\"boot\":%lu,\"seq\":%lu,\"gas\":%d,\"suhu\":%.1f,\"rh\":%.0f,\"status\":%d,\"label\":\"%s\"}\n",
                  boot_id, seq, gas_terakhir, suhu_terakhir, rh_terakhir, status_ai,
                  NAMA_STATUS[status_ai]);

#if PAKAI_WIFI
    DataSensor paket = {gas_terakhir, suhu_terakhir, rh_terakhir, status_ai, seq};
    xQueueOverwrite(kotakData, &paket);
#endif
  }

  delay(5);   // beri CPU jeda singkat agar tidak berputar 100%
}
