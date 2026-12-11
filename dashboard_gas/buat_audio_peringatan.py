"""
buat_audio_peringatan.py - membuat 3 file suara untuk panggilan Telegram (isi suara berbeda):
  peringatan_tes.mp3      -> tes panggilan manual
  peringatan_waspada.mp3  -> status WASPADA ("ada tanda gas, kondisi waspada")
  peringatan_bahaya.mp3   -> status BAHAYA  ("bahaya, kebocoran gas, segera evakuasi")

Suara: memakai gTTS (suara Indonesia, perlu internet saat membuat file) bila terpasang  (pip install gTTS);
bila tidak, memakai suara bawaan Windows (offline, aksen Inggris tetapi masih terbaca).
Ubah kalimat pada DAFTAR bila perlu, lalu jalankan:  python buat_audio_peringatan.py
Perlu ffmpeg untuk konversi & menaikkan volume.
"""
import os, shutil, subprocess, sys, tempfile

FOLDER = os.path.dirname(os.path.abspath(__file__))
DAFTAR = {
    "peringatan_tes.mp3": (
        "Ini adalah tes panggilan dari sistem templeOS Smart Gas Detector. "
        "Sambungan Telegram berfungsi dengan baik. Tidak ada gas yang terdeteksi. Terima kasih."),
    "peringatan_waspada.mp3": (
        "Perhatian. Perhatian. Terdeteksi tanda adanya gas di ruangan Anda. Kondisi saat ini waspada. "
        "Mohon segera periksa sumber gas, tutup regulator, dan buka jendela. "
        "Saya ulangi. Terdeteksi tanda adanya gas. Kondisi waspada."),
    "peringatan_bahaya.mp3": (
        "Bahaya! Bahaya! Terdeteksi kebocoran gas di ruangan Anda. "
        "Segera matikan semua api dan jangan menyalakan saklar listrik. "
        "Tutup regulator tabung, buka pintu dan jendela, lalu tinggalkan ruangan sekarang. "
        "Saya ulangi. Bahaya. Kebocoran gas."),
}
FFMPEG = shutil.which("ffmpeg")
if not FFMPEG:
    sys.exit("ffmpeg tidak ditemukan. Pasang ffmpeg lebih dulu (winget install ffmpeg).")

try:
    from gtts import gTTS
except ImportError:
    gTTS = None


def buat_mentah(teks, tujuan):
    """Tulis audio mentah ke 'tujuan' (mp3 bila gTTS, wav bila suara Windows)."""
    if gTTS is not None:
        gTTS(teks, lang="id").save(tujuan)
        return
    txt = tujuan + ".txt"
    with open(txt, "w", encoding="utf-8") as f:
        f.write(teks)
    ps = ("Add-Type -AssemblyName System.Speech;"
          "$s=New-Object System.Speech.Synthesis.SpeechSynthesizer;"
          "$s.Rate=-2;"
          f"$s.SetOutputToWaveFile('{tujuan}');"
          f"$s.Speak([IO.File]::ReadAllText('{txt}',[Text.Encoding]::UTF8));$s.Dispose()")
    subprocess.run(["powershell", "-NoProfile", "-Command", ps], check=True)
    os.remove(txt)


ext = ".mp3" if gTTS is not None else ".wav"
print("Mesin suara:", "gTTS (Indonesia)" if gTTS is not None else "Windows SAPI (offline)")
with tempfile.TemporaryDirectory() as tmp:
    for nama, teks in DAFTAR.items():
        mentah = os.path.join(tmp, "mentah" + ext)
        buat_mentah(teks, mentah)
        tujuan = os.path.join(FOLDER, nama)
        subprocess.run([FFMPEG, "-y", "-v", "error", "-i", mentah, "-af", "volume=2.0", tujuan], check=True)
        os.remove(mentah)
        print("Dibuat:", tujuan)
