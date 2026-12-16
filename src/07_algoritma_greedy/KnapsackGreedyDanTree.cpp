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

struct HasilGreedy {
    string strategi;
    vector<int> vektorX;
    int totalBerat;
    int totalProfit;
};

// Variabel global untuk melacak solusi optimal pada State-Space Tree
int kapasitasMax = 100;                                         // 1
int profitOptimalTree = 0;                                      // 1
int beratOptimalTree = 0;                                       // 1
long long totalNodeTree = 0;                                    // 1
vector<int> vektorOptimalTree;                                  // deklarasi vektor

// 1. FUNGSI ALGORITMA GREEDY (By Profit, By Weight, By Density)
HasilGreedy jalankanGreedy(vector<Objek> daftar, int K, int mode) {
    int n = static_cast<int>(daftar.size());                    // 1
    HasilGreedy res;                                            // 1
    res.vektorX.assign(n, 0);                                   // n
    res.totalBerat = 0;                                         // 1
    res.totalProfit = 0;                                        // 1

    // Tahap Pengurutan Kandidat -> O(n log n)
    if (mode == 1) {
        res.strategi = "Greedy by Profit";                      // 1
        sort(daftar.begin(), daftar.end(), [](const Objek &a, const Objek &b) {
            return a.profit > b.profit;                         // urutkan profit terbesar
        });
    } else if (mode == 2) {
        res.strategi = "Greedy by Weight";                      // 1
        sort(daftar.begin(), daftar.end(), [](const Objek &a, const Objek &b) {
            return a.weight < b.weight;                         // urutkan berat terkecil
        });
    } else {
        res.strategi = "Greedy by Density";                     // 1
        sort(daftar.begin(), daftar.end(), [](const Objek &a, const Objek &b) {
            return a.density > b.density;                       // urutkan rasio pi/wi terbesar
        });
    }

    int sisaK = K;                                              // 1

    // Tahap Seleksi & Uji Kelayakan -> O(n)
    for (int i = 0; i < n; i++) {                               // 1   // n   // n
        if (daftar[i].weight <= sisaK) {                        // n (fungsi kelayakan)
            res.vektorX[daftar[i].id - 1] = 1;                  // BC: 0 | WC: n
            res.totalBerat += daftar[i].weight;                 // BC: 0 | WC: n
            res.totalProfit += daftar[i].profit;                // BC: 0 | WC: n
            sisaK -= daftar[i].weight;                          // BC: 0 | WC: n
        }
    }

    return res;                                                 // 1
}

// 2. FUNGSI SOLUSI OPTIMAL BENTUK STATE-SPACE TREE (POHON RUANG STATUS)
void telusuriTree(int indeks, int beratSaatIni, int profitSaatIni,
                  const vector<Objek> &daftar, vector<int> &jalurX, string indentasi) {
    totalNodeTree++;                                            // 2^n (menghitung simpul tree)
    int n = static_cast<int>(daftar.size());                    // 2^n

    // Basis Rekursi: semua n objek telah diputuskan (daun / leaf node)
    if (indeks == n) {                                          // 2^n
        cout << indentasi << "-> [Daun] X=(";
        for (int i = 0; i < n; i++) {
            cout << jalurX[i] << (i + 1 < n ? "," : "");
        }
        cout << ") | W=" << beratSaatIni << ", P=" << profitSaatIni;

        if (profitSaatIni > profitOptimalTree) {
            profitOptimalTree = profitSaatIni;
            beratOptimalTree = beratSaatIni;
            vektorOptimalTree = jalurX;
            cout << "  <-- [KANDIDAT OPTIMAL BARU]";
        }
        cout << "\n";
        return;
    }

    // CABANG KIRI (x_i = 1): Ambil Objek ke-(indeks + 1)
    if (beratSaatIni + daftar[indeks].weight <= kapasitasMax) { // uji kelayakan kapasitas
        jalurX[indeks] = 1;
        cout << indentasi << "|-- [Ambil Obj " << daftar[indeks].id << " | x" << daftar[indeks].id
             << "=1] -> W=" << (beratSaatIni + daftar[indeks].weight)
             << ", P=" << (profitSaatIni + daftar[indeks].profit) << "\n";

        telusuriTree(indeks + 1,
                     beratSaatIni + daftar[indeks].weight,
                     profitSaatIni + daftar[indeks].profit,
                     daftar, jalurX, indentasi + "|   ");
    } else {
        // Pemangkasan (Pruning) jika berat melebihi kapasitas K
        cout << indentasi << "|-- [Ambil Obj " << daftar[indeks].id << " | x" << daftar[indeks].id
             << "=1] -> W=" << (beratSaatIni + daftar[indeks].weight)
             << " > " << kapasitasMax << " [PRUNED / MELEBIHI KAPASITAS]\n";
    }

    // CABANG KANAN (x_i = 0): Tidak Mengambil Objek ke-(indeks + 1)
    jalurX[indeks] = 0;
    cout << indentasi << "`-- [Lewati Obj " << daftar[indeks].id << " | x" << daftar[indeks].id
         << "=0] -> W=" << beratSaatIni << ", P=" << profitSaatIni << "\n";

    telusuriTree(indeks + 1, beratSaatIni, profitSaatIni,
                 daftar, jalurX, indentasi + "    ");
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    // Data sesuai soal tugas kelas (K = 100, 5 Objek)
    kapasitasMax = 100;                                         // 1
    vector<Objek> daftar = {
        {1, 60, 40, 40.0 / 60.0},
        {2, 40, 35, 35.0 / 40.0},
        {3, 20, 25, 25.0 / 20.0},
        {4, 15, 14, 14.0 / 15.0},
        {5, 10, 20, 20.0 / 10.0}
    };                                                          // n

    int n = static_cast<int>(daftar.size());                    // 1

    cout << "====================================================================\n";
    cout << "   PROGRAM PAA: 0/1 KNAPSACK (GREEDY VS STATE-SPACE TREE)           \n";
    cout << "====================================================================\n";
    cout << "Kapasitas Maksimal Knapsack (K) = " << kapasitasMax << "\n\n";

    // Tampilkan tabel data awal & Density
    cout << left << setw(10) << "Objek"
         << setw(14) << "Weight (wi)"
         << setw(14) << "Profit (pi)"
         << setw(16) << "Density (pi/wi)" << "\n";
    cout << string(54, '-') << "\n";
    for (const auto &obj : daftar) {                            // n
        cout << left << setw(10) << ("Objek " + to_string(obj.id))
             << setw(14) << obj.weight
             << setw(14) << obj.profit
             << fixed << setprecision(4) << setw(16) << obj.density << "\n";
    }

    // Jalankan 3 Strategi Greedy
    HasilGreedy gProfit  = jalankanGreedy(daftar, kapasitasMax, 1);
    HasilGreedy gWeight  = jalankanGreedy(daftar, kapasitasMax, 2);
    HasilGreedy gDensity = jalankanGreedy(daftar, kapasitasMax, 3);
    vector<HasilGreedy> listGreedy = {gProfit, gWeight, gDensity};

    // Jalankan Pencarian Solusi Optimal via State-Space Tree
    cout << "\n====================================================================\n";
    cout << "   PENELUSURAN POHON RUANG STATUS (STATE-SPACE TREE)                \n";
    cout << "====================================================================\n";
    cout << "[Root] W=0, P=0\n";
    vector<int> jalurAwal(n, 0);                                // n
    vektorOptimalTree.assign(n, 0);                             // n
    telusuriTree(0, 0, 0, daftar, jalurAwal, "");               // 2^n

    // Tabel Rekapitulasi Perbandingan Akhir
    cout << "\n====================================================================\n";
    cout << "   REKAPITULASI PERBANDINGAN SOLUSI KNAPSACK (K = 100)              \n";
    cout << "====================================================================\n";
    cout << left << setw(24) << "Metode / Strategi"
         << setw(22) << "Vektor Solusi (X)"
         << setw(11) << "Berat (W)"
         << setw(11) << "Profit (P)" << "\n";
    cout << string(68, '-') << "\n";

    for (const auto &h : listGreedy) {                          // 3
        string strX = "(";
        for (int i = 0; i < n; i++) {
            strX += to_string(h.vektorX[i]) + (i + 1 < n ? ", " : ")");
        }
        cout << left << setw(24) << h.strategi
             << setw(22) << strX
             << setw(11) << h.totalBerat
             << setw(11) << h.totalProfit << "\n";
    }

    string strOpt = "(";
    for (int i = 0; i < n; i++) {
        strOpt += to_string(vektorOptimalTree[i]) + (i + 1 < n ? ", " : ")");
    }
    cout << string(68, '-') << "\n";
    cout << left << setw(24) << "Optimal (Tree Search)"
         << setw(22) << strOpt
         << setw(11) << beratOptimalTree
         << setw(11) << profitOptimalTree << "\n";
    cout << "====================================================================\n";
    cout << "Total simpul (node) tree yang dievaluasi: " << totalNodeTree << " simpul\n";

    return 0;                                                   // 1
}

/*
====================================================================
ANALISIS KOMPLEKSITAS ALGORITMA (PAA)
====================================================================
1. Pendekatan Greedy (By Profit, By Weight, By Density):
   - Pengurutan kandidat (std::sort) : O(n log n)
   - Seleksi masuk knapsack (loop)   : O(n)
   - Kompleksitas Waktu T(n)         = O(n log n)
   - Kompleksitas Ruang S(n)         = O(n)

2. Pendekatan Solusi Optimal (State-Space Tree / Backtracking):
   - Membentuk pohon biner kedalaman n (setiap objek punya 2 pilihan: 1 atau 0)
   - Jumlah maksimal daun = 2^n = 2^5 = 32 kombinasi (dipangkas saat W > 100)
   - Kompleksitas Waktu T(n)         = O(2^n) [Eksponensial]
   - Kompleksitas Ruang S(n)         = O(n) [Kedalaman call stack rekursi]
====================================================================
*/
