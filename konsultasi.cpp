/*
 * Program       : Sistem Konsultasi Dokter dan Pasien (C++)
 * Struktur Data : Queue (Antrian) - Array Sirkular
 * Prinsip       : FIFO (First In First Out)
 *
 * Fitur:
 *   - Daftar pasien ke poli tertentu (Umum/Gigi/Anak/Mata)
 *   - Panggil pasien berikutnya (dequeue)
 *   - Lihat antrian + estimasi waktu tunggu
 *   - Simpan & muat antrian ke file (data tidak hilang saat program ditutup)
 *
 * Catatan: Queue dibuat manual (class) agar cocok untuk tugas Struktur Data,
 *          bukan memakai std::queue dari STL.
 */

#include <iostream>
#include <fstream>
#include <string>
#include <limits>

using namespace std;

const int    MAX          = 100;   // kapasitas maksimal antrian
const int    WAKTU_LAYAN  = 10;    // rata-rata 10 menit per pasien
const string FILE_DATA    = "antrian.txt";

/* ---- Struktur data pasien ---- */
struct Pasien {
    int    id;
    string nama;
    string poli;
    string keluhan;
};

/* ---- Class Queue (antrian) ---- */
class Queue {
private:
    Pasien data[MAX];
    int front;   // posisi pasien terdepan
    int rear;    // posisi pasien terakhir
    int count;   // jumlah pasien dalam antrian

public:
    Queue() : front(0), rear(-1), count(0) {}

    bool isEmpty() const { return count == 0; }
    bool isFull()  const { return count == MAX; }
    int  ukuran()  const { return count; }

    /* Akses pasien ke-i secara logis (i = 0 -> paling depan) */
    const Pasien& at(int i) const {
        return data[(front + i) % MAX];
    }

    /* 1) Daftar pasien -> masuk antrian (ENQUEUE). echo=false untuk load file */
    bool enqueue(const Pasien &p, bool echo = true) {
        if (isFull()) {
            if (echo) cout << "\n[!] Antrian penuh, pasien tidak bisa didaftarkan.\n";
            return false;
        }
        rear = (rear + 1) % MAX;
        data[rear] = p;
        count++;
        if (echo) {
            cout << "\n[OK] Pasien \"" << p.nama << "\" terdaftar di Poli " << p.poli << ".\n";
            cout << "     Posisi antrian ke-" << count
                 << ", estimasi tunggu " << (count - 1) * WAKTU_LAYAN << " menit.\n";
        }
        return true;
    }

    /* 2) Panggil pasien berikutnya -> keluar antrian (DEQUEUE) */
    Pasien dequeue() {
        Pasien kosong{0, "", "", ""};
        if (isEmpty()) {
            cout << "\n[!] Antrian kosong, tidak ada pasien.\n";
            return kosong;
        }
        Pasien p = data[front];
        front = (front + 1) % MAX;
        count--;
        return p;
    }
};

/* Pilih jenis poli -> mengembalikan nama poli */
string pilihPoli() {
    int p;
    cout << "Pilih Poli:\n";
    cout << "  1. Umum\n  2. Gigi\n  3. Anak\n  4. Mata\n";
    cout << "Pilihan poli: ";
    cin >> p;
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // buang newline
    switch (p) {
        case 1: return "Umum";
        case 2: return "Gigi";
        case 3: return "Anak";
        case 4: return "Mata";
        default: return "Umum";
    }
}

/* Menampilkan seluruh isi antrian + estimasi waktu */
void tampilkanAntrian(const Queue &q) {
    if (q.isEmpty()) {
        cout << "\nAntrian kosong.\n";
        return;
    }
    cout << "\n========== DAFTAR ANTRIAN PASIEN ==========\n";
    for (int i = 0; i < q.ukuran(); i++) {
        const Pasien &p = q.at(i);
        int tunggu = i * WAKTU_LAYAN;
        cout << (i + 1) << ". [ID " << p.id << "] " << p.nama << " | Poli " << p.poli << "\n";
        cout << "    Keluhan        : " << p.keluhan << "\n";
        cout << "    Estimasi tunggu: " << tunggu << " menit\n";
    }
    cout << "Total: " << q.ukuran() << " pasien\n";
    cout << "===========================================\n";
}

/* Simpan antrian ke file */
void saveQueue(const Queue &q) {
    ofstream f(FILE_DATA);
    if (!f) {
        cout << "\n[!] Gagal menyimpan data ke file.\n";
        return;
    }
    f << q.ukuran() << "\n";
    for (int i = 0; i < q.ukuran(); i++) {
        const Pasien &p = q.at(i);
        f << p.id << "|" << p.nama << "|" << p.poli << "|" << p.keluhan << "\n";
    }
    f.close();
    cout << "\n[i] " << q.ukuran() << " pasien disimpan ke \"" << FILE_DATA << "\".\n";
}

/* Muat antrian dari file (kalau ada) */
void loadQueue(Queue &q, int &nextId) {
    ifstream f(FILE_DATA);
    if (!f) return; // belum ada file, mulai dari kosong

    int n;
    if (!(f >> n)) { f.close(); return; }
    string sisa;
    getline(f, sisa); // buang newline setelah angka

    for (int i = 0; i < n && !q.isFull(); i++) {
        string line;
        if (!getline(f, line)) break;

        // format: id|nama|poli|keluhan
        size_t b1 = line.find('|');
        size_t b2 = (b1 == string::npos) ? string::npos : line.find('|', b1 + 1);
        size_t b3 = (b2 == string::npos) ? string::npos : line.find('|', b2 + 1);
        if (b1 == string::npos || b2 == string::npos || b3 == string::npos) continue;

        Pasien p;
        p.id      = stoi(line.substr(0, b1));
        p.nama    = line.substr(b1 + 1, b2 - b1 - 1);
        p.poli    = line.substr(b2 + 1, b3 - b2 - 1);
        p.keluhan = line.substr(b3 + 1);

        q.enqueue(p, false); // masuk diam-diam (tanpa pesan)
        if (p.id >= nextId) nextId = p.id + 1;
    }
    f.close();
    if (q.ukuran() > 0)
        cout << "[i] " << q.ukuran() << " pasien dimuat dari \"" << FILE_DATA << "\".\n";
}

int main() {
    Queue antrian;
    int nextId = 1;

    loadQueue(antrian, nextId);   // muat data lama kalau ada

    int pilihan;
    do {
        cout << "\n=== SISTEM KONSULTASI DOKTER & PASIEN ===\n";
        cout << "1. Daftar Pasien (Masuk Antrian)\n";
        cout << "2. Panggil Pasien Berikutnya\n";
        cout << "3. Lihat Antrian + Estimasi Tunggu\n";
        cout << "0. Keluar\n";
        cout << "Pilih menu: ";
        cin >> pilihan;
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // buang newline

        switch (pilihan) {
            case 1: {
                Pasien p;
                p.id = nextId++;

                cout << "Nama pasien  : ";
                getline(cin, p.nama);

                p.poli = pilihPoli();

                cout << "Keluhan      : ";
                getline(cin, p.keluhan);

                antrian.enqueue(p);
                break;
            }
            case 2: {
                Pasien p = antrian.dequeue();
                if (p.id != 0) {
                    cout << "\n>>> Silakan masuk, " << p.nama << " (ID " << p.id << ") - Poli " << p.poli << ".\n";
                    cout << "    Keluhan: " << p.keluhan << "\n";
                    cout << "    Sisa antrian: " << antrian.ukuran() << " pasien.\n";
                }
                break;
            }
            case 3:
                tampilkanAntrian(antrian);
                break;
            case 0:
                saveQueue(antrian);
                cout << "\nTerima kasih! Program selesai.\n";
                break;
            default:
                cout << "\n[!] Pilihan tidak valid.\n";
        }
    } while (pilihan != 0);

    return 0;
}
