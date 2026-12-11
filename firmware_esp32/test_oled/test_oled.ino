// ============================================================================
// TEST OLED SAJA - ESP32 + OLED 0.96" / 1.3" I2C
// Wiring: SDA -> GPIO21, SCL -> GPIO22, VCC -> 3V3, GND -> GND
//
// Jika layar tetap kosong / penuh titik acak dengan driver SSD1306,
// ganti baris di bawah menjadi:  #define PAKAI_SH1106 1
// (butuh library "Adafruit SH110X" dari Library Manager)
// ============================================================================
#define PAKAI_SH1106 0

#include <Wire.h>
#include <Adafruit_GFX.h>

#if PAKAI_SH1106
  #include <Adafruit_SH110X.h>
  Adafruit_SH1106G display(128, 64, &Wire, -1);
  #define WARNA_PUTIH SH110X_WHITE
  #define WARNA_HITAM SH110X_BLACK
#else
  #include <Adafruit_SSD1306.h>
  Adafruit_SSD1306 display(128, 64, &Wire, -1);
  #define WARNA_PUTIH SSD1306_WHITE
  #define WARNA_HITAM SSD1306_BLACK
#endif

#define PIN_SDA 21
#define PIN_SCL 22

uint8_t alamat = 0;

uint8_t scanI2C() {
  uint8_t hasil = 0;
  Serial.println(F("Scan I2C..."));
  for (uint8_t a = 1; a < 127; a++) {
    Wire.beginTransmission(a);
    if (Wire.endTransmission() == 0) {
      Serial.printf("  Ketemu perangkat di 0x%02X\n", a);
      if (a == 0x3C || a == 0x3D) hasil = a;
    }
  }
  return hasil;
}

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println(F("\n=== TEST OLED ==="));

  Wire.begin(PIN_SDA, PIN_SCL);
  Wire.setClock(100000);
  delay(250);

  alamat = scanI2C();
  if (alamat == 0) {
    Serial.println(F("OLED tidak ditemukan di 0x3C/0x3D. Berhenti."));
    while (true) delay(1000);
  }

#if PAKAI_SH1106
  bool ok = display.begin(alamat, true);
  Serial.println(F("Driver: SH1106"));
#else
  bool ok = display.begin(SSD1306_SWITCHCAPVCC, alamat);
  Serial.println(F("Driver: SSD1306"));
#endif

  if (!ok) {
    Serial.println(F("display.begin() GAGAL (RAM tidak cukup / driver salah)."));
    while (true) delay(1000);
  }
  Serial.printf("display.begin() OK di 0x%02X\n", alamat);
  display.setTextColor(WARNA_PUTIH);
}

void loop() {
  // Tes 1: layar penuh putih
  Serial.println(F("Tes 1: layar penuh putih"));
  display.clearDisplay();
  display.fillRect(0, 0, 128, 64, WARNA_PUTIH);
  display.display();
  delay(1500);

  // Tes 2: bingkai + teks
  Serial.println(F("Tes 2: bingkai + teks"));
  display.clearDisplay();
  display.drawRect(0, 0, 128, 64, WARNA_PUTIH);
  display.setTextSize(2);
  display.setCursor(10, 10);
  display.print(F("OLED OK"));
  display.setTextSize(1);
  display.setCursor(10, 36);
  display.printf("Alamat: 0x%02X", alamat);
  display.setCursor(10, 48);
  display.print(PAKAI_SH1106 ? F("Driver: SH1106") : F("Driver: SSD1306"));
  display.display();
  delay(2500);

  // Tes 3: garis diagonal & lingkaran
  Serial.println(F("Tes 3: grafis"));
  display.clearDisplay();
  for (int x = 0; x < 128; x += 8) display.drawLine(0, 0, x, 63, WARNA_PUTIH);
  display.drawCircle(96, 32, 20, WARNA_PUTIH);
  display.fillCircle(96, 32, 8, WARNA_PUTIH);
  display.display();
  delay(2000);

  // Tes 4: penghitung bergerak
  Serial.println(F("Tes 4: animasi angka"));
  for (int i = 0; i <= 20; i++) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.print(F("Hitung:"));
    display.setTextSize(3);
    display.setCursor(40, 25);
    display.print(i);
    display.fillRect(0, 58, i * 6, 6, WARNA_PUTIH);  // progress bar
    display.display();
    delay(100);
  }
}
