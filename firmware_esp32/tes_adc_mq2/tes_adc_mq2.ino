// ============================================================================
// TES ADC MQ-2 - hanya membaca GPIO34, tanpa OLED, DHT, WiFi, LED, buzzer.
// Buka Serial Monitor (115200) untuk melihat hasilnya.
//
// Langkah tes (lihat penjelasan di chat):
//   1. Cabut kabel AO dari MQ-2, sentuhkan ujung kabel GPIO34 ke pin 3V3 ESP32
//      -> harus terbaca ~4095 (sekitar 3300 mV)
//   2. Sentuhkan ke GND -> harus terbaca 0
//      Jika 1 & 2 benar: pin ESP32 sehat, masalah ada di MQ-2 / dayanya.
//   3. Sambungkan lagi ke AO MQ-2, tunggu 2 menit, beri gas -> angka harus naik.
// ============================================================================

#define PIN_MQ2 34

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  delay(500);
  Serial.println("=== TES ADC MQ-2 (GPIO34) ===");
}

void loop() {
  int adc = analogRead(PIN_MQ2);
  int mv  = analogReadMilliVolts(PIN_MQ2);
  Serial.printf("ADC: %4d   Tegangan: %4d mV   (detik ke-%lu)\n", adc, mv, millis() / 1000);
  delay(300);
}
