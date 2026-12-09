#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <string>
using namespace std;

struct Objek {
    int id;
    int weight;
    int profit;
    double density;
};

struct HasilKnapsack {
    string namaStrategi;
    vector<int> vektorX;
    int totalBerat;
    int totalProfit;
};

HasilKnapsack selesaikanKnapsack(vector<Objek> daftar, int kapasitasK, int modeStrategi) {
    int n = static_cast<int>(daftar.size());                    // 1
    HasilKnapsack hasil;                                        // 1
    hasil.vektorX.assign(n, 0);                                 // n
    hasil.totalBerat = 0;                                       // 1
    hasil.totalProfit = 0;                                      // 1

    // Urutkan kandidat sesuai strategi heuristik Greedy -> O(n log n)
    if (modeStrategi == 1) {
        hasil.namaStrategi = "1. Greedy by Profit";
        sort(daftar.begin(), daftar.end(), [](const Objek &a, const Objek &b) {
            return a.profit > b.profit;                         // profit terbesar lebih dulu
        });
    } else if (modeStrategi == 2) {
        hasil.namaStrategi = "2. Greedy by Weight";
        sort(daftar.begin(), daftar.end(), [](const Objek &a, const Objek &b) {
            return a.weight < b.weight;                         // berat teringan lebih dulu
        });
    } else {
        hasil.namaStrategi = "3. Greedy by Density";
        sort(daftar.begin(), daftar.end(), [](const Objek &a, const Objek &b) {
            return a.density > b.density;                       // rasio pi/wi terbesar lebih dulu
        });
    }

    int sisaKapasitas = kapasitasK;                             // 1

    // Proses Inti Greedy O(n): masukkan objek jika muat (0/1 Knapsack)
    for (int i = 0; i < n; i++) {                               // 1   // n   // n
        // Fungsi Kelayakan: cek apakah berat objek <= sisa kapasitas
        if (daftar[i].weight <= sisaKapasitas) {                // n
            hasil.vektorX[daftar[i].id - 1] = 1;                // BC: 0 | WC: n
            hasil.totalBerat += daftar[i].weight;               // BC: 0 | WC: n
            hasil.totalProfit += daftar[i].profit;              // BC: 0 | WC: n
            sisaKapasitas -= daftar[i].weight;                  // BC: 0 | WC: n
        }
    }

    return hasil;                                               // 1
}

void tampilkanPerbandingan(const vector<Objek> &daftar, int kapasitasK) {
    int n = static_cast<int>(daftar.size());                    // 1

    cout << "\nKapasitas Knapsack (K) = " << kapasitasK << "\n"; // 1
    cout << "Daftar Kandidat Objek:\n";                         // 1
    cout << left << setw(10) << "Objek" 
         << setw(12) << "Weight (w)" 
         << setw(12) << "Profit (p)" 
         << setw(15) << "Density (p/w)" << "\n";               // 1
    cout << string(49, '-') << "\n";                            // 1

    for (const auto &obj : daftar) {                            // n
        cout << left << setw(10) << ("Objek " + to_string(obj.id))
             << setw(12) << obj.weight
             << setw(12) << obj.profit
             << fixed << setprecision(2) << setw(15) << obj.density << "\n";
    }

    // Jalankan ketiga strategi Greedy
    HasilKnapsack hProfit = selesaikanKnapsack(daftar, kapasitasK, 1);
    HasilKnapsack hWeight = selesaikanKnapsack(daftar, kapasitasK, 2);
    HasilKnapsack hDensity = selesaikanKnapsack(daftar, kapasitasK, 3);
    vector<HasilKnapsack> semuaHasil = {hProfit, hWeight, hDensity};

    cout << "\n" << string(72, '=') << "\n";                    // 1
    cout << left << setw(24) << "Strategi Greedy"
         << setw(22) << "Solusi X = (x1..xn)"
         << setw(13) << "Total Berat"
         << setw(13) << "Total Profit" << "\n";                 // 1
    cout << string(72, '-') << "\n";                            // 1

    for (const auto &h : semuaHasil) {                          // 3
        string strX = "(";
        for (int i = 0; i < n; i++) {
            strX += to_string(h.vektorX[i]) + (i + 1 < n ? ", " : ")");
        }
        cout << left << setw(24) << h.namaStrategi
             << setw(22) << strX
             << setw(13) << h.totalBerat
             << setw(13) << h.totalProfit << "\n";
    }
    cout << string(72, '=') << "\n";                            // 1
}

int main() {
    int pilihan;                                                // deklarasi variabel

    cout << "=== 3. ALGORITMA GREEDY: INTEGER KNAPSACK (0/1) ===\n"; // 1
    cout << "Pilih Mode Pengujian:\n";                          // 1
    cout << "1. Contoh 4a Slide (4 Objek, Kapasitas K = 16)\n"; // 1
    cout << "2. Contoh 4b Slide (6 Objek, Kapasitas K = 100)\n"; // 1
    cout << "3. Input Manual (Dinamis)\n";                      // 1
    cout << "Masukkan pilihan (1-3): ";                         // 1
    cin >> pilihan;                                             // 1

    if (pilihan == 1) {
        vector<Objek> contoh4a = {
            {1, 2, 12, 12.0 / 2.0},
            {2, 5, 15, 15.0 / 5.0},
            {3, 10, 50, 50.0 / 10.0},
            {4, 5, 10, 10.0 / 5.0}
        };
        tampilkanPerbandingan(contoh4a, 16);
    } else if (pilihan == 2) {
        vector<Objek> contoh4b = {
            {1, 100, 40, 40.0 / 100.0},
            {2, 50, 35, 35.0 / 50.0},
            {3, 45, 18, 18.0 / 45.0},
            {4, 20, 4, 4.0 / 20.0},
            {5, 10, 10, 10.0 / 10.0},
            {6, 5, 2, 2.0 / 5.0}
        };
        tampilkanPerbandingan(contoh4b, 100);
        cout << "[Catatan Slide]: Pada 0/1 Knapsack, Greedy bersifat heuristik\n"
             << "(Solusi optimal eksak adalah X = (0, 1, 1, 0, 0, 1) dengan Profit = 55).\n";
    } else if (pilihan == 3) {
        int n, k;
        cout << "Masukkan jumlah objek (n): ";
        cin >> n;
        cout << "Masukkan kapasitas maksimal knapsack (K): ";
        cin >> k;

        vector<Objek> daftar(n);
        for (int i = 0; i < n; i++) {
            daftar[i].id = i + 1;
            cout << "Objek ke-" << (i + 1) << " - Masukkan Weight (w) dan Profit (p): ";
            cin >> daftar[i].weight >> daftar[i].profit;
            daftar[i].density = static_cast<double>(daftar[i].profit) / daftar[i].weight;
        }
        tampilkanPerbandingan(daftar, k);
    } else {
        cout << "Pilihan tidak valid!\n";
    }

    return 0;                                                   // 1
}

/*
====================================================================
ANALISIS 5 ELEMEN & KOMPLEKSITAS (SLIDE 23-30 PAA_greedy1)
====================================================================
1. 5 Elemen Greedy:
   - Himpunan Kandidat (C) : Himpunan n buah objek dengan berat wi dan profit pi
   - Himpunan Solusi (S)   : Vektor biner X = (x1, x2, ..., xn), xi in {0, 1}
   - Fungsi Seleksi        : Profit terbesar / Weight terkecil / Density terbesar
   - Fungsi Kelayakan      : Total berat objek terpilih <= kapasitas K
   - Fungsi Obyektif       : Memaksimumkan total keuntungan sum(pi * xi)
2. Kompleksitas Waktu & Ruang:
   - Pengurutan kandidat   : O(n log n)
   - Seleksi masuk knapsack: O(n)
   - Total Waktu T(n)      = O(n log n) [jauh lebih cepat dari Exhaustive O(2^n)]
   - Kompleksitas Ruang    : S(n) = O(n)
====================================================================
*/
