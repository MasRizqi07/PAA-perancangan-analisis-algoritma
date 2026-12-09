#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
using namespace std;

struct Pelanggan {
    int id;
    int waktuLayanan;
};

// Comparator pengurutan menaik (non-decreasing order) berdasarkan waktu layanan
bool bandingkanWaktu(const Pelanggan &a, const Pelanggan &b) {
    return a.waktuLayanan < b.waktuLayanan;                     // 1
}

void jalankanPenjadwalanGreedy(vector<Pelanggan> daftar) {
    int n = static_cast<int>(daftar.size());                    // 1

    // Strategi Greedy: urutkan pelanggan berdasarkan waktu layanan terkecil (menaik)
    sort(daftar.begin(), daftar.end(), bandingkanWaktu);        // n log n

    long long waktuKumulatif = 0;                               // 1
    long long totalWaktuSistem = 0;                             // 1

    cout << "\n--- Urutan Pelayanan Optimal (Shortest Job First) ---\n"; // 1
    cout << "Urutan Pelanggan : ";                              // 1
    for (int i = 0; i < n; i++) {                               // 1   // n   // n
        cout << "P" << daftar[i].id << (i + 1 < n ? " -> " : "\n"); // n
    }

    cout << "\nRincian Waktu di Dalam Sistem:\n";                // 1
    for (int i = 0; i < n; i++) {                               // 1   // n   // n
        waktuKumulatif = waktuKumulatif + daftar[i].waktuLayanan; // n
        totalWaktuSistem = totalWaktuSistem + waktuKumulatif;   // n
        cout << "Pelanggan " << daftar[i].id 
             << " (t = " << daftar[i].waktuLayanan 
             << ") -> Selesai pada t = " << waktuKumulatif << "\n"; // n
    }

    double rataRata = static_cast<double>(totalWaktuSistem) / n; // 1

    cout << "\n--- Hasil Evaluasi Fungsi Obyektif ---\n";        // 1
    cout << "Total Waktu di Dalam Sistem (T) : " << totalWaktuSistem << "\n"; // 1
    cout << fixed << setprecision(2);                           // 1
    cout << "Rata-rata Waktu per Pelanggan   : " << rataRata << "\n"; // 1
}

int main() {
    int pilihan;                                                // deklarasi variabel

    cout << "=== 2. ALGORITMA GREEDY: MINIMISASI WAKTU SISTEM ===\n"; // 1
    cout << "Pilih Mode Pengujian:\n";                          // 1
    cout << "1. Contoh 3 Slide (t1 = 5, t2 = 10, t3 = 3) [Optimal T = 29]\n"; // 1
    cout << "2. Input Manual (Dinamis)\n";                      // 1
    cout << "Masukkan pilihan (1-2): ";                         // 1
    cin >> pilihan;                                             // 1

    if (pilihan == 1) {
        vector<Pelanggan> contoh3 = {
            {1, 5},
            {2, 10},
            {3, 3}
        };
        jalankanPenjadwalanGreedy(contoh3);
    } else if (pilihan == 2) {
        int n;
        cout << "Masukkan jumlah pelanggan (n): ";
        cin >> n;
        vector<Pelanggan> daftar(n);
        for (int i = 0; i < n; i++) {
            daftar[i].id = i + 1;
            cout << "Waktu pelayanan pelanggan ke-" << (i + 1) << " (t" << (i + 1) << "): ";
            cin >> daftar[i].waktuLayanan;
        }
        jalankanPenjadwalanGreedy(daftar);
    } else {
        cout << "Pilihan tidak valid!\n";
    }

    return 0;                                                   // 1
}

/*
====================================================================
ANALISIS 5 ELEMEN & KOMPLEKSITAS (SLIDE 16-22 PAA_greedy1)
====================================================================
1. 5 Elemen Greedy:
   - Himpunan Kandidat (C) : Seluruh n pelanggan yang menunggu dilayani
   - Himpunan Solusi (S)   : Permutasi urutan pelayanan seluruh pelanggan
   - Fungsi Seleksi        : Pilih pelanggan dengan waktu layanan ti terkecil
   - Fungsi Kelayakan      : Semua pelanggan harus terlayani tepat satu kali
   - Fungsi Obyektif       : Meminimumkan total waktu T = sum(waktu selesai)
2. Keoptimalan:
   - Terbukti secara matematis SELALU menghasilkan solusi optimum global
     jika diurutkan menaik (t1 <= t2 <= ... <= tn).
3. Kompleksitas Waktu & Ruang:
   - T(n) = O(n log n) dengan sorting, atau O(n) jika data sudah terurut
   - S(n) = O(n)
====================================================================
*/
