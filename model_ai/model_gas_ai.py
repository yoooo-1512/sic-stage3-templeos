"""
model_gas_ai.py - Model AI (Decision Tree) penentu status gas LPG
=====================================================================
Melatih Decision Tree dari DATASET_GAS_TEMPLEOS_700.csv memakai fitur
GAS ADC (0 - 4095), lalu menebak kategori AMAN / WASPADA / BAHAYA.

Tanpa library tambahan (cukup Python 3).

Cara pakai:
  python model_gas_ai.py                 -> latih, tampilkan akurasi & aturan, lalu tanya ADC
  python model_gas_ai.py 26 250 900 3000 -> langsung tebak beberapa nilai ADC
  python model_gas_ai.py --ekspor        -> juga buat file model_gas_baru.h untuk ESP32

Kenapa hanya memakai gas?
  Di dataset ini semua data WASPADA direkam pada suhu <= 31.6 C dan semua
  data BAHAYA pada suhu >= 32.3 C. Jika suhu ikut dipakai, model "belajar"
  bahwa ruangan panas = BAHAYA, padahal itu kebetulan saat merekam data.
"""

import csv
import os
import random
import sys

FOLDER = os.path.dirname(os.path.abspath(__file__))
FILE_DATASET = os.path.join(FOLDER, "DATASET_GAS_TEMPLEOS_700.csv")
FILE_HEADER = os.path.join(FOLDER, "model_gas_baru.h")

LABEL = {0: "AMAN", 1: "WASPADA", 2: "BAHAYA"}
KEDALAMAN_MAKS = 3      # batas kedalaman pohon (cukup untuk 3 kategori)
MIN_SAMPEL = 5          # jumlah data minimum agar sebuah cabang boleh dipecah lagi


# =====================================================================
# 1. MEMBACA DATASET
# =====================================================================
def baca_dataset(path):
    """Kembalikan daftar (gas, label_id)."""
    data = []
    with open(path, encoding="utf-8") as f:
        for baris in csv.DictReader(f):
            data.append((float(baris["gas"]), int(baris["label_id"])))
    return data


# =====================================================================
# 2. MELATIH DECISION TREE (algoritma CART + Gini)
# =====================================================================
# Pohon disimpan sebagai dict:
#   daun   : {"daun": True, "kelas": 1, "jumlah": [n_aman, n_waspada, n_bahaya]}
#   cabang : {"daun": False, "ambang": 335.5, "kiri": {...}, "kanan": {...}}
#            -> gas <= ambang ke kiri, gas > ambang ke kanan

def hitung_jumlah(data):
    jumlah = [0, 0, 0]
    for _, label in data:
        jumlah[label] += 1
    return jumlah


def gini(jumlah):
    """Ketidakmurnian: 0 = semua data satu kategori, makin besar makin campur."""
    total = sum(jumlah)
    if total == 0:
        return 0.0
    return 1.0 - sum((n / total) ** 2 for n in jumlah)


def cari_pemisah_terbaik(data):
    """Coba semua titik tengah antar nilai gas, pilih yang paling memurnikan data."""
    data = sorted(data)
    total = len(data)
    jumlah_kiri = [0, 0, 0]
    jumlah_kanan = hitung_jumlah(data)
    terbaik = None   # (skor_gini, ambang)

    for i in range(total - 1):
        gas, label = data[i]
        jumlah_kiri[label] += 1
        jumlah_kanan[label] -= 1
        gas_berikut = data[i + 1][0]
        if gas == gas_berikut:
            continue                      # tidak bisa memisah nilai yang sama
        n_kiri = i + 1
        n_kanan = total - n_kiri
        skor = (n_kiri * gini(jumlah_kiri) + n_kanan * gini(jumlah_kanan)) / total
        if terbaik is None or skor < terbaik[0]:
            terbaik = (skor, (gas + gas_berikut) / 2)
    return terbaik


def latih_pohon(data, kedalaman=0):
    jumlah = hitung_jumlah(data)
    kelas = jumlah.index(max(jumlah))
    daun = {"daun": True, "kelas": kelas, "jumlah": jumlah}

    # Berhenti jika sudah murni, terlalu dalam, atau datanya terlalu sedikit
    if gini(jumlah) == 0 or kedalaman >= KEDALAMAN_MAKS or len(data) < MIN_SAMPEL:
        return daun

    pemisah = cari_pemisah_terbaik(data)
    if pemisah is None or pemisah[0] >= gini(jumlah):
        return daun                       # pemisahan tidak membuat data lebih murni

    ambang = pemisah[1]
    kiri = [d for d in data if d[0] <= ambang]
    kanan = [d for d in data if d[0] > ambang]
    return {"daun": False, "ambang": ambang,
            "kiri": latih_pohon(kiri, kedalaman + 1),
            "kanan": latih_pohon(kanan, kedalaman + 1)}


# =====================================================================
# 3. MEMAKAI MODEL
# =====================================================================
def prediksi(pohon, gas):
    """Kembalikan (label_id, keyakinan 0-1)."""
    simpul = pohon
    while not simpul["daun"]:
        simpul = simpul["kiri"] if gas <= simpul["ambang"] else simpul["kanan"]
    keyakinan = simpul["jumlah"][simpul["kelas"]] / sum(simpul["jumlah"])
    return simpul["kelas"], keyakinan


def tampilkan_aturan(pohon, indent=""):
    """Cetak pohon sebagai aturan if/else yang mudah dibaca."""
    if pohon["daun"]:
        print(f"{indent}-> {LABEL[pohon['kelas']]}  (data latih: {pohon['jumlah']})")
        return
    print(f"{indent}jika gas <= {pohon['ambang']:.1f}:")
    tampilkan_aturan(pohon["kiri"], indent + "    ")
    print(f"{indent}jika gas >  {pohon['ambang']:.1f}:")
    tampilkan_aturan(pohon["kanan"], indent + "    ")


# =====================================================================
# 4. EVALUASI (80% latih, 20% uji)
# =====================================================================
def evaluasi(data):
    acak = data[:]
    random.Random(42).shuffle(acak)       # seed tetap agar hasil bisa diulang
    batas = int(len(acak) * 0.8)
    data_latih, data_uji = acak[:batas], acak[batas:]

    pohon = latih_pohon(data_latih)
    matriks = [[0, 0, 0] for _ in range(3)]   # baris = asli, kolom = tebakan
    for gas, asli in data_uji:
        tebakan, _ = prediksi(pohon, gas)
        matriks[asli][tebakan] += 1
    benar = sum(matriks[i][i] for i in range(3))
    return benar / len(data_uji), matriks, len(data_latih), len(data_uji)


# =====================================================================
# 5. EKSPOR KE ESP32 (model_gas.h)
# =====================================================================
def kode_c(pohon, indent="    "):
    if pohon["daun"]:
        return [f"{indent}return {pohon['kelas']};   // {LABEL[pohon['kelas']]}"]
    baris = [f"{indent}if (gas <= {pohon['ambang']:.1f}f) {{"]
    baris += kode_c(pohon["kiri"], indent + "    ")
    baris += [f"{indent}}} else {{"]
    baris += kode_c(pohon["kanan"], indent + "    ")
    baris += [f"{indent}}}"]
    return baris


def ekspor_header(pohon, path):
    isi = ["#ifndef MODEL_GAS_H", "#define MODEL_GAS_H", "",
           "// Dibuat otomatis oleh model_gas_ai.py dari DATASET_GAS_TEMPLEOS_700.csv",
           "// Decision Tree, fitur: gas ADC. Output: 0 = AMAN, 1 = WASPADA, 2 = BAHAYA", "",
           "static inline int predict_gas(float gas, float suhu, float kelembapan) {",
           "    (void)suhu;", "    (void)kelembapan;"]
    isi += kode_c(pohon)
    isi += ["}", "", "#endif // MODEL_GAS_H", ""]
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(isi))


# =====================================================================
# 6. PROGRAM UTAMA
# =====================================================================
def tebak_dan_cetak(pohon, teks):
    try:
        gas = float(teks)
    except ValueError:
        print(f"  '{teks}' bukan angka.")
        return
    if not 0 <= gas <= 4095:
        print("  Nilai ADC harus 0 - 4095.")
        return
    kelas, yakin = prediksi(pohon, gas)
    print(f"  Gas ADC {gas:>6.0f}  ->  {LABEL[kelas]:<8} (keyakinan {yakin * 100:.0f}%)")


def main():
    data = baca_dataset(FILE_DATASET)
    jumlah = hitung_jumlah(data)
    print(f"Dataset: {len(data)} baris  (AMAN {jumlah[0]}, WASPADA {jumlah[1]}, BAHAYA {jumlah[2]})")

    akurasi, matriks, n_latih, n_uji = evaluasi(data)
    print(f"\nAkurasi data uji: {akurasi * 100:.1f}%  (latih {n_latih}, uji {n_uji})")
    print("Matriks kebingungan (baris = asli, kolom = tebakan):")
    print(f"{'':>10}{'AMAN':>9}{'WASPADA':>9}{'BAHAYA':>9}")
    for i in range(3):
        print(f"{LABEL[i]:>10}" + "".join(f"{n:>9}" for n in matriks[i]))

    pohon = latih_pohon(data)               # model akhir dilatih dengan SEMUA data
    print("\nAturan yang dipelajari model:")
    tampilkan_aturan(pohon)

    argumen = [a for a in sys.argv[1:] if a != "--ekspor"]
    if "--ekspor" in sys.argv:
        ekspor_header(pohon, FILE_HEADER)
        print(f"\nModel diekspor ke {FILE_HEADER}")

    print()
    if argumen:
        for teks in argumen:
            tebak_dan_cetak(pohon, teks)
        return

    print("Masukkan nilai gas ADC (0-4095). Kosongkan lalu Enter untuk keluar.")
    for i in range(0, 1095):
        teks = str(i)
        tebak_dan_cetak(pohon, teks)


if __name__ == "__main__":
    main()
