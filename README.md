# Konsultasi Dokter dan Pasien

Program sederhana **Tugas Struktur Data** yang mengimplementasikan **Queue (Antrian)** dengan prinsip **FIFO** (First In First Out) menggunakan bahasa **C++**.

## Fitur
- Daftar pasien ke poli tertentu (Umum / Gigi / Anak / Mata)
- Panggil pasien berikutnya (dequeue, sesuai urutan antrian)
- Lihat antrian + estimasi waktu tunggu
- Simpan & muat antrian ke file (`antrian.txt`) agar data tidak hilang

## Struktur Data
- `Queue` dibuat manual pakai `class` (array sirkular) — **bukan** `std::queue`.
- Operasi utama:
  - `enqueue` → pasien masuk antrian (belakang)
  - `dequeue` → pasien paling depan dilayani
  - `isEmpty` / `isFull` / `ukuran`

## Rumus Estimasi Tunggu
```
estimasi = posisi_antrian × WAKTU_LAYAN (default 10 menit)
```
Pasien terdepan (posisi 0) = sedang dilayani.

## Cara Compile & Jalankan
```bash
g++ konsultasi.cpp -o konsultasi
./konsultasi        # Linux/Mac
konsultasi.exe      # Windows
```
Atau buka `konsultasi.cpp` di Dev-C++ / Code::Blocks lalu Compile & Run (F11).

## Contoh alur
1. Menu `1` → daftarkan pasien (isi nama, poli, keluhan)
2. Menu `3` → lihat antrian + estimasi tunggu
3. Menu `2` → panggil pasien paling depan (bukti FIFO)
4. Menu `0` → keluar (data otomatis tersimpan ke `antrian.txt`)

## Penulis
- **aakbarrs** (saputrahardianakbar@gmail.com)
