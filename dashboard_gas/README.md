# templeOS — Dashboard Pendeteksi Kebocoran Gas LPG

Dashboard Streamlit (tema gelap/terang, tanpa CDN sehingga tampil tanpa internet) untuk memantau ESP32 + MQ-2 + DHT11.
Jalur komunikasi: **MQTT (utama)** → **USB Serial (cadangan)**. Tidak ada data dummy:
jika ESP32 tidak mengirim data, semua nilai tampil **"–"** dan status **TIDAK TERDETEKSI**.
Saat status **WASPADA** atau **BAHAYA**, dashboard mengirim pesan rinci lalu **menelepon Telegram** otomatis (suara WASPADA berbeda dari suara BAHAYA).

## 1. Struktur folder

```
dashboard_gas/
├── app.py                 ← kode utama dalam satu file:
│                            BAGIAN 1 keamanan rahasia (.env)
│                            BAGIAN 2 AI Assistant / LLM (Gemini)
│                            BAGIAN 3 MQTT, Serial, failover, CSV, panggilan Telegram, seluruh UI
│                            BAGIAN 4 login Telegram (python app.py login)
├── live_realtime.py       ← server data real-time untuk tampilan dashboard
├── buat_audio_peringatan.py ← membuat file suara peringatan
├── requirements.txt
├── .env.example           ← salin jadi .env, lalu isi
├── peringatan_*.mp3       ← audio yang diputar saat telepon
├── jalankan_dashboard.bat
├── .streamlit/config.toml
├── mosquitto/mosquitto.conf          ← broker MQTT lokal (opsional, untuk offline)
├── (sketch ESP32 ada di ../firmware_esp32/templeOS_gasDetect_mqtt/)
├── config.json            ← dibuat otomatis (pengaturan dari halaman Pengaturan)
└── data/riwayat_YYYY-MM-DD.csv       ← dibuat otomatis, rekaman per hari
```

Wi-Fi ESP32 diatur lewat captive portal di ESP32 sendiri (hotspot `templeOS-Setup`), bukan dari dashboard.

## 2. Instalasi

```powershell
cd dashboard_gas
python -m venv .venv
.\.venv\Scripts\python.exe -m pip install -r requirements.txt
```

## 3. Menjalankan

Klik 2x `jalankan_dashboard.bat`, atau `streamlit run app.py`, lalu buka http://localhost:8501.

Dashboard (dan panggilan Telegram) hanya bekerja selama proses Streamlit berjalan dan halaman
sudah dibuka minimal sekali. Setelah itu tab browser boleh ditutup.

## 4. Konfigurasi MQTT & Serial

| Pengaturan | Bawaan | Keterangan |
|---|---|---|
| Broker | `broker.hivemq.com:1883` | publik, butuh internet. Offline: `localhost` + Mosquitto |
| Topik data | `templeOS/gas/data` | JSON dari ESP32 |
| Topik koneksi | `templeOS/gas/koneksi` | `online` / `offline` (Last Will) |
| Timeout MQTT | 5 detik | MQTT diam selama ini → pindah ke Serial |
| Port Serial | `AUTO` | cari CP210x / CH340 otomatis, atau pilih `COMx` |

Semua bisa diubah di halaman **Pengaturan** (tersimpan di `config.json`).
Topik harus sama persis dengan `konfigurasi.h` di ESP32 (huruf besar/kecil berpengaruh).

Data mode uji ESP32 (`"sim":1`) diabaikan dashboard, sehingga tidak memicu Telegram.

## 5. Failover & anti data ganda

- Setiap 0,5 detik: **MQTT** (jika ada data < 5 dtk) → **SERIAL** → **TIDAK TERDETEKSI**.
- Serial tetap dibaca sebagai siaga, tetapi datanya baru dipakai saat MQTT bermasalah.
- Setiap data punya `boot` + `seq`. Nomor yang sudah pernah diterima ditolak.
- Saat upload sketch dari Arduino IDE: matikan **Aktifkan Serial** di Pengaturan (port COM hanya bisa dipakai satu program).

## 6. Panggilan Telegram saat WASPADA & BAHAYA

- WASPADA: pesan kuning (kategori, gas ADC, level, jam, suhu/RH, saran) lalu telepon dengan `peringatan_waspada.mp3` ("terdeteksi tanda gas, kondisi waspada"). Tiga file suara (`peringatan_tes/waspada/bahaya.mp3`) dibuat dengan `python buat_audio_peringatan.py` (gTTS bila terpasang, perlu internet saat membuat; bila tidak, suara Windows offline).
- BAHAYA: pesan merah lalu telepon dengan `peringatan_bahaya.mp3` ("bahaya, kebocoran gas, segera evakuasi"). 
- Telepon hanya **satu kali setiap kategori berganti**; selama kategori tetap sama tidak menelepon ulang. Naik dari WASPADA ke BAHAYA langsung menelepon. Turun kategori (BAHAYA→WASPADA, atau kembali AMAN) baru dihitung setelah bertahan 30 detik.


1. Buat API ID & API HASH di https://my.telegram.org → *API development tools*.
2. Salin `.env.example` menjadi `.env`, lalu isi `TG_API_ID` dan `TG_API_HASH`.
3. Login sekali **dengan Python .venv** (Python 3.14+ tidak didukung Pyrogram):
   `.\.venv\Scripts\python.exe app.py login` (masukkan nomor HP & kode OTP).
   Setelah berhasil, izin file `.session` dan `.env` dikunci agar hanya akun Windows-mu yang bisa membukanya.
4. Jalankan ulang dashboard → **Pengaturan → Panggilan Telegram**: isi penerima (akun **lain** yang sudah setuju),
   klik **Tes panggilan sekarang**. Jika berhasil, nyalakan **Telepon otomatis saat status BAHAYA**.

| Kondisi | Tindakan |
|---|---|
| Status BAHAYA & data masih segar | kirim pesan + telepon |
| Berhasil diangkat | ulangi setelah *jeda* (bawaan 5 menit) jika masih BAHAYA |
| Tidak diangkat / ditolak / gagal | coba lagi setelah 60 detik |

## 7. AI Assistant (Google Gemini)

Menu **AI Assistant** memakai LLM `gemini-3.5-flash-lite` untuk **menjelaskan** hasil deteksi dan memberi
**rekomendasi** berdasarkan data sensor. Status AMAN/WASPADA/BAHAYA tetap diputuskan model AI di ESP32.

**Pasang:**
1. Buat API key gratis di https://aistudio.google.com/apikey.
2. Buka `.env`, isi `GEMINI_API_KEY=key_kamu` (model bisa diganti lewat `GEMINI_MODEL`).
3. `.\.venv\Scripts\python.exe -m pip install google-genai`, lalu jalankan ulang dashboard.
   Key di `.env` dibaca ulang setiap bertanya, jadi mengganti key tidak perlu restart.

**Keamanan API key:** hanya disimpan di `.env` (sudah di `.gitignore`), tidak ada di kode/`config.json`,
tidak ditampilkan di dashboard, dan disensor dari pesan error. Jangan kirim `.env` ke siapa pun.

**Arsitektur:**
```
ESP32 (MQ-2 + DHT11 + decision tree) --MQTT/Serial--> Dashboard Streamlit
      |                                                   | susun konteks (app.py)   
  LED/buzzer/OLED (offline)                               v
                                                  Gemini API --> jawaban di menu AI Assistant
```

**Konteks yang dikirim ke LLM** (bisa dilihat di halaman, tombol *Lihat konteks*): jalur koneksi, data sensor
terkini (atau "TIDAK TERSEDIA"), status resmi ESP32, jalur aturan decision tree yang menghasilkan status itu,
ringkasan 30 menit terakhir (min/rata/maks, tren, jumlah status, perubahan status), dan notifikasi terbaru.
ESP32 tidak mengirim *confidence score*, sehingga LLM diberi tahu bahwa nilai itu **tidak tersedia**.

**Aturan untuk LLM:** hanya memakai angka dari konteks, tidak mengarang nilai sensor/confidence, menyatakan jika
data tidak ada, mengutamakan langkah keselamatan saat BAHAYA, dan menyebut bahwa sarannya bukan pengganti alarm.

**Jika internet/API mati:** hanya halaman AI yang menampilkan pesan error; dashboard, failover, Telegram, dan
alarm ESP32 tetap berjalan.

**Contoh interaksi:**
> **Pengguna:** Kenapa statusnya WASPADA?
> **Asisten:** Gas ADC 512 dengan suhu 30,5 °C. Model melewati aturan suhu ≤ 31,95 → gas > 329,5 → suhu ≤ 31,75,
> sehingga hasilnya WASPADA. Periksa selang & regulator dan buka ventilasi. *(Saran ini tidak menggantikan alarm ESP32.)*

## Catatan penting

- **Alarm utama tetap di ESP32** (LED, buzzer, OLED), bekerja walau laptop/internet mati.
- `.env` dan `*.session` memberi akses ke akun Telegram-mu. Jangan dibagikan (sudah masuk `.gitignore`).
- Broker publik HiveMQ bisa dikirimi data palsu oleh siapa saja. Ganti awalan topik dengan nama acak
  (misal `templeOS-x7k29q/gas/data`) di `konfigurasi.h` **dan** di Pengaturan.
- Setelah mengedit `app.py`, hentikan Streamlit (Ctrl+C) lalu jalankan lagi.

## Catatan redesain UI
- Halaman: Dashboard, Riwayat Data, AI Assistant, Pengaturan, Tentang Sistem (arsitektur, evaluasi model, aktuator, panduan).
- Tema gelap/terang lewat saklar di sidebar (tersimpan di `config.json`); responsif desktop & mobile.
- Evaluasi model dihitung dari `model_ai/` dataset dengan model RF yang dipakai ESP32. Nilainya **bukan** hold-out dan **bukan** hasil hardware; untuk laporan, buat split train/test sendiri.
- Jika Gemini tidak tersedia (offline/kuota/timeout), AI Assistant menampilkan **Ringkasan lokal otomatis** yang diberi label jelas, bukan jawaban Gemini. Gemini hanya menjelaskan, tidak menentukan klasifikasi atau mengendalikan alarm.
- Paket error sensor dari firmware (MQ-2 tidak terbaca, DHT11 tidak valid) ditampilkan sebagai "Sensor Error", bukan nilai 0 atau AMAN.
