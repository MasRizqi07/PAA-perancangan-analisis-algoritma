#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void jalankanGreedyCoinChange(int targetUang, vector<int> koin)
{
    // Urutkan koin secara menurun (non-increasing order) -> O(n log n)
    sort(koin.begin(), koin.end(), greater<int>()); // n log n

    int n = static_cast<int>(koin.size()); // 1
    int sisaUang = targetUang;             // 1
    int totalKoin = 0;                     // 1
    vector<int> himpunanSolusi;            // 1

    cout << "\nKandidat Koin (Terurut Menurun): { "; // 1
    for (int k : koin)
        cout << k << " ";                                 // n
    cout << "}\n";                                        // 1
    cout << "Target Uang (A) = " << targetUang << "\n\n"; // 1

    // Proses Inti Greedy (Asumsi koin sudah terurut -> O(n))
    for (int i = 0; i < n; i++)
    {                                         // 1   // n   // n
        int jumlahAmbil = sisaUang / koin[i]; // n (fungsi seleksi & kelayakan)
        if (jumlahAmbil > 0)
        { // n
            for (int j = 0; j < jumlahAmbil; j++)
            {                                      // k (k = jumlah koin terpilih)
                himpunanSolusi.push_back(koin[i]); // k
            }
            cout << "Langkah -> Ambil " << jumlahAmbil
                 << " koin bernilai " << koin[i]
                 << " (Subtotal = " << (jumlahAmbil * koin[i]) << ")\n"; // n
            totalKoin += jumlahAmbil;                                    // n
            sisaUang %= koin[i];                                         // n
        }
    }

    cout << "\n--- Hasil Evaluasi Fungsi Obyektif ---\n"; // 1
    if (sisaUang == 0)
    {                                       // 1
        cout << "Himpunan Solusi (S) : { "; // 1
        for (size_t i = 0; i < himpunanSolusi.size(); i++)
        { // k
            cout << himpunanSolusi[i] << (i + 1 < himpunanSolusi.size() ? " + " : "");
        }
        cout << " } = " << targetUang << "\n";                      // 1
        cout << "Total Koin Minimum  : " << totalKoin << " koin\n"; // 1
    }
    else
    {
        cout << "Solusi tidak lengkap! Sisa uang tak tertukar: " << sisaUang << "\n"; // 1
    }
}

int main()
{
    int pilihan; // deklarasi variabel

    cout << "=== 1. ALGORITMA GREEDY: PENUKARAN UANG (COIN CHANGE) ===\n";                  // 1
    cout << "Pilih Mode Pengujian:\n";                                                      // 1
    cout << "1. Contoh 1 Slide (A = 32, Koin = {1, 5, 10, 25}) [Optimal]\n";                // 1
    cout << "2. Contoh 2a Slide (A = 7, Koin = {5, 4, 3, 1}) [Sub-Optimal: 3 vs 2 koin]\n"; // 1
    cout << "3. Contoh 2b Slide (A = 15, Koin = {10, 7, 1}) [Sub-Optimal: 6 vs 3 koin]\n";  // 1
    cout << "4. Contoh 2c Slide (A = 20, Koin = {15, 10, 1}) [Sub-Optimal: 6 vs 2 koin]\n"; // 1
    cout << "5. Input Manual (Dinamis)\n";                                                  // 1
    cout << "Masukkan pilihan (1-5): ";                                                     // 1
    cin >> pilihan;                                                                         // 1

    if (pilihan == 1)
    {
        jalankanGreedyCoinChange(32, {1, 5, 10, 25});
    }
    else if (pilihan == 2)
    {
        jalankanGreedyCoinChange(7, {5, 4, 3, 1});
        cout << "[Catatan Slide]: Solusi optimal sebenarnya adalah 4 + 3 (2 koin).\n";
    }
    else if (pilihan == 3)
    {
        jalankanGreedyCoinChange(15, {10, 7, 1});
        cout << "[Catatan Slide]: Solusi optimal sebenarnya adalah 7 + 7 + 1 (3 koin).\n";
    }
    else if (pilihan == 4)
    {
        jalankanGreedyCoinChange(20, {15, 10, 1});
        cout << "[Catatan Slide]: Solusi optimal sebenarnya adalah 10 + 10 (2 koin).\n";
    }
    else if (pilihan == 5)
    {
        int n, target;
        cout << "Masukkan jumlah jenis koin (n): ";
        cin >> n;
        vector<int> koin(n);
        for (int i = 0; i < n; i++)
        {
            cout << "Nilai koin ke-" << (i + 1) << ": ";
            cin >> koin[i];
        }
        cout << "Masukkan nilai uang yang ditukar (A): ";
        cin >> target;
        jalankanGreedyCoinChange(target, koin);
    }
    else
    {
        cout << "Pilihan tidak valid!\n";
    }

    return 0; // 1
}

/*
====================================================================
ANALISIS 5 ELEMEN & KOMPLEKSITAS (SLIDE 4-15 PAA_greedy1)
====================================================================
1. 5 Elemen Greedy:
   - Himpunan Kandidat (C) : Jenis koin yang tersedia {d1, d2, ..., dn}
   - Himpunan Solusi (S)   : Koin-koin terpilih yang totalnya = A
   - Fungsi Seleksi        : Pilih koin dengan nilai nominal terbesar
   - Fungsi Kelayakan      : Total nilai koin terpilih tidak melebihi A
   - Fungsi Obyektif       : Meminimumkan jumlah koin yang digunakan
2. Kompleksitas Waktu T(n):
   - Jika koin belum terurut : O(n log n) [karena proses sorting]
   - Jika koin sudah terurut : T(n) = O(n) [Sesuai Slide 15]
   - Bandingkan dengan Exhaustive Search: O(n * 2^n)
3. Kompleksitas Ruang S(n):
   - Menyimpan n jenis koin & solusi -> S(n) = O(n)
====================================================================
*/
