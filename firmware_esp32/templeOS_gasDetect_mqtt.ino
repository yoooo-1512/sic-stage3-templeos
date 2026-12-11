// Kode Utama Smart Gas Detector AI (First-Time WiFi Setup + MQ-2 + DHT11 + OLED + LED + Buzzer + MQTT)
// File pendukung wajib dalam 1 folder: "konfigurasi.h", "model_gas.h", dan "portal_html.h"
//
// Alur inti (berjalan lokal di ESP32, TIDAK butuh Wi-Fi/internet/broker):
//   MQ-2 + DHT11 -> validasi -> predict_gas() (Random Forest, model_gas.h) -> LED/buzzer/OLED -> JSON USB Serial
// Wi-Fi, portal setup (templeOS-Setup), dan MQTT hanya jalur tambahan dan dikelola non-blocking
// (Wi-Fi/portal dan MQTT masing-masing di task FreeRTOS core 0), sehingga putusnya Wi-Fi/broker
// tidak menghentikan deteksi. File pendukung: "portal_html.h" (halaman portal).
#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <ESPmDNS.h>
#include <Preferences.h>
#include <PubSubClient.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

#include "konfigurasi.h"
#include "model_gas.h"
#include "portal_html.h"

#ifndef PAKAI_WIFI
#define PAKAI_WIFI 1
#endif

#define PIN_MQ2         34
#define PIN_DHT         4
#define TIPE_DHT        DHT11
#define PIN_TOMBOL_BOOT 0   // Tombol BOOT ESP32: tekan = buka portal + tampilkan sandi di OLED 30 dtk, tahan 10 dtk = hapus Wi-Fi

#define PIN_LED_HIJAU   23
#define PIN_LED_KUNING  5
#define PIN_LED_MERAH   19
#define PIN_BUZZER      26

#define SCREEN_WIDTH    128
#define SCREEN_HEIGHT   64
#define OLED_ADDR       0x3C

const char* mqtt_client_id = "ESP32_SmartGas_TempleOS";
const char* ap_setup_ssid  = "templeOS-Setup";

// Durasi pemanasan awal sensor MQ-2 sebelum deteksi aktif (120 detik = 2 menit)
const int WAKTU_PREHEAT_DETIK = 60;

// Interval pengiriman data MQTT & Serial JSON ke dashboard serta jeda reconnect
const unsigned long INTERVAL_KIRIM_DATA     = 500;
const unsigned long INTERVAL_RECONNECT_MQTT = 5000;
const unsigned long INTERVAL_RECONNECT_WIFI = 15000;

// Validasi sensor (bukan penentu kelas gas; kelas tetap dari model_gas.h)
// - DHT11 dianggap tidak valid jika tidak ada pembacaan sukses selama 15 detik.
// - MQ-2 dianggap tidak terbaca jika rata-rata ADC mentah < 50 selama 3 pembacaan berturut-turut.
//   Saat udara bersih sensor ini terbaca ~1149, jadi nilai ~0 berarti kabel AO/daya MQ-2 terlepas.
const unsigned long BATAS_UMUR_DHT_MS = 15000;
const float BATAS_ADC_MQ2_PUTUS       = 50.0f;
const int   JUMLAH_BACA_MQ2_PUTUS     = 3;

// Kode status internal untuk aktuator/OLED saat tidak ada prediksi yang sah (sensor MQ-2 gagal).
const int STATUS_SENSOR_ERROR = -1;

WiFiClient espClient;
PubSubClient mqtt(espClient);
Preferences prefs;

DHT dht(PIN_DHT, TIPE_DHT);
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Titik nol udara bersih sensor baru (~1149 + sedikit toleransi noise)
const float BASELINE_UDARA_BERSIH = 1149.0f;

float gas_ema = 0.0f;
bool ema_siap = false;

// Penyimpan nilai terakhir DHT11 (karena DHT11 idealnya dibaca tiap 2 detik)
float suhu_c = NAN;
float kelembapan_rh = NAN;
unsigned long waktu_baca_dht = 0;
unsigned long waktu_dht_valid = 0;   // millis() pembacaan DHT11 sukses terakhir (0 = belum pernah)

// Status validitas MQ-2
float gas_mentah_rata = 0.0f;        // rata-rata ADC mentah pembacaan terakhir (sebelum kalibrasi nol)
int hitung_mq2_putus = 0;
uint8_t hitung_kedip_error = 0;

// Status Wi-Fi non-blocking (dikelola task portal di core 0)
volatile bool portal_wifi_aktif = false;   // true selama AP setup/pemulihan terbuka
bool wifi_terhubung_sebelumnya = false;
unsigned long waktu_coba_wifi = 0;
bool oled_ok = false;                      // false bila OLED tidak terdeteksi
unsigned long waktu_tampil_info = 0;       // layar kode setup/info tampil sampai millis() ini
// Layar info Wi-Fi (nama AP + sandi) di OLED: sementara saja (boot / setelah BOOT ditekan).
// Layar info Wi-Fi hanya tampil SEMENTARA (saat boot & setelah tombol BOOT ditekan), bukan terus-menerus.
bool perluLayarSetup() { return portal_wifi_aktif && millis() < waktu_tampil_info; }
volatile bool mode_usb = false;   // true bila Wi-Fi putus >= 60 dtk: komunikasi data beralih ke Serial USB
bool boot_tahan_10 = false;
int terakhir_status = 0;                   // nilai terakhir loop() untuk layar setup instan
int terakhir_gas = 0;
float terakhir_suhu = NAN;

#if PAKAI_WIFI
// Paket telemetri yang diserahkan loop() ke task MQTT (core 0).
// MQTT berjalan di task terpisah agar connect/reconnect yang blocking (DNS/TCP ke broker)
// tidak pernah menghentikan pembacaan sensor, inferensi, OLED, LED, dan buzzer di loop().
struct PaketMQTT {
  char data[240];
  char status[16];
  char persen[12];
  char adc[12];
  char suhu[12];
  char rh[12];
};
PaketMQTT paket_mqtt;
volatile bool paket_mqtt_baru = false;
volatile bool mqtt_terhubung = false;
portMUX_TYPE kunci_paket_mqtt = portMUX_INITIALIZER_UNLOCKED;
#endif

// Variabel telemetri, status aktuator, dan penerimaan perintah Serial
uint32_t boot_id = 0;
unsigned long seq_num = 0;
unsigned long waktu_kirim_data = 0;
unsigned long waktu_tekan_boot = 0;
bool status_beep_waspada = false;
String buffer_serial = "";

// 30x oversampling + EMA + kalibrasi titik nol agar ruangan normal terbaca 0
int bacaGasStabil() {
  long total = 0;
  for (int i = 0; i < 30; i++) {
    total += analogRead(PIN_MQ2);
    delayMicroseconds(300);
  }

  float rata_baru = (float)total / 30.0f;
  gas_mentah_rata = rata_baru;

  if (!ema_siap) {
    gas_ema = rata_baru;
    ema_siap = true;
  } else {
    // Responsif: naik/turun hampir langsung mengikuti sensor (dulu 0.60 sehingga nilai turun bertahap)
    gas_ema = (0.15f * gas_ema) + (0.85f * rata_baru);
  }

  if (gas_ema <= BASELINE_UDARA_BERSIH) {
    return 0;
  }

  float gas_terskala = ((gas_ema - BASELINE_UDARA_BERSIH) * 4095.0f) / (4095.0f - BASELINE_UDARA_BERSIH);
  return constrain((int)(gas_terskala + 0.5f), 0, 4095);
}

void perbaruiDHT11() {
  if (millis() - waktu_baca_dht >= 2000 || waktu_baca_dht == 0) {
    waktu_baca_dht = millis();
    float t = dht.readTemperature();
    float h = dht.readHumidity();

    // Validasi rentang fisik DHT11 (0-50 C, 20-95 %RH; diberi sedikit toleransi)
    if (!isnan(t) && !isnan(h) && t > -10.0f && t < 70.0f && h >= 0.0f && h <= 100.0f) {
      suhu_c = t;
      kelembapan_rh = h;
      waktu_dht_valid = millis();
    }
  }
}

// true jika ada pembacaan DHT11 sukses dalam BATAS_UMUR_DHT_MS terakhir
bool dhtValid() {
  return waktu_dht_valid != 0 && (millis() - waktu_dht_valid) <= BATAS_UMUR_DHT_MS;
}

// Memperbarui status MQ-2: tidak terbaca jika ADC mentah ~0 beberapa kali berturut-turut
bool mq2Valid() {
  if (gas_mentah_rata < BATAS_ADC_MQ2_PUTUS) {
    if (hitung_mq2_putus < JUMLAH_BACA_MQ2_PUTUS) hitung_mq2_putus++;
  } else {
    hitung_mq2_putus = 0;
  }
  return hitung_mq2_putus < JUMLAH_BACA_MQ2_PUTUS;
}

// Inferensi saat DHT11 tidak valid.
// Model Random Forest (model_gas.h) memakai 3 fitur: gas, suhu, kelembapan. Mengisi suhu/RH dengan
// satu nilai karangan (dulu 30 C / 65 %) membuat model TIDAK PERNAH menghasilkan BAHAYA, karena di
// dataset semua data BAHAYA terekam pada suhu >= 32.3 C. Agar sensor yang gagal tidak menghasilkan
// status aman/rendah yang keliru, model dijalankan pada beberapa titik suhu/RH dalam rentang dataset
// (suhu 25.9-37.4 C, RH 48-80 %) dan kelas paling berbahaya yang dipilih. Kelas tetap 100% keluaran model.
int prediksiTanpaDHT(float gas) {
  const float GRID_SUHU[] = {26.0f, 28.0f, 30.0f, 32.0f, 34.0f, 36.0f};
  const float GRID_RH[]   = {48.0f, 56.0f, 64.0f, 72.0f, 80.0f};
  int kelas_maks = 0;
  for (float t : GRID_SUHU) {
    for (float h : GRID_RH) {
      int k = predict_gas(gas, t, h);
      if (k > kelas_maks) kelas_maks = k;
      if (kelas_maks == 2) return 2;
    }
  }
  return kelas_maks;
}

// ============================================================================
// WI-FI MANAGER templeOS - portal lokal + penyimpanan multi-jaringan (NVS)
//
// Arsitektur (lihat juga portal_html.h):
//  * Setup/Recovery Mode : ESP32 membuka AP "templeOS-Setup" (TERBUKA, tanpa password panjang) + DNS
//    captive portal -> halaman setup di http://192.168.4.1. Perubahan Wi-Fi wajib kode 8 angka (klien AP: sandi WPA2)
//    yang tampil di OLED (hanya orang di dekat alat yang bisa membacanya).
//  * Connected Mode      : web server yang sama tetap hidup di IP rumah / http://templeos.local
//    (perubahan Wi-Fi juga wajib kode).
//  * Semua pekerjaan Wi-Fi/web berjalan di task FreeRTOS terpisah (core 0), SAMA seperti task MQTT.
//    loop() di core 1 (sensor -> model -> aktuator -> OLED -> Serial) tidak pernah menunggu portal.
//  * Kredensial: hanya disimpan SETELAH koneksi berhasil; jaringan lama tidak dihapus bila yang baru
//    gagal; password tidak pernah dikirim ke browser dan tidak pernah dicetak ke Serial/log.
// ============================================================================
#if PAKAI_WIFI

#define MAKS_JARINGAN 5
#ifndef PORTAL_BUTUH_KODE
#define PORTAL_BUTUH_KODE 1      // 1 = akses lewat jaringan rumah wajib kode setup; 0 = tanpa kode
#endif
#define FW_VERSI "portal-1.0"
#define HOSTNAME_PERANGKAT "templeos"

const unsigned long BATAS_KANDIDAT_MS  = 15000;    // batas waktu satu percobaan koneksi baru
const unsigned long BATAS_PEMULIHAN_MS = 10000;   // belum terhubung 10 dtk -> AP setup dibuka (dan tetap terbuka selama belum terhubung)
const unsigned long BATAS_IDLE_AP_MS   = 600000;   // AP ditutup bila 10 menit tanpa akses (hanya jika sudah ada jaringan tersimpan)
const unsigned long JEDA_TUTUP_AP_MS   = 25000;    // AP tetap hidup sebentar setelah sukses agar browser melihat hasil
const unsigned long LAMA_KUNCI_KODE_MS = 60000;    // kunci 60 dtk setelah 5 kali salah kode

struct JaringanTersimpan {
  char ssid[33];
  char pass[65];
};
JaringanTersimpan daftar_wifi[MAKS_JARINGAN];   // indeks 0 = jaringan yang terakhir berhasil
int jumlah_wifi = 0;
int idx_coba = 0;                               // giliran percobaan jaringan tersimpan berikutnya
char kode_setup[9] = "";                        // sandi AP & kode portal: 8 angka (tampil sementara di OLED); tersimpan di NVS

enum { KND_KOSONG = 0, KND_MEMUTUS, KND_PROSES, KND_BERHASIL, KND_GAGAL };
uint8_t kandidat_status = KND_KOSONG;
char kandidat_ssid[33] = "";
char kandidat_pass[65] = "";
char kandidat_alasan[8] = "";
unsigned long kandidat_mulai = 0;
unsigned long kandidat_selesai = 0;
volatile bool got_ip_event = false;
volatile uint8_t alasan_putus = 0;

bool ap_aktif = false;
unsigned long waktu_aktivitas_ap = 0;
unsigned long waktu_tutup_ap = 0;
unsigned long waktu_putus_sejak = 0;
unsigned long waktu_scan_mulai = 0;
unsigned long kunci_kode_hingga = 0;
uint8_t gagal_kode = 0;

// Perintah dari loop() (core 1) ke task portal (core 0). Diakses lewat kunci_info.
volatile bool perintah_buka_portal = false;
volatile bool perintah_reset_wifi = false;
volatile bool serial_kandidat_baru = false;
char serial_ssid[33] = "";
char serial_pass[65] = "";
portMUX_TYPE kunci_info = portMUX_INITIALIZER_UNLOCKED;
char info_ssid[33] = "";
char info_ip[16] = "";

WebServer server(80);
DNSServer dns;

// ---------- penyimpanan NVS ----------
void buatKodeSetupBaru() {
  char baru[9];
  snprintf(baru, sizeof(baru), "%08lu", 10000000UL + (unsigned long)(esp_random() % 90000000UL));   // 8 angka = minimum WPA2
  portENTER_CRITICAL(&kunci_info);
  memcpy(kode_setup, baru, sizeof(baru));
  portEXIT_CRITICAL(&kunci_info);
  prefs.begin("tos_wifi", false);
  prefs.putString("kode", baru);
  prefs.end();
}

void simpanDaftarWiFi() {
  prefs.begin("tos_wifi", false);
  prefs.putUChar("n", (uint8_t)jumlah_wifi);
  for (int i = 0; i < MAKS_JARINGAN; i++) {
    char ks[4], kp[4];
    snprintf(ks, sizeof(ks), "s%d", i);
    snprintf(kp, sizeof(kp), "p%d", i);
    if (i < jumlah_wifi) {
      prefs.putString(ks, daftar_wifi[i].ssid);
      prefs.putString(kp, daftar_wifi[i].pass);
    } else {
      prefs.remove(ks);
      prefs.remove(kp);
    }
  }
  prefs.end();
}

// Memuat daftar jaringan. Kredensial tunggal versi lama (namespace "templeos": ssid/pass) diimpor
// SEKALI sebagai jaringan pertama; data lama tidak dihapus (aman bila firmware lama dipasang kembali).
void muatDaftarWiFi() {
  jumlah_wifi = 0;
  prefs.begin("tos_wifi", false);
  bool sudah_migrasi = prefs.getBool("mig", false);
  int n = prefs.getUChar("n", 0);
  if (n > MAKS_JARINGAN) n = MAKS_JARINGAN;
  for (int i = 0; i < n; i++) {
    char ks[4], kp[4];
    snprintf(ks, sizeof(ks), "s%d", i);
    snprintf(kp, sizeof(kp), "p%d", i);
    JaringanTersimpan j;
    memset(&j, 0, sizeof(j));
    prefs.getString(ks, j.ssid, sizeof(j.ssid));
    prefs.getString(kp, j.pass, sizeof(j.pass));
    if (j.ssid[0] != '\0') daftar_wifi[jumlah_wifi++] = j;
  }
  char kode[9] = "";
  prefs.getString("kode", kode, sizeof(kode));
  bool kode_valid = (strlen(kode) == 8);   // kode lama (4 angka) otomatis diganti kode 8 angka
  if (kode_valid) memcpy(kode_setup, kode, sizeof(kode_setup));
  prefs.end();
  if (!kode_valid) buatKodeSetupBaru();

  if (!sudah_migrasi) {
    if (jumlah_wifi == 0 && prefs.begin("templeos", true)) {
      JaringanTersimpan lama;
      memset(&lama, 0, sizeof(lama));
      prefs.getString("ssid", lama.ssid, sizeof(lama.ssid));
      prefs.getString("pass", lama.pass, sizeof(lama.pass));
      prefs.end();
      if (lama.ssid[0] != '\0') {
        daftar_wifi[0] = lama;
        jumlah_wifi = 1;
        simpanDaftarWiFi();
      }
    }
    prefs.begin("tos_wifi", false);
    prefs.putBool("mig", true);
    prefs.end();
  }
}

// Jaringan yang BERHASIL dipakai dipindah ke urutan pertama; bila penuh, yang tertua dibuang.
void catatBerhasil(const char* ssid, const char* pass) {
  int idx = -1;
  for (int i = 0; i < jumlah_wifi; i++) {
    if (strcmp(daftar_wifi[i].ssid, ssid) == 0) idx = i;
  }
  if (idx < 0) {
    if (jumlah_wifi < MAKS_JARINGAN) jumlah_wifi++;
    idx = jumlah_wifi - 1;
  }
  for (int i = idx; i > 0; i--) daftar_wifi[i] = daftar_wifi[i - 1];
  memset(&daftar_wifi[0], 0, sizeof(JaringanTersimpan));
  strlcpy(daftar_wifi[0].ssid, ssid, sizeof(daftar_wifi[0].ssid));
  strlcpy(daftar_wifi[0].pass, pass, sizeof(daftar_wifi[0].pass));
  simpanDaftarWiFi();
}

void hapusJaringan(int id) {
  if (id < 0 || id >= jumlah_wifi) return;
  for (int i = id; i < jumlah_wifi - 1; i++) daftar_wifi[i] = daftar_wifi[i + 1];
  jumlah_wifi--;
  memset(&daftar_wifi[jumlah_wifi], 0, sizeof(JaringanTersimpan));
  simpanDaftarWiFi();
}

void hapusSemuaJaringan() {
  jumlah_wifi = 0;
  memset(daftar_wifi, 0, sizeof(daftar_wifi));
  simpanDaftarWiFi();
}

// ---------- info untuk OLED (dibaca loop() di core 1) ----------
void perbaruiInfoOLED() {
  char s[33] = "";
  char ip[16] = "";
  if (WiFi.status() == WL_CONNECTED) {
    strlcpy(s, WiFi.SSID().c_str(), sizeof(s));
    strlcpy(ip, WiFi.localIP().toString().c_str(), sizeof(ip));
  }
  portENTER_CRITICAL(&kunci_info);
  memcpy(info_ssid, s, sizeof(info_ssid));
  memcpy(info_ip, ip, sizeof(info_ip));
  portEXIT_CRITICAL(&kunci_info);
}

void ambilInfoOLED(char* s, char* ip, char* kode) {
  portENTER_CRITICAL(&kunci_info);
  memcpy(s, info_ssid, 33);
  memcpy(ip, info_ip, 16);
  memcpy(kode, kode_setup, 9);
  portEXIT_CRITICAL(&kunci_info);
}

// ---------- event Wi-Fi: alasan gagal & penanda "dapat IP" ----------
void saatEventWiFi(WiFiEvent_t event, WiFiEventInfo_t info) {
  if (event == ARDUINO_EVENT_WIFI_STA_GOT_IP) {
    got_ip_event = true;
  } else if (event == ARDUINO_EVENT_WIFI_STA_DISCONNECTED) {
    alasan_putus = info.wifi_sta_disconnected.reason;
  }
}

const char* kodeAlasan(uint8_t r) {
  switch (r) {
    case 201: case 210: case 211: case 212: return "NO_AP";
    case 2: case 15: case 202: case 203: case 204: case 205: return "AUTH";
    default: return "";
  }
}

void mulaiBeginWiFi(const char* ssid, const char* pass) {
  // Default core: hanya WPA2 ke atas. Jaringan terbuka & WPA lama tetap boleh dipakai bila pengguna memilihnya.
  WiFi.setMinSecurity(pass[0] ? WIFI_AUTH_WPA_PSK : WIFI_AUTH_OPEN);
  WiFi.begin(ssid, pass);
}

// ---------- AP setup/pemulihan ----------
void bukaAP() {
  if (ap_aktif) {
    waktu_aktivitas_ap = millis();
    return;
  }
  WiFi.mode(WIFI_AP_STA);
  WiFi.setAutoReconnect(false);   // STA yang terus mencari jaringan membuat AP tidak stabil/tak terlihat; percobaan diatur manual
  if (!WiFi.softAP(ap_setup_ssid, kode_setup, 1, 0, 3)) {   // WPA2: sandi = kode 8 angka (tampil di OLED saat BOOT ditekan)
    Serial.println(F("{\"info\":\"AP_GAGAL\"}"));
    return;
  }
  dns.setErrorReplyCode(DNSReplyCode::NoError);
  dns.start(53, "*", WiFi.softAPIP());
  ap_aktif = true;
  portal_wifi_aktif = true;
  waktu_aktivitas_ap = millis();
  waktu_tutup_ap = 0;
  Serial.printf("{\"info\":\"PORTAL_WIFI_AKTIF\",\"ap\":\"%s\",\"ip\":\"%s\"}\n", ap_setup_ssid, WiFi.softAPIP().toString().c_str());
  if (!oled_ok) {   // tanpa OLED kode tidak terbaca: tampilkan lewat Serial agar perangkat tetap bisa diatur
    Serial.printf("{\"info\":\"KODE_SETUP\",\"kode\":\"%s\"}\n", kode_setup);
  }
}

void tutupAP() {
  if (!ap_aktif) return;
  dns.stop();
  WiFi.softAPdisconnect(true);
  WiFi.setAutoReconnect(true);
  ap_aktif = false;
  portal_wifi_aktif = false;
  waktu_tutup_ap = 0;
  if (WiFi.status() != WL_CONNECTED) waktu_putus_sejak = millis();
  Serial.println(F("{\"info\":\"PORTAL_WIFI_TUTUP\"}"));
}

// ---------- percobaan koneksi baru ("kandidat") ----------
bool mulaiKandidat(const char* ssid, const char* pass, bool buka_ap) {
  if (kandidat_status == KND_MEMUTUS || kandidat_status == KND_PROSES) return false;
  strlcpy(kandidat_ssid, ssid, sizeof(kandidat_ssid));
  strlcpy(kandidat_pass, pass, sizeof(kandidat_pass));
  kandidat_alasan[0] = '\0';
  kandidat_mulai = millis();
  waktu_tutup_ap = 0;
  if (buka_ap) bukaAP();   // agar hasil tetap terlihat walau HP kehilangan jaringan rumah
  if (WiFi.status() == WL_CONNECTED) {
    WiFi.disconnect(false, false, 0);   // putus dulu supaya keberhasilan benar-benar dari percobaan ini
    kandidat_status = KND_MEMUTUS;
  } else {
    got_ip_event = false;
    alasan_putus = 0;
    mulaiBeginWiFi(kandidat_ssid, kandidat_pass);
    kandidat_mulai = millis();
    kandidat_status = KND_PROSES;
  }
  Serial.println(F("{\"info\":\"WIFI_MENCOBA\"}"));
  return true;
}

// ---------- handler HTTP ----------
void catatAktivitas() { waktu_aktivitas_ap = millis(); }

bool viaAP() { return ap_aktif && server.client().localIP() == WiFi.softAPIP(); }

// Klien AP (sudah memakai sandi WPA2) langsung dipercaya; klien jaringan rumah harus mengirim kode 8 angka dari OLED
// untuk mengubah Wi-Fi atau melihat daftar jaringan tersimpan. 5 kali salah -> dikunci 60 detik.
bool otorisasi(bool hitung_gagal) {
#if PORTAL_BUTUH_KODE
  if (viaAP()) return true;   // klien AP sudah lolos sandi WPA2 (kode yang sama)
  if (millis() < kunci_kode_hingga) return false;
  if (!server.hasArg("pin")) return false;
  if (server.arg("pin") == kode_setup) {
    gagal_kode = 0;
    return true;
  }
  if (hitung_gagal && ++gagal_kode >= 5) {
    gagal_kode = 0;
    kunci_kode_hingga = millis() + LAMA_KUNCI_KODE_MS;
  }
  return false;
#else
  return true;
#endif
}

const char* galatOtorisasi() {
  if (millis() < kunci_kode_hingga) return "TERKUNCI";
  return (server.hasArg("pin") && server.arg("pin").length() > 0) ? "KODE" : "KUNCI";
}

void kirimJson(int kode, const String& isi) {
  server.sendHeader("Cache-Control", "no-store");
  server.send(kode, "application/json; charset=utf-8", isi);
}

void kirimGalat(int kode, const char* err) {
  String s = F("{\"ok\":false,\"err\":\"");
  s += err;
  s += F("\"}");
  kirimJson(kode, s);
}

void tambahJsonStr(String& out, const char* teks) {
  out += '"';
  for (; *teks; teks++) {
    char c = *teks;
    if (c == '"' || c == '\\') {
      out += '\\';
      out += c;
    } else if ((uint8_t)c < 0x20) {
      out += ' ';
    } else {
      out += c;
    }
  }
  out += '"';
}

void tanganiRoot() {
  catatAktivitas();
  server.sendHeader("Cache-Control", "no-cache");
  server.send_P(200, "text/html; charset=utf-8", PORTAL_HTML);
}

void tanganiStatus() {
  catatAktivitas();
  bool terhubung = (WiFi.status() == WL_CONNECTED);
  bool lewat_ap = viaAP();
  bool terbuka = otorisasi(false);
  String ssid_aktif = terhubung ? WiFi.SSID() : String("");

  String s;
  s.reserve(900);
  s += F("{\"terhubung\":");
  s += terhubung ? F("true") : F("false");
  s += F(",\"ssid\":");
  tambahJsonStr(s, ssid_aktif.c_str());
  s += F(",\"ip\":");
  tambahJsonStr(s, terhubung ? WiFi.localIP().toString().c_str() : "");
  s += F(",\"rssi\":");
  s += terhubung ? WiFi.RSSI() : 0;
  s += F(",\"host\":\"" HOSTNAME_PERANGKAT ".local\",\"ap\":");
  s += ap_aktif ? F("true") : F("false");
  s += F(",\"ap_ssid\":");
  tambahJsonStr(s, ap_setup_ssid);
  s += F(",\"ap_ip\":\"192.168.4.1\",\"via_ap\":");
  s += lewat_ap ? F("true") : F("false");
  s += F(",\"perlu_kode\":");
  s += PORTAL_BUTUH_KODE ? F("true") : F("false");
  s += F(",\"terbuka\":");
  s += terbuka ? F("true") : F("false");

  const char* ks = "kosong";
  if (kandidat_status == KND_MEMUTUS || kandidat_status == KND_PROSES) ks = "proses";
  else if (kandidat_status == KND_BERHASIL) ks = "berhasil";
  else if (kandidat_status == KND_GAGAL) ks = "gagal";
  long sisa = 0;
  if (kandidat_status == KND_PROSES || kandidat_status == KND_MEMUTUS) {
    unsigned long lewat = millis() - kandidat_mulai;
    if (lewat > BATAS_KANDIDAT_MS) lewat = BATAS_KANDIDAT_MS;
    sisa = (long)((BATAS_KANDIDAT_MS - lewat) / 1000UL);
  }
  s += F(",\"kandidat\":{\"s\":\"");
  s += ks;
  s += F("\",\"ssid\":");
  tambahJsonStr(s, kandidat_ssid);
  s += F(",\"alasan\":\"");
  s += kandidat_alasan;
  s += F("\",\"sisa\":");
  s += sisa;
  s += F("},\"jumlah\":");
  s += jumlah_wifi;
  s += F(",\"maks\":");
  s += MAKS_JARINGAN;
  if (terbuka) {   // daftar SSID (bukan password) hanya untuk klien yang sah
    s += F(",\"tersimpan\":[");
    for (int i = 0; i < jumlah_wifi; i++) {
      if (i) s += ',';
      s += F("{\"id\":");
      s += i;
      s += F(",\"ssid\":");
      tambahJsonStr(s, daftar_wifi[i].ssid);
      s += F(",\"aktif\":");
      s += (terhubung && ssid_aktif == daftar_wifi[i].ssid) ? F("true") : F("false");
      s += '}';
    }
    s += ']';
  }
  s += F(",\"mqtt\":");
  s += mqtt_terhubung ? F("true") : F("false");
  s += F(",\"fw\":\"" FW_VERSI "\",\"uptime\":");
  s += (unsigned long)(millis() / 1000UL);
  s += F(",\"heap\":");
  s += (unsigned long)ESP.getFreeHeap();
  s += '}';
  kirimJson(200, s);
}

void tanganiScan() {
  catatAktivitas();
  if (server.hasArg("mulai")) {
    bool sibuk = (kandidat_status == KND_MEMUTUS || kandidat_status == KND_PROSES);
    if (!sibuk && (waktu_scan_mulai == 0 || millis() - waktu_scan_mulai > 2500)) {
      WiFi.scanDelete();
      WiFi.scanNetworks(true);   // asinkron: tidak menunda apa pun
      waktu_scan_mulai = millis();
    }
    kirimJson(200, sibuk ? F("{\"scanning\":false,\"networks\":[],\"sibuk\":true}") : F("{\"scanning\":true,\"networks\":[]}"));
    return;
  }
  int n = WiFi.scanComplete();
  if (n == WIFI_SCAN_RUNNING) {
    kirimJson(200, F("{\"scanning\":true,\"networks\":[]}"));
    return;
  }
  if (n < 0) {
    kirimJson(200, F("{\"scanning\":false,\"networks\":[]}"));
    return;
  }
  String s;
  s.reserve(1200);
  s += F("{\"scanning\":false,\"networks\":[");
  int dipakai[24];
  int jml = 0;
  for (int i = 0; i < n && jml < 24; i++) {
    String nama = WiFi.SSID(i);
    if (nama.length() == 0) continue;
    bool ganda = false;
    for (int k = 0; k < jml; k++) {
      if (WiFi.SSID(dipakai[k]) == nama) {
        ganda = true;
        if (WiFi.RSSI(i) > WiFi.RSSI(dipakai[k])) dipakai[k] = i;
        break;
      }
    }
    if (!ganda) dipakai[jml++] = i;
  }
  for (int k = 0; k < jml; k++) {
    int i = dipakai[k];
    if (k) s += ',';
    s += F("{\"ssid\":");
    tambahJsonStr(s, WiFi.SSID(i).c_str());
    s += F(",\"rssi\":");
    s += WiFi.RSSI(i);
    s += F(",\"aman\":");
    s += (WiFi.encryptionType(i) != WIFI_AUTH_OPEN) ? F("true") : F("false");
    s += '}';
  }
  s += F("]}");
  kirimJson(200, s);
}

void tanganiKode() {
  catatAktivitas();
  if (otorisasi(true)) kirimJson(200, F("{\"ok\":true}"));
  else kirimGalat(403, galatOtorisasi());
}

void tanganiConnect() {
  catatAktivitas();
  if (!otorisasi(true)) {
    kirimGalat(403, galatOtorisasi());
    return;
  }
  String ssid = server.arg("ssid");
  String pass = server.arg("pass");
  if (ssid.length() < 1 || ssid.length() > 32) {
    kirimGalat(400, "SSID");
    return;
  }
  if (pass.length() > 0 && (pass.length() < 8 || pass.length() > 63)) {
    kirimGalat(400, "PASS");
    return;
  }
  if (!mulaiKandidat(ssid.c_str(), pass.c_str(), !viaAP())) {
    kirimGalat(409, "SIBUK");
    return;
  }
  kirimJson(200, F("{\"ok\":true}"));
}

void tanganiSambungTersimpan() {
  catatAktivitas();
  if (!otorisasi(true)) {
    kirimGalat(403, galatOtorisasi());
    return;
  }
  int id = server.arg("id").toInt();
  if (id < 0 || id >= jumlah_wifi) {
    kirimGalat(400, "ID");
    return;
  }
  if (!mulaiKandidat(daftar_wifi[id].ssid, daftar_wifi[id].pass, !viaAP())) {
    kirimGalat(409, "SIBUK");
    return;
  }
  kirimJson(200, F("{\"ok\":true}"));
}

void tanganiLupa() {
  catatAktivitas();
  if (!otorisasi(true)) {
    kirimGalat(403, galatOtorisasi());
    return;
  }
  int id = server.arg("id").toInt();
  if (id < 0 || id >= jumlah_wifi) {
    kirimGalat(400, "ID");
    return;
  }
  hapusJaringan(id);
  kirimJson(200, F("{\"ok\":true}"));
}

void tanganiLupaSemua() {
  catatAktivitas();
  if (!otorisasi(true)) {
    kirimGalat(403, galatOtorisasi());
    return;
  }
  hapusSemuaJaringan();
  kirimJson(200, F("{\"ok\":true}"));
}

void tanganiAck() {
  catatAktivitas();
  if (kandidat_status == KND_BERHASIL || kandidat_status == KND_GAGAL) kandidat_status = KND_KOSONG;
  kirimJson(200, F("{\"ok\":true}"));
}

// Deteksi captive portal Android/iOS/Windows + semua alamat lain saat lewat AP -> halaman setup
void tanganiCaptive() {
  if (viaAP()) {
    server.sendHeader("Location", String("http://") + WiFi.softAPIP().toString() + "/", true);
    server.send(302, "text/plain", "");
  } else {
    server.send(404, "text/plain", "Tidak ditemukan");
  }
}

void siapkanServer() {
  server.on("/", HTTP_GET, tanganiRoot);
  server.on("/api/status", HTTP_GET, tanganiStatus);
  server.on("/api/scan", HTTP_GET, tanganiScan);
  server.on("/api/kode", HTTP_POST, tanganiKode);
  server.on("/api/connect", HTTP_POST, tanganiConnect);
  server.on("/api/sambung", HTTP_POST, tanganiSambungTersimpan);
  server.on("/api/lupa", HTTP_POST, tanganiLupa);
  server.on("/api/lupa_semua", HTTP_POST, tanganiLupaSemua);
  server.on("/api/ack", HTTP_POST, tanganiAck);
  const char* jalur_captive[] = {"/generate_204", "/gen_204", "/hotspot-detect.html", "/library/test/success.html",
                                 "/connecttest.txt", "/ncsi.txt", "/redirect", "/canonical.html", "/success.txt"};
  for (const char* j : jalur_captive) server.on(j, HTTP_ANY, tanganiCaptive);
  server.onNotFound(tanganiCaptive);
}
#endif  // PAKAI_WIFI


// ============================================================================
// OLED templeOS - tampilan utama (header, angka gas, gauge 3 zona, suhu/RH, wajah robot animasi)
// Status Wi-Fi TIDAK ditampilkan di layar utama; hanya muncul di layar info setelah tombol BOOT ditekan.
// ============================================================================
// Batas zona gauge (hanya untuk tampilan bar; kelas AMAN/WASPADA/BAHAYA tetap dari model_gas.h)
// dan sama dengan batas pada dashboard (config.json).
const int GAUGE_BATAS_WASPADA = 336;
const int GAUGE_BATAS_BAHAYA  = 1762;
uint8_t frame_oled = 0;   // pencacah animasi (kedip mata, denyut indikator, header BAHAYA)

// Ikon kecil 7x10 px
void ikonTermometer(int x, int y) {
  display.drawRoundRect(x + 2, y, 4, 7, 1, SSD1306_WHITE);
  display.fillRect(x + 3, y + 3, 2, 4, SSD1306_WHITE);
  display.fillCircle(x + 3, y + 7, 2, SSD1306_WHITE);
}

void ikonTetes(int x, int y) {
  display.fillTriangle(x + 3, y, x, y + 5, x + 6, y + 5, SSD1306_WHITE);
  display.fillCircle(x + 3, y + 6, 3, SSD1306_WHITE);
}

// Posisi isi gauge (0..lebar). Tiga zona sama lebar (aman | waspada | bahaya) agar nilai kecil tetap terlihat.
int posisiGauge(int gas, int lebar) {
  float zona = lebar / 3.0f;
  float pos;
  if (gas <= GAUGE_BATAS_WASPADA) {
    pos = gas * zona / GAUGE_BATAS_WASPADA;
  } else if (gas <= GAUGE_BATAS_BAHAYA) {
    pos = zona + (gas - GAUGE_BATAS_WASPADA) * zona / (GAUGE_BATAS_BAHAYA - GAUGE_BATAS_WASPADA);
  } else {
    pos = 2.0f * zona + (gas - GAUGE_BATAS_BAHAYA) * zona / (4095 - GAUGE_BATAS_BAHAYA);
  }
  return constrain((int)(pos + 0.5f), 0, lebar);
}

// Bar gauge dengan penanda batas zona
void gambarGauge(int x, int y, int lebar, int tinggi, int gas) {
  display.drawRoundRect(x, y, lebar, tinggi, 2, SSD1306_WHITE);
  int isi = posisiGauge(gas, lebar - 4);
  if (isi > 0) display.fillRect(x + 2, y + 2, isi, tinggi - 4, SSD1306_WHITE);
  int t1 = x + 2 + (lebar - 4) / 3;
  int t2 = x + 2 + 2 * (lebar - 4) / 3;
  display.drawFastVLine(t1, y - 2, 2, SSD1306_WHITE);
  display.drawFastVLine(t2, y - 2, 2, SSD1306_WHITE);
  display.drawFastVLine(t1, y + tinggi, 2, SSD1306_WHITE);
  display.drawFastVLine(t2, y + tinggi, 2, SSD1306_WHITE);
}

// Header berwarna (bar putih, teks hitam). Mengembalikan setelah teks putih dipulihkan.
void mulaiHeader(bool terisi) {
  if (terisi) {
    display.fillRect(0, 0, 128, 12, SSD1306_WHITE);
    display.setTextColor(SSD1306_BLACK);
  } else {
    display.drawRect(0, 0, 128, 12, SSD1306_WHITE);
    display.setTextColor(SSD1306_WHITE);
  }
}

// Wajah robot animasi di sisi kanan (0: AMAN, 1: WASPADA, 2: BAHAYA) + meter 3 segmen
void gambarRobot(int status_kelas, uint8_t frame) {
  const int kx = 109;   // sumbu tengah wajah
  // antena (ujung berkedip)
  display.drawFastVLine(kx, 18, 4, SSD1306_WHITE);
  if (frame % 2 == 0 || status_kelas == 0) display.fillCircle(kx, 16, 2, SSD1306_WHITE);
  else display.drawCircle(kx, 16, 2, SSD1306_WHITE);

  // kepala + telinga
  display.drawRoundRect(kx - 16, 22, 32, 24, 6, SSD1306_WHITE);
  display.fillRect(kx - 19, 29, 3, 8, SSD1306_WHITE);
  display.fillRect(kx + 16, 29, 3, 8, SSD1306_WHITE);

  // mata
  bool kedip = (frame % 12) == 11;
  const int mx[2] = {kx - 8, kx + 8};
  for (int i = 0; i < 2; i++) {
    if (status_kelas == 2) {   // mata X
      display.drawLine(mx[i] - 3, 27, mx[i] + 3, 33, SSD1306_WHITE);
      display.drawLine(mx[i] - 3, 33, mx[i] + 3, 27, SSD1306_WHITE);
    } else if (kedip) {
      display.drawFastHLine(mx[i] - 3, 31, 7, SSD1306_WHITE);
    } else {
      display.fillCircle(mx[i], 30, 3, SSD1306_WHITE);
      if (status_kelas == 1) display.drawFastHLine(mx[i] - 4, 24 + (i ? 1 : 0), 8, SSD1306_WHITE);   // alis cemas
    }
  }

  // mulut
  if (status_kelas == 0) {
    display.drawFastHLine(kx - 5, 40, 11, SSD1306_WHITE);
    display.drawPixel(kx - 6, 39, SSD1306_WHITE);
    display.drawPixel(kx + 6, 39, SSD1306_WHITE);
  } else if (status_kelas == 1) {
    display.drawCircle(kx, 40, 2, SSD1306_WHITE);
  } else {
    if (frame % 2 == 0) display.fillRect(kx - 5, 37, 11, 6, SSD1306_WHITE);
    else display.drawRect(kx - 5, 37, 11, 6, SSD1306_WHITE);
  }

  // meter tingkat bahaya: 3 segmen
  for (int i = 0; i < 3; i++) {
    int sx = kx - 16 + i * 12;
    if (i <= status_kelas) display.fillRect(sx, 51, 8, 8, SSD1306_WHITE);
    else display.drawRect(sx, 51, 8, 8, SSD1306_WHITE);
  }
}

// Layar utama (selalu tampil kecuali layar info Wi-Fi sesudah BOOT ditekan)
void tampilkanOLED(int gas_stabil, float suhu, float rh, int status_kelas) {
  if (!oled_ok) return;
  frame_oled++;
  display.clearDisplay();
  display.setTextSize(1);

  // ---- SENSOR ERROR: tidak ada prediksi, bukan AMAN ----
  if (status_kelas == STATUS_SENSOR_ERROR) {
    mulaiHeader(frame_oled % 2 == 0);
    display.setCursor(16, 2);
    display.print(F("SENSOR ERROR"));
    display.setTextColor(SSD1306_WHITE);
    // ikon segitiga peringatan
    display.drawTriangle(20, 54, 40, 54, 30, 18, SSD1306_WHITE);
    display.setCursor(28, 30);
    display.print(F("!"));
    display.setCursor(50, 17);
    display.print(F("MQ-2 tidak"));
    display.setCursor(50, 26);
    display.print(F("terbaca"));
    display.setCursor(50, 38);
    display.print(F("Cek kabel AO"));
    display.setCursor(50, 47);
    display.print(F("& daya 5V"));
    display.setCursor(2, 56);
    display.printf("ADC mentah: %d", (int)(gas_mentah_rata + 0.5f));
    display.display();
    return;
  }

  // ---- header: indikator hidup + status | merek ----
  bool bahaya = (status_kelas == 2);
  mulaiHeader(!bahaya || (frame_oled % 2 == 0));   // BAHAYA: header berkedip
  bool denyut = (frame_oled % 2 == 0);
  uint16_t warna_ind = (bahaya && !(frame_oled % 2 == 0)) ? SSD1306_WHITE : SSD1306_BLACK;
  if (denyut) display.fillCircle(6, 6, 2, warna_ind);
  else display.drawCircle(6, 6, 2, warna_ind);
  display.setCursor(14, 2);
  display.print(status_kelas == 0 ? F("AMAN") : (status_kelas == 1 ? F("WASPADA") : F("BAHAYA!")));
  display.setCursor(78, 2);
  display.print(F("templeOS"));
  display.setTextColor(SSD1306_WHITE);

  // ---- kolom kiri: gas, gauge, suhu & kelembapan ----
  display.drawFastVLine(87, 15, 47, SSD1306_WHITE);
  display.setCursor(0, 15);
  display.print(F("GAS"));
  display.setTextSize(2);
  display.setCursor(0, 24);
  display.print(gas_stabil);
  display.setTextSize(1);
  display.setCursor(54, 24);
  display.printf("%.0f%%", (gas_stabil / 4095.0f) * 100.0f);
  display.setCursor(54, 33);
  display.print(F("ADC"));

  gambarGauge(0, 43, 82, 8, gas_stabil);

  ikonTermometer(0, 54);
  display.setCursor(9, 55);
  if (isnan(suhu)) display.print(F("--"));
  else display.printf("%.0fC", suhu);
  ikonTetes(44, 54);
  display.setCursor(53, 55);
  if (isnan(rh)) display.print(F("--"));
  else display.printf("%.0f%%", rh);

  // ---- kolom kanan: wajah robot ----
  gambarRobot(status_kelas, frame_oled);
  display.display();
}

#if PAKAI_WIFI
// Layar info Wi-Fi: HANYA muncul 30 dtk setelah tombol BOOT ditekan. Menampilkan nama AP, sandi 8 angka,
// alamat portal, dan status koneksi Wi-Fi. Header tetap memuat status + gas + sisa waktu tampil.
// Layar BAHAYA dan SENSOR ERROR tidak pernah digantikan (keselamatan lebih penting daripada instruksi setup).
void tampilkanOLEDSetup(int status_kelas, int gas, float suhu) {
  if (!oled_ok) return;
  char s[33], ip[16], kode[9];
  ambilInfoOLED(s, ip, kode);
  long sisa = ((long)waktu_tampil_info - (long)millis() + 999) / 1000;
  if (sisa < 0) sisa = 0;

  display.clearDisplay();
  mulaiHeader(true);
  display.setTextSize(1);
  display.setCursor(2, 2);
  if (isnan(suhu)) display.printf("%s G:%d", status_kelas == 1 ? "WASPADA" : "AMAN", gas);
  else display.printf("%s G:%d %.0fC", status_kelas == 1 ? "WASPADA" : "AMAN", gas, suhu);
  display.setCursor(104, 2);
  display.printf("%lds", sisa);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 15);
  display.print(F("AP: templeOS-Setup"));
  display.setCursor(0, 24);
  display.print(F("Sandi  192.168.4.1"));
  display.setTextSize(2);
  display.setCursor(0, 33);
  display.print(kode);
  display.setTextSize(1);
  display.drawFastHLine(0, 51, 128, SSD1306_WHITE);
  display.setCursor(0, 55);
  if (mode_usb) {
    display.print(F("Wi-Fi putus (USB)"));
  } else if (WiFi.status() == WL_CONNECTED) {
    display.printf("OK: %.17s", s);
  } else {
    display.print(F("Wi-Fi: belum terhubung"));
  }
  display.display();
}
#endif

// Mengekstrak nilai string dari JSON sederhana tanpa library tambahan
String ekstrakNilaiJson(const String& json, const String& kunci) {
  String cari = "\"" + kunci + "\"";
  int idx = json.indexOf(cari);
  if (idx < 0) return "";

  int titik_dua = json.indexOf(':', idx + cari.length());
  if (titik_dua < 0) return "";

  int kutip_awal = json.indexOf('"', titik_dua + 1);
  if (kutip_awal < 0) return "";

  String hasil = "";
  for (int i = kutip_awal + 1; i < (int)json.length(); i++) {
    char c = json[i];
    if (c == '\\' && i + 1 < (int)json.length()) {
      hasil += json[++i];
    } else if (c == '"') {
      break;
    } else {
      hasil += c;
    }
  }
  return hasil;
}

// Perintah Serial opsional dari alat di PC (bukan dashboard): SETWIFI:{"ssid":"..","pass":".."}
// Perintah ini TIDAK langsung menyimpan: kredensial dicoba dulu lewat jalur yang sama dengan portal
// dan baru disimpan bila koneksi berhasil. Password tidak pernah dicetak balik.
void cekPerintahSerial() {
  while (Serial.available() > 0) {
    char c = (char)Serial.read();
    if (c == '\n' || c == '\r') {
      buffer_serial.trim();
      if (buffer_serial.startsWith("SETWIFI:")) {
#if PAKAI_WIFI
        String payload = buffer_serial.substring(8);
        String ssid_baru = ekstrakNilaiJson(payload, "ssid");
        String pass_baru = ekstrakNilaiJson(payload, "pass");
        if (ssid_baru.length() > 0 && ssid_baru.length() <= 32 && pass_baru.length() <= 63 &&
            (pass_baru.length() == 0 || pass_baru.length() >= 8)) {
          portENTER_CRITICAL(&kunci_info);
          strlcpy(serial_ssid, ssid_baru.c_str(), sizeof(serial_ssid));
          strlcpy(serial_pass, pass_baru.c_str(), sizeof(serial_pass));
          serial_kandidat_baru = true;
          portEXIT_CRITICAL(&kunci_info);
          Serial.println(F("{\"info\":\"WIFI_KANDIDAT_DITERIMA\"}"));
        } else {
          Serial.println(F("{\"info\":\"WIFI_PERINTAH_TIDAK_VALID\"}"));
        }
#else
        Serial.println(F("{\"info\":\"WIFI_NONAKTIF\"}"));
#endif
      }
      buffer_serial = "";
    } else if (buffer_serial.length() < 256) {
      buffer_serial += c;
    }
  }
}

// Tombol BOOT (GPIO 0), dipantau dari loop() tanpa blocking:
//   tekan (kapan saja) -> Wi-Fi setup "templeOS-Setup" LANGSUNG dibuka dan nama AP + sandi tampil di OLED
//   tahan 10 detik     -> hapus SEMUA jaringan tersimpan + buat kode baru
void cekTombolBOOT() {
  bool ditekan = (digitalRead(PIN_TOMBOL_BOOT) == LOW);
  unsigned long sekarang = millis();
  if (ditekan) {
    if (waktu_tekan_boot == 0) {
      waktu_tekan_boot = sekarang;
      boot_tahan_10 = false;
#if PAKAI_WIFI
      perintah_buka_portal = true;
      waktu_tampil_info = sekarang + 30000;   // info Wi-Fi tampil 30 dtk lalu layar utama kembali
      if (terakhir_status == 0 || terakhir_status == 1) {   // tidak menimpa layar BAHAYA/SENSOR ERROR
        tampilkanOLEDSetup(terakhir_status, terakhir_gas, terakhir_suhu);
      }
#endif
    }
#if PAKAI_WIFI
    if (!boot_tahan_10 && sekarang - waktu_tekan_boot >= 10000) {
      boot_tahan_10 = true;
      perintah_reset_wifi = true;
      waktu_tampil_info = sekarang + 4000;
      if (oled_ok) {
        display.clearDisplay();
        display.drawRoundRect(0, 0, 128, 64, 6, SSD1306_WHITE);
        display.setTextColor(SSD1306_WHITE);
        display.setTextSize(1);
        display.setCursor(16, 20);
        display.println(F("HAPUS SEMUA WI-FI"));
        display.setCursor(16, 36);
        display.println(F("Kode baru dibuat..."));
        display.display();
      }
    }
#endif
  } else {
    waktu_tekan_boot = 0;
  }
}

// Memulai Wi-Fi TANPA menunggu terhubung (dipanggil sekali di setup()):
// - memuat jaringan tersimpan (NVS) dan memulai percobaan ke jaringan terakhir yang berhasil
// - menyalakan web server portal (aktif di AP maupun jaringan rumah)
// Pembukaan AP setup/pemulihan dan percobaan ulang dikelola task portal (kelolaWiFi).
void mulaiWiFi() {
#if PAKAI_WIFI
  muatDaftarWiFi();
  WiFi.persistent(false);   // kredensial hanya di NVS kita (tidak ada salinan kedua di stack Wi-Fi)
  WiFi.setHostname(HOSTNAME_PERANGKAT);
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.onEvent(saatEventWiFi);
  siapkanServer();
  server.begin();
  waktu_putus_sejak = millis();
  waktu_tampil_info = 0;   // info Wi-Fi/sandi TIDAK tampil otomatis saat boot; hanya setelah tombol BOOT ditekan
  if (jumlah_wifi > 0) {
    mulaiBeginWiFi(daftar_wifi[0].ssid, daftar_wifi[0].pass);
    idx_coba = 1;
    waktu_coba_wifi = millis();
  }
#endif
}

#if PAKAI_WIFI
// Dipanggil terus-menerus oleh task portal (core 0). Semua langkah non-blocking.
void kelolaWiFi() {
  unsigned long sekarang = millis();
  bool terhubung = (WiFi.status() == WL_CONNECTED);

  // --- perintah dari loop() (tombol BOOT / Serial) ---
  if (perintah_buka_portal) {
    perintah_buka_portal = false;
    bukaAP();
  }
  if (perintah_reset_wifi) {
    perintah_reset_wifi = false;
    hapusSemuaJaringan();
    buatKodeSetupBaru();
    tutupAP();
    bukaAP();   // sandi AP baru = kode baru
  }
  if (serial_kandidat_baru) {
    char s[33], p[65];
    portENTER_CRITICAL(&kunci_info);
    memcpy(s, serial_ssid, sizeof(s));
    memcpy(p, serial_pass, sizeof(p));
    memset(serial_pass, 0, sizeof(serial_pass));
    serial_kandidat_baru = false;
    portEXIT_CRITICAL(&kunci_info);
    mulaiKandidat(s, p, false);
    memset(p, 0, sizeof(p));
  }

  // --- percobaan koneksi baru (kandidat) ---
  if (kandidat_status == KND_MEMUTUS) {
    if (!terhubung || sekarang - kandidat_mulai > 2500) {
      got_ip_event = false;
      alasan_putus = 0;
      mulaiBeginWiFi(kandidat_ssid, kandidat_pass);
      kandidat_mulai = sekarang;
      kandidat_status = KND_PROSES;
    }
  } else if (kandidat_status == KND_PROSES) {
    if (got_ip_event && terhubung) {
      catatBerhasil(kandidat_ssid, kandidat_pass);   // BARU disimpan setelah benar-benar terhubung
      kandidat_status = KND_BERHASIL;
      kandidat_selesai = sekarang;
      memset(kandidat_pass, 0, sizeof(kandidat_pass));
      waktu_tutup_ap = ap_aktif ? sekarang + JEDA_TUTUP_AP_MS : 0;
      Serial.println(F("{\"info\":\"WIFI_BARU_BERHASIL\"}"));
    } else if (sekarang - kandidat_mulai >= BATAS_KANDIDAT_MS) {
      const char* sebab = kodeAlasan(alasan_putus);
      strlcpy(kandidat_alasan, sebab[0] ? sebab : "TIMEOUT", sizeof(kandidat_alasan));
      kandidat_status = KND_GAGAL;
      kandidat_selesai = sekarang;
      memset(kandidat_pass, 0, sizeof(kandidat_pass));
      WiFi.disconnect(false, false, 0);   // hentikan percobaan gagal; jaringan lama TIDAK dihapus
      idx_coba = 0;
      waktu_coba_wifi = 0;                // segera kembali ke jaringan tersimpan
      Serial.println(F("{\"info\":\"WIFI_BARU_GAGAL\"}"));
    }
  } else if ((kandidat_status == KND_BERHASIL || kandidat_status == KND_GAGAL) && sekarang - kandidat_selesai > 300000UL) {
    kandidat_status = KND_KOSONG;
  }
  terhubung = (WiFi.status() == WL_CONNECTED);

  // --- transisi terhubung / terputus ---
  if (terhubung != wifi_terhubung_sebelumnya) {
    wifi_terhubung_sebelumnya = terhubung;
    perbaruiInfoOLED();
    if (terhubung) {
      MDNS.end();
      if (MDNS.begin(HOSTNAME_PERANGKAT)) MDNS.addService("http", "tcp", 80);
      Serial.printf("{\"info\":\"WIFI_TERHUBUNG\",\"ip\":\"%s\"}\n", WiFi.localIP().toString().c_str());
    } else {
      waktu_putus_sejak = sekarang;
      idx_coba = 0;
      waktu_coba_wifi = 0;
      Serial.println(F("{\"info\":\"WIFI_TERPUTUS\"}"));
    }
  }

  // --- sambung otomatis ke jaringan tersimpan bergiliran (bukan saat kandidat berjalan) ---
  if (!terhubung && jumlah_wifi > 0 && kandidat_status != KND_MEMUTUS && kandidat_status != KND_PROSES &&
      sekarang - waktu_coba_wifi >= INTERVAL_RECONNECT_WIFI &&
      !(ap_aktif && WiFi.softAPgetStationNum() > 0)) {   // HP sedang memakai AP: jangan ganggu kanal
    waktu_coba_wifi = sekarang;
    if (idx_coba >= jumlah_wifi) idx_coba = 0;
    mulaiBeginWiFi(daftar_wifi[idx_coba].ssid, daftar_wifi[idx_coba].pass);
    idx_coba++;
  }

  // --- Wi-Fi putus >= 60 dtk: alur komunikasi beralih ke Serial USB (telemetri Serial memang selalu dikirim) ---
  bool usb_baru = !terhubung && (sekarang - waktu_putus_sejak >= 60000UL);
  if (usb_baru != mode_usb) {
    mode_usb = usb_baru;
    Serial.println(mode_usb ? F("{\"info\":\"MODE_SERIAL_USB\"}") : F("{\"info\":\"MODE_WIFI\"}"));
  }

  // --- kebijakan AP: templeOS-Setup SELALU menyala (juga saat sudah terhubung ke Wi-Fi rumah) ---
  if (!ap_aktif) bukaAP();
}

// Task portal di core 0: web server, DNS captive portal, dan manajemen Wi-Fi.
// Bila klien HTTP macet, hanya task ini yang menunggu; loop() di core 1 (alarm) tidak terpengaruh.
void tugasPortal(void* parameter) {
  (void)parameter;
  for (;;) {
    server.handleClient();
    if (ap_aktif) dns.processNextRequest();
    kelolaWiFi();
    vTaskDelay(pdMS_TO_TICKS(5));
  }
}
#endif



#if PAKAI_WIFI
// Task MQTT di core 0. Semua akses objek `mqtt`/`espClient` hanya terjadi di task ini.
// Jika Wi-Fi/broker/internet tidak tersedia, hanya task ini yang menunggu; loop() di core 1
// (sensor -> model -> aktuator -> OLED -> Serial USB) tetap berjalan normal.
void tugasMQTT(void* parameter) {
  (void)parameter;
  mqtt.setServer(mqtt_server, mqtt_port);
  mqtt.setBufferSize(512);
  mqtt.setSocketTimeout(5);            // default PubSubClient 15 detik
  espClient.setConnectionTimeout(3000);

  unsigned long waktu_coba_reconnect = 0;
  bool pernah_mencoba = false;

  for (;;) {
    if (WiFi.status() != WL_CONNECTED) {
      if (mqtt_terhubung) {
        mqtt.disconnect();
      }
      mqtt_terhubung = false;
      vTaskDelay(pdMS_TO_TICKS(250));
      continue;
    }

    if (!mqtt.connected()) {
      mqtt_terhubung = false;
      unsigned long sekarang = millis();
      if (!pernah_mencoba || sekarang - waktu_coba_reconnect >= INTERVAL_RECONNECT_MQTT) {
        pernah_mencoba = true;
        String client_id = String(mqtt_client_id) + "_" + String(boot_id);
        if (mqtt.connect(client_id.c_str(), topic_koneksi, 1, true, "offline")) {
          mqtt.publish(topic_koneksi, "online", true);
        }
        waktu_coba_reconnect = millis();   // jeda dihitung setelah percobaan selesai
      }
    } else {
      mqtt_terhubung = true;
      mqtt.loop();

      if (paket_mqtt_baru) {
        PaketMQTT p;
        portENTER_CRITICAL(&kunci_paket_mqtt);
        memcpy(&p, &paket_mqtt, sizeof(PaketMQTT));
        paket_mqtt_baru = false;
        portEXIT_CRITICAL(&kunci_paket_mqtt);

        mqtt.publish(topic_data, p.data);
        mqtt.publish(topic_status, p.status);
        if (p.persen[0] != '\0') mqtt.publish(topic_persentase, p.persen);
        if (p.adc[0] != '\0')    mqtt.publish(topic_adc, p.adc);
        if (p.suhu[0] != '\0')   mqtt.publish(topic_suhu, p.suhu);
        if (p.rh[0] != '\0')     mqtt.publish(topic_kelembapan, p.rh);
      }
    }
    vTaskDelay(pdMS_TO_TICKS(20));
  }
}
#endif

// Mengirim JSON ke Serial (wajib untuk failover dashboard) dan menyerahkannya ke task MQTT.
// Format data normal TETAP sama dengan yang dibaca dashboard (app.py):
//   {"boot":..,"seq":..,"gas":..,"suhu":..,"rh":..,"status":..,"label":".."}
// - suhu/rh = null jika DHT11 tidak valid (tidak lagi diisi angka karangan 30.0/65.0).
//   Dashboard menolak baris itu (tidak membuat prediksi/riwayat palsu); alarm lokal ESP32 tetap jalan.
// - Jika MQ-2 tidak terbaca, dikirim {"boot":..,"seq":..,"error":"MQ2_TIDAK_TERBACA",...} tanpa
//   "gas"/"status", sehingga dashboard tidak menganggapnya sebagai prediksi (apalagi AMAN).
void kirimTelemetri(int gas_stabil, float suhu, float rh, bool dht_ok, int status_kelas, const char* label_status) {
  unsigned long sekarang = millis();
  if (sekarang - waktu_kirim_data < INTERVAL_KIRIM_DATA) {
    return;
  }
  waktu_kirim_data = sekarang;
  seq_num++;

  char teks_suhu[12];
  char teks_rh[12];
  if (dht_ok) {
    snprintf(teks_suhu, sizeof(teks_suhu), "%.1f", suhu);
    snprintf(teks_rh, sizeof(teks_rh), "%.1f", rh);
  } else {
    strcpy(teks_suhu, "null");
    strcpy(teks_rh, "null");
  }

  char payload_json[240];
  if (status_kelas == STATUS_SENSOR_ERROR) {
    snprintf(payload_json, sizeof(payload_json),
             "{\"boot\":%lu,\"seq\":%lu,\"error\":\"MQ2_TIDAK_TERBACA\",\"adc_mentah\":%d,\"suhu\":%s,\"rh\":%s}",
             (unsigned long)boot_id, seq_num, (int)(gas_mentah_rata + 0.5f), teks_suhu, teks_rh);
  } else {
    snprintf(payload_json, sizeof(payload_json),
             "{\"boot\":%lu,\"seq\":%lu,\"gas\":%d,\"suhu\":%s,\"rh\":%s,\"status\":%d,\"label\":\"%s\"}",
             (unsigned long)boot_id, seq_num, gas_stabil, teks_suhu, teks_rh, status_kelas, label_status);
  }

  // Selalu kirim JSON 1 baris ke USB Serial agar jalur cadangan app.py langsung siap (tanpa internet)
  Serial.println(payload_json);

#if PAKAI_WIFI
  // Tidak menunggu broker: paket terbaru cukup ditaruh, task MQTT yang mengirim jika tersambung.
  PaketMQTT p;
  memset(&p, 0, sizeof(p));
  strncpy(p.data, payload_json, sizeof(p.data) - 1);
  strncpy(p.status, label_status, sizeof(p.status) - 1);
  if (status_kelas != STATUS_SENSOR_ERROR) {
    snprintf(p.persen, sizeof(p.persen), "%.2f", (gas_stabil / 4095.0f) * 100.0f);
    snprintf(p.adc, sizeof(p.adc), "%d", gas_stabil);
  }
  if (dht_ok) {
    strncpy(p.suhu, teks_suhu, sizeof(p.suhu) - 1);
    strncpy(p.rh, teks_rh, sizeof(p.rh) - 1);
  }

  portENTER_CRITICAL(&kunci_paket_mqtt);
  memcpy(&paket_mqtt, &p, sizeof(PaketMQTT));
  paket_mqtt_baru = true;
  portEXIT_CRITICAL(&kunci_paket_mqtt);
#endif
}

// Layar sapaan singkat saat menyala
void splashOLED() {
  if (!oled_ok) return;
  for (int i = 0; i <= 20; i++) {
    display.clearDisplay();
    display.drawRoundRect(0, 0, 128, 64, 6, SSD1306_WHITE);
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(2);
    display.setCursor(16, 12);
    display.print(F("templeOS"));
    display.setTextSize(1);
    display.setCursor(10, 33);
    display.print(F("Smart Gas Detector"));
    display.drawRoundRect(14, 47, 100, 8, 3, SSD1306_WHITE);
    display.fillRect(16, 49, (96 * i) / 20, 4, SSD1306_WHITE);
    display.display();
    delay(35);
  }
}

// Layar loading pre-heat di awal sebelum masuk mode deteksi aktif
void jalankanPreHeat(int durasi_detik) {
  for (int detik = 0; detik <= durasi_detik; detik++) {
    unsigned long awal_detik = millis();

    int adc_now = analogRead(PIN_MQ2);
    uint32_t mv_now = analogReadMilliVolts(PIN_MQ2);
    bacaGasStabil();
    perbaruiDHT11();

    int sisa = durasi_detik - detik;
    int menit = sisa / 60;
    int dtk = sisa % 60;
    int persen = (detik * 100) / durasi_detik;
    int lebar_bar = (detik * 112) / durasi_detik;

    if (oled_ok) {
      display.clearDisplay();
      mulaiHeader(true);
      display.setTextSize(1);
      display.setCursor(2, 2);
      display.print(F("PRE-HEAT MQ-2"));
      display.setCursor(98, 2);
      display.printf("%3d%%", persen);
      display.setTextColor(SSD1306_WHITE);

      display.setTextSize(2);
      display.setCursor(34, 17);
      display.printf("%02d:%02d", menit, dtk);
      display.setTextSize(1);

      display.drawRoundRect(4, 37, 120, 10, 3, SSD1306_WHITE);
      display.fillRect(8, 40, lebar_bar, 4, SSD1306_WHITE);

#if PAKAI_WIFI
      if (perluLayarSetup()) {   // hanya bila BOOT ditekan selama pre-heat
        char s0[33], ip0[16], kode0[9];
        ambilInfoOLED(s0, ip0, kode0);
        display.setCursor(4, 50);
        display.print(F("AP: templeOS-Setup"));
        display.setCursor(4, 57);
        display.printf("Sandi: %s", kode0);
      } else
#endif
      {
        display.setCursor(4, 51);
        display.print(F("Menstabilkan heater"));
        display.setCursor(4, 57);
        display.printf("ADC:%4d (%.2f V)", adc_now, mv_now / 1000.0f);
      }
      display.display();
    }

    while (millis() - awal_detik < 1000) {
      cekPerintahSerial();
      cekTombolBOOT();
      delay(10);
    }
  }

  if (oled_ok) {
    display.clearDisplay();
    display.drawRoundRect(0, 0, 128, 64, 6, SSD1306_WHITE);
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(35, 20);
    display.print(F("SISTEM SIAP!"));
    display.setCursor(23, 36);
    display.print(F("Mode Deteksi Aktif"));
    display.display();
  }
  delay(1000);
}

void aturAktuator(int status_kelas) {
  // Sensor MQ-2 gagal: JANGAN tampilkan hijau/AMAN. LED kuning & merah berkedip bergantian,
  // buzzer bunyi pendek tiap ~2 detik (pola berbeda dari WASPADA/BAHAYA) agar kerusakan disadari.
  if (status_kelas == STATUS_SENSOR_ERROR) {
    hitung_kedip_error++;
    bool fase = (hitung_kedip_error % 2) == 0;
    digitalWrite(PIN_LED_HIJAU, LOW);
    digitalWrite(PIN_LED_KUNING, fase ? HIGH : LOW);
    digitalWrite(PIN_LED_MERAH, fase ? LOW : HIGH);
    if ((hitung_kedip_error % 4) == 0) {
      tone(PIN_BUZZER, 1000);
    } else {
      noTone(PIN_BUZZER);
    }
    status_beep_waspada = false;
    return;
  }
  hitung_kedip_error = 0;

  if (status_kelas == 0) {
    digitalWrite(PIN_LED_HIJAU, HIGH);
    digitalWrite(PIN_LED_KUNING, LOW);
    digitalWrite(PIN_LED_MERAH, LOW);
    noTone(PIN_BUZZER);
    status_beep_waspada = false;
  } else if (status_kelas == 1) {
    digitalWrite(PIN_LED_HIJAU, LOW);
    digitalWrite(PIN_LED_KUNING, HIGH);
    digitalWrite(PIN_LED_MERAH, LOW);

    status_beep_waspada = !status_beep_waspada;
    if (status_beep_waspada) {
      tone(PIN_BUZZER, 1500);
    } else {
      noTone(PIN_BUZZER);
    }
  } else {
    digitalWrite(PIN_LED_HIJAU, LOW);
    digitalWrite(PIN_LED_KUNING, LOW);
    digitalWrite(PIN_LED_MERAH, HIGH);
    tone(PIN_BUZZER, 1500);
  }
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);                   // Rentang 0 - 4095
  analogSetPinAttenuation(PIN_MQ2, ADC_11db); // Rentang baca hingga ~3.1V - 3.3V

  pinMode(PIN_TOMBOL_BOOT, INPUT_PULLUP);
  pinMode(PIN_LED_HIJAU, OUTPUT);
  pinMode(PIN_LED_KUNING, OUTPUT);
  pinMode(PIN_LED_MERAH, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);

  digitalWrite(PIN_LED_HIJAU, LOW);
  digitalWrite(PIN_LED_KUNING, LOW);
  digitalWrite(PIN_LED_MERAH, LOW);
  noTone(PIN_BUZZER);

  Wire.begin(21, 22); // SDA = GPIO 21, SCL = GPIO 22
  Wire.setClock(400000);   // I2C 400 kHz: refresh OLED lebih cepat dan animasi lebih mulus
  oled_ok = display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR);
  if (oled_ok) {
    display.clearDisplay();
    display.display();
  }

  dht.begin();
  boot_id = (esp_random() % 900000) + 100000;

  // Wi-Fi dimulai TANPA menunggu terhubung; deteksi gas tidak bergantung pada Wi-Fi/internet
  mulaiWiFi();

#if PAKAI_WIFI
  // Portal/Wi-Fi dan MQTT di task terpisah (core 0) agar tidak pernah memblokir loop() (core 1)
  xTaskCreatePinnedToCore(tugasPortal, "tugasPortal", 12288, NULL, 1, NULL, 0);
  xTaskCreatePinnedToCore(tugasMQTT, "tugasMQTT", 8192, NULL, 1, NULL, 0);
#endif

  splashOLED();
  jalankanPreHeat(WAKTU_PREHEAT_DETIK);
}

void loop() {
  cekPerintahSerial();
  cekTombolBOOT();

  int gas_stabil = bacaGasStabil();
  perbaruiDHT11();

  bool gas_ok = mq2Valid();
  bool dht_ok = dhtValid();

  // Inferensi klasifikasi dari model_gas.h (0: AMAN, 1: WASPADA, 2: BAHAYA)
  int status_kelas;
  if (!gas_ok) {
    status_kelas = STATUS_SENSOR_ERROR;      // tidak ada input gas yang sah -> tidak ada prediksi
  } else if (dht_ok) {
    status_kelas = predict_gas((float)gas_stabil, suhu_c, kelembapan_rh);
  } else {
    status_kelas = prediksiTanpaDHT((float)gas_stabil);
  }

  const char* label_status;
  if (status_kelas == STATUS_SENSOR_ERROR) label_status = "SENSOR_ERROR";
  else if (status_kelas == 0)              label_status = "AMAN";
  else if (status_kelas == 1)              label_status = "WASPADA";
  else                                     label_status = "BAHAYA";

  aturAktuator(status_kelas);
  terakhir_status = status_kelas;
  terakhir_gas = gas_stabil;
  terakhir_suhu = dht_ok ? suhu_c : NAN;

  // Selama portal Wi-Fi terbuka layar setup TETAP tampil (tanpa bergantian) kecuali kondisi BAHAYA / SENSOR ERROR.
  bool tampil_setup = false;
#if PAKAI_WIFI
  tampil_setup = (status_kelas == 0 || status_kelas == 1) && perluLayarSetup();
  if (tampil_setup) {
    tampilkanOLEDSetup(status_kelas, gas_stabil, terakhir_suhu);
  }
#endif
  if (!tampil_setup) {
    tampilkanOLED(gas_stabil, dht_ok ? suhu_c : NAN, dht_ok ? kelembapan_rh : NAN, status_kelas);
  }
  kirimTelemetri(gas_stabil, suhu_c, kelembapan_rh, dht_ok, status_kelas, label_status);

  // Jeda ~500 ms dibagi irisan 10 ms agar perintah Serial dan tombol BOOT tetap responsif
  unsigned long awal_jeda = millis();
  while (millis() - awal_jeda < 500) {
    cekPerintahSerial();
    cekTombolBOOT();
    delay(10);
  }
}