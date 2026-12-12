#ifndef KONFIGURASI_H
#define KONFIGURASI_H

#define PAKAI_WIFI 1   // 1 = Wi-Fi + MQTT + portal setup templeOS-Setup (default); 0 = USB Serial saja

const char* mqtt_server = "broker.hivemq.com";
const int   mqtt_port   = 1883;

// Topik MQTT
const char* topic_persentase = "templeOS/gas/persentase";  // contoh: "12.50"
const char* topic_status     = "templeOS/gas/status";      // "AMAN" / "WASPADA" / "BAHAYA"
const char* topic_adc        = "templeOS/gas/adc";         // contoh: "512"
const char* topic_suhu       = "templeOS/gas/suhu";        // contoh: "30.5"
const char* topic_kelembapan = "templeOS/gas/kelembapan";  // contoh: "67"

// Topik untuk dashboard Streamlit
const char* topic_data    = "templeOS/gas/data";
const char* topic_koneksi = "templeOS/gas/koneksi";

#endif
