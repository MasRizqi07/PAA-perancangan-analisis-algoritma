# Pertemuan 10 — Algoritma Greedy

Materi `PAA_greedy1.pptx` membahas pendekatan optimasi **Algoritma Greedy** (*"take what you can get now!"*), yakni strategi pemecahan masalah optimasi dengan memilih **optimum lokal** di setiap langkah untuk mengejar **optimum global** tanpa meninjau ulang keputusan sebelumnya.

---

## 🧩 5 Elemen Pembentuk Algoritma Greedy

1. **Himpunan Kandidat ($C$)**: Sekumpulan elemen yang berpeluang dipilih pada setiap langkah.
2. **Himpunan Solusi ($S$)**: Himpunan bagian dari kandidat yang telah dipilih hingga langkah saat ini.
3. **Fungsi Seleksi**: Memilih kandidat terbaik menurut kriteria lokal pada langkah berjalan.
4. **Fungsi Kelayakan (*Feasible*)**: Memeriksa apakah kandidat terpilih dapat dimasukkan ke dalam $S$ tanpa melanggar batasan masalah.
5. **Fungsi Obyektif**: Mengukur nilai solusi (memaksimumkan atau meminimumkan target permasalahan).

---

## 📊 Ringkasan Perbandingan Studi Kasus

| No | Studi Kasus Algoritma Greedy | Nama File C++ | Strategi Seleksi | Jaminan Optimal? | Kompleksitas Waktu $T(n)$ | Kompleksitas Ruang $S(n)$ |
| :---: | :--- | :--- | :--- | :---: | :---: | :---: |
| 1 | Penukaran Uang (*Coin Change*) | `01_PenukaranUangGreedy.cpp` | Koin nominal terbesar lebih dulu | Tidak selalu | $\mathcal{O}(n \log n)$ / $\mathcal{O}(n)$ | $\mathcal{O}(n)$ |
| 2 | Minimisasi Waktu Sistem (Penjadwalan) | `02_PenjadwalanPelangganGreedy.cpp` | Waktu layanan $t_i$ terkecil lebih dulu | **Selalu Optimal** | $\mathcal{O}(n \log n)$ / $\mathcal{O}(n)$ | $\mathcal{O}(n)$ |
| 3 | Integer Knapsack 0/1 (3 Heuristik) | `03_IntegerKnapsackGreedy.cpp` | Profit max, Weight min, Density ($p_i/w_i$) max | Tidak selalu | $\mathcal{O}(n \log n)$ / $\mathcal{O}(n)$ | $\mathcal{O}(n)$ |
| 4 | 0/1 Knapsack: Greedy vs State-Space Tree | `KnapsackGreedyDanTree.cpp` | Profit, Weight, Density vs Eksak Tree Search | Tree: **Selalu Optimal** | Greedy: $\mathcal{O}(n \log n)$ / Tree: $\mathcal{O}(2^n)$ | $\mathcal{O}(n)$ |
| 5 | Minimum Spanning Tree (Kruskal) | `04_KruskalMSTGreedy.cpp` | Sisi bobot terkecil tanpa siklus (DSU) | **Selalu Optimal** | $\mathcal{O}(E \log E)$ | $\mathcal{O}(V + E)$ |

---

## 🛠️ Perintah Compile & Run (PowerShell)

Pastikan folder tujuan `output/07_algoritma_greedy` sudah tersedia agar folder `src/` tetap bersih dari file `.exe`:

```powershell
New-Item -ItemType Directory -Force -Path "output/07_algoritma_greedy" | Out-Null
```

### Compile Masing-masing File

1. **Penukaran Uang (*Coin Change*)**
   ```powershell
   g++ -std=c++17 -Wall -Wextra src/07_algoritma_greedy/01_PenukaranUangGreedy.cpp -o output/07_algoritma_greedy/01_PenukaranUangGreedy.exe
   .\output\07_algoritma_greedy\01_PenukaranUangGreedy.exe
   ```

2. **Minimisasi Waktu Sistem (Penjadwalan Pelanggan)**
   ```powershell
   g++ -std=c++17 -Wall -Wextra src/07_algoritma_greedy/02_PenjadwalanPelangganGreedy.cpp -o output/07_algoritma_greedy/02_PenjadwalanPelangganGreedy.exe
   .\output\07_algoritma_greedy\02_PenjadwalanPelangganGreedy.exe
   ```

3. **Integer Knapsack 0/1 (Profit, Weight, & Density)**
   ```powershell
   g++ -std=c++17 -Wall -Wextra src/07_algoritma_greedy/03_IntegerKnapsackGreedy.cpp -o output/07_algoritma_greedy/03_IntegerKnapsackGreedy.exe
   .\output\07_algoritma_greedy\03_IntegerKnapsackGreedy.exe
   ```

4. **0/1 Knapsack: Greedy vs State-Space Tree ($K = 100$)**
   ```powershell
   g++ -std=c++17 -Wall -Wextra src/07_algoritma_greedy/KnapsackGreedyDanTree.cpp -o output/07_algoritma_greedy/knapsack.exe
   .\output\07_algoritma_greedy\knapsack.exe
   ```

5. **Minimum Spanning Tree (Kruskal's Algorithm)**
   ```powershell
   g++ -std=c++17 -O2 -Wall -Wextra src/07_algoritma_greedy/04_KruskalMSTGreedy.cpp -o output/07_algoritma_greedy/04_KruskalMSTGreedy.exe
   .\output\07_algoritma_greedy\04_KruskalMSTGreedy.exe
   ```

### Compile Seluruh File Sekaligus

```powershell
New-Item -ItemType Directory -Force -Path "output/07_algoritma_greedy" | Out-Null
Get-ChildItem "src/07_algoritma_greedy/*.cpp" | ForEach-Object {
    g++ -std=c++17 -Wall -Wextra $_.FullName -o "output/07_algoritma_greedy/$($_.BaseName).exe"
}
```
