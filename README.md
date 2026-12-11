# templeOS — Smart Gas Leakage Detection System

Samsung Innovation Campus Batch 8 — Stage 3

Sistem pendeteksi kebocoran gas LPG: ESP32 + MQ-2 + DHT11 + OLED dengan model AI yang berjalan
di perangkat, dashboard Streamlit, panggilan Telegram, dan AI Assistant (Google Gemini).

## Alur sistem

```
Sensor MQ-2 + DHT11 → ESP32 (model AI) → LED / buzzer / OLED
                              │
                        MQTT / USB Serial
                              ↓
                    Dashboard Streamlit → panggilan Telegram
                              ↓
                    AI Assistant (Gemini)
```

Alarm lokal tetap bekerja tanpa internet. Gemini hanya menjelaskan hasil, tidak menentukan status.

## Isi repository

| Folder | Isi |
|---|---|
| [`dashboard_gas/app.py`](dashboard_gas/app.py) | Dashboard, AI Assistant (LLM), dan panggilan Telegram dalam satu file |
| [`dashboard_gas/`](dashboard_gas/) | File pendukung dashboard dan [panduan lengkap](dashboard_gas/README.md) |
| [`firmware_esp32/`](firmware_esp32/) | Sketch Arduino ESP32 (utama: `templeOS_gasDetect_mqtt`) |
| [`model_ai/`](model_ai/) | Dataset, skrip training, dan model hasil ekspor |

## Menjalankan dashboard

Memakai Python 3.12.

```powershell
cd dashboard_gas
python -m venv .venv
.\.venv\Scripts\python.exe -m pip install -r requirements.txt
.\.venv\Scripts\python.exe -m streamlit run app.py
```

Untuk AI Assistant dan Telegram, salin `.env.example` menjadi `.env` lalu isi kunci Anda sendiri.
Tidak ada API key atau password di repository ini.
