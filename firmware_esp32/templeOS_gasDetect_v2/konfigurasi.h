#ifndef KONFIGURASI_H
#define KONFIGURASI_H

// ============================================================================
// KONFIGURASI WIFI & MQTT - ubah sesuai jaringan Anda
// ============================================================================

// 1 = kirim lewat MQTT (WiFi) + Serial,  0 = Serial USB saja (paling hemat daya)
#define PAKAI_WIFI 1   // 1 = Wi-Fi + MQTT + portal setup templeOS-Setup (default); 0 = USB Serial saja

// Konfigurasi MQTT
// broker.hivemq.com = broker publik gratis (butuh internet, tanpa login).
// Untuk mode offline: ganti dengan IP laptop yang menjalankan Mosquitto, misal "192.168.1.10".
const char* mqtt_server = "broker.hivemq.com";
const int   mqtt_port   = 1883;

// Topik MQTT - satu nilai per topik (untuk dashboard MQTT umum / MQTT Explorer)
const char* topic_persentase = "templeOS/gas/persentase";  // contoh: "12.50"
const char* topic_status     = "templeOS/gas/status";      // "AMAN" / "WASPADA" / "BAHAYA"
const char* topic_adc        = "templeOS/gas/adc";         // contoh: "512"
const char* topic_suhu       = "templeOS/gas/suhu";        // contoh: "30.5"
const char* topic_kelembapan = "templeOS/gas/kelembapan";  // contoh: "67"

// Topik untuk dashboard Streamlit (app.py)
const char* topic_data    = "templeOS/gas/data";     // semua nilai dalam 1 JSON
const char* topic_koneksi = "templeOS/gas/koneksi";  // "online" / "offline" (Last Will)

#endif
