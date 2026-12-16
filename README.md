<div align="center">

# Perancangan dan Analisis Algoritma (PAA)

**Koleksi Implementasi Algoritma, Analisis Kompleksitas ($T(n)$ & $S(n)$), dan Studi Kasus Perkuliahan — C++17**

[![Language](https://img.shields.io/badge/Language-C%2B%2B17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)](https://en.cppreference.com/w/cpp/17)
[![Compiler](https://img.shields.io/badge/Compiler-GCC%20%2F%20MinGW--w64%20UCRT64-green?style=for-the-badge&logo=gnu&logoColor=white)](https://www.msys2.org/)
[![Modules](https://img.shields.io/badge/Modul-7%20Topik-blueviolet?style=for-the-badge)](#-peta-modul-pembelajaran)
[![Programs](https://img.shields.io/badge/Program-35%20Studi%20Kasus-orange?style=for-the-badge)](#-katalog-lengkap-program)

**Program Studi Teknik Informatika — Institut Teknologi Adhi Tama Surabaya (ITATS)**  
Semester 3 • Dosen Pengampu: **Bu Tutuk**

</div>

---

## 📌 Deskripsi Repositori

Repositori ini merupakan arsip pembelajaran dan praktikum mata kuliah **Perancangan dan Analisis Algoritma (PAA)** yang disusun secara modular berdasarkan urutan materi perkuliahan.

Setiap program ditulis dalam bahasa **C++17** dan dilengkapi:
- **Anotasi *step count*** per baris (`// 1`, `// n`, `// n^2`, `// 2^n`, dsb.) sesuai metode analisis Bu Tutuk.
- **Evaluasi *Best Case*, *Average Case*, dan *Worst Case*** beserta ringkasan kompleksitas waktu $T(n)$ dan kompleksitas ruang $S(n)$.
- **Konfigurasi VS Code siap pakai** (build task, GDB debugger *external console*, dan Code Runner) serta pemisahan bersih antara source code (`src/`) dan file biner (`output/`).

---

## 🗺️ Peta Modul Pembelajaran

| Modul | Topik Materi | Jumlah File | Fokus Konsep & Analisis | Dokumentasi |
| :---: | :--- | :---: | :--- | :---: |
| **01** | [Dasar Logika & Percabangan](src/01_dasar_logika_percabangan) | 6 file | Operasi dasar, seleksi kondisi `if-else`, paritas, dan pemindaian nilai | — |
| **02** | [Rekursif dan Iteratif](src/02_rekursif_dan_iteratif) | 5 file | Perbandingan call stack rekursif vs perulangan iteratif & *benchmark* | — |
| **03** | [Array dan Matriks](src/03_array_dan_matriks) | 2 file | Manipulasi array 1D/2D dan pengurutan elemen linier | — |
| **04** | [Analisis Kompleksitas](src/04_analisis_kompleksitas) | 4 file | Perhitungan *step count*, optimasi rumus, dan kompleksitas ruang $S(n)$ | — |
| **05** | [Evaluasi UTS (Bu Tutuk)](src/05_uts_bu_tutuk) | 3 file | *Nested if-else*, array 3D, dan komparasi deret Fibonacci | — |
| **06** | [Algoritma Brute Force (Pertemuan 9)](src/06_algoritma_brute_force) | 11 file | Pendekatan *straightforward/naive*, Exhaustive Search, hingga Sudoku $9 \times 9$ | [README](src/06_algoritma_brute_force/README.md) |
| **07** | [Algoritma Greedy (Pertemuan 10)](src/07_algoritma_greedy) | 4 file | 5 elemen Greedy, *Coin Change*, *Scheduling*, dan *0/1 Knapsack vs State-Space Tree* | [README](src/07_algoritma_greedy/README.md) |

---

## 📂 Struktur Repositori

```text
PAA-perancangan-analisis-algoritma/
├── .vscode/                                   # Konfigurasi IDE VS Code (MinGW/UCRT64)
│   ├── c_cpp_properties.json                  # IntelliSense & standar C++17
│   ├── launch.json                            # Konfigurasi GDB Debugger (External & Integrated)
│   ├── settings.json                          # Pengaturan compiler & Code Runner
│   └── tasks.json                             # Build & run task otomatis ke folder output/
├── output/                                    # Hasil kompilasi (.exe) [di-ignore Git]
├── src/
│   ├── 01_dasar_logika_percabangan/           # 6 program dasar logika & percabangan
│   ├── 02_rekursif_dan_iteratif/              # 5 program komparasi rekursif vs iteratif
│   ├── 03_array_dan_matriks/                  # 2 program array 1D & matriks 2D
│   ├── 04_analisis_kompleksitas/              # 4 program analisis waktu & ruang
│   ├── 05_uts_bu_tutuk/                       # 3 soal UTS PAA
│   ├── 06_algoritma_brute_force/              # 11 studi kasus Brute Force + README.md
│   └── 07_algoritma_greedy/                   # 4 studi kasus Greedy & State-Space Tree + README.md
├── .gitignore                                 # Mengecualikan output/, *.exe, *.o, log, dll.
└── README.md
```

---

## 📚 Katalog Lengkap Program

<details open>
<summary><strong>06 — Algoritma Brute Force (Pertemuan 9) • 11 Studi Kasus</strong></summary>

> Dokumentasi lengkap & perintah compile tersedia di [src/06_algoritma_brute_force/README.md](src/06_algoritma_brute_force/README.md).

| No | Studi Kasus / Algoritma | Berkas | $T(n)$ | $S(n)$ |
| :---: | :--- | :--- | :---: | :---: |
| 1 | Elemen Terbesar & Terkecil (Max/Min) | [`01_MaxMinBruteForce.cpp`](src/06_algoritma_brute_force/01_MaxMinBruteForce.cpp) | $\mathcal{O}(n)$ | $\mathcal{O}(n)$ |
| 2 | Pencarian Beruntun (*Sequential Search*) | [`02_SequentialSearch.cpp`](src/06_algoritma_brute_force/02_SequentialSearch.cpp) | $\mathcal{O}(n)$ | $\mathcal{O}(n)$ |
| 3 | Menghitung Perpangkatan ($a^n$) | [`03_PerpangkatanBruteForce.cpp`](src/06_algoritma_brute_force/03_PerpangkatanBruteForce.cpp) | $\mathcal{O}(n)$ | $\mathcal{O}(1)$ |
| 4 | Menghitung Faktorial ($n!$) | [`04_FaktorialBruteForce.cpp`](src/06_algoritma_brute_force/04_FaktorialBruteForce.cpp) | $\mathcal{O}(n)$ | $\mathcal{O}(1)$ |
| 5 | Perkalian Dua Matriks ($C = A \times B$) | [`05_PerkalianMatriks.cpp`](src/06_algoritma_brute_force/05_PerkalianMatriks.cpp) | $\mathcal{O}(n^3)$ | $\mathcal{O}(n^2)$ |
| 6 | Uji Bilangan Prima (*Primality Test*) | [`06_TesBilanganPrima.cpp`](src/06_algoritma_brute_force/06_TesBilanganPrima.cpp) | $\mathcal{O}(\sqrt{n})$ | $\mathcal{O}(1)$ |
| 7 | Pengurutan Brute Force (*Exchange Sort*) | [`07_SortingBruteForce.cpp`](src/06_algoritma_brute_force/07_SortingBruteForce.cpp) | $\mathcal{O}(n^2)$ | $\mathcal{O}(n)$ |
| 8 | Evaluasi Polinom $p(x)$ | [`08_EvaluasiPolinom.cpp`](src/06_algoritma_brute_force/08_EvaluasiPolinom.cpp) | $\mathcal{O}(n)$ | $\mathcal{O}(n)$ |
| 9 | Pencocokan String (*String Matching*) | [`09_StringMatching.cpp`](src/06_algoritma_brute_force/09_StringMatching.cpp) | $\mathcal{O}(n \cdot m)$ | $\mathcal{O}(n + m)$ |
| 10 | Pasangan Titik Terdekat (*Closest Pair*) | [`10_ClosestPairPoints.cpp`](src/06_algoritma_brute_force/10_ClosestPairPoints.cpp) | $\mathcal{O}(n^2)$ | $\mathcal{O}(n)$ |
| 11 | Penyelesaian Sudoku $9 \times 9$ (*Backtracking*) | [`11_SudokuSolver.cpp`](src/06_algoritma_brute_force/11_SudokuSolver.cpp) | $\mathcal{O}(9^k)$ | $\mathcal{O}(1)$ |

</details>

<details open>
<summary><strong>07 — Algoritma Greedy & State-Space Tree (Pertemuan 10) • 4 Studi Kasus</strong></summary>

> Dokumentasi 5 elemen Greedy & detail kasus tersedia di [src/07_algoritma_greedy/README.md](src/07_algoritma_greedy/README.md).

| No | Studi Kasus / Algoritma | Berkas | Strategi / Pendekatan | $T(n)$ | $S(n)$ |
| :---: | :--- | :--- | :--- | :---: | :---: |
| 1 | Penukaran Uang (*Coin Change*) | [`01_PenukaranUangGreedy.cpp`](src/07_algoritma_greedy/01_PenukaranUangGreedy.cpp) | Koin nominal terbesar (termasuk *counter-example*) | $\mathcal{O}(n \log n)$ / $\mathcal{O}(n)$ | $\mathcal{O}(n)$ |
| 2 | Minimisasi Waktu Sistem (Penjadwalan) | [`02_PenjadwalanPelangganGreedy.cpp`](src/07_algoritma_greedy/02_PenjadwalanPelangganGreedy.cpp) | Waktu layanan $t_i$ terkecil (*Shortest Job First*) | $\mathcal{O}(n \log n)$ / $\mathcal{O}(n)$ | $\mathcal{O}(n)$ |
| 3 | Integer Knapsack 0/1 (3 Heuristik) | [`03_IntegerKnapsackGreedy.cpp`](src/07_algoritma_greedy/03_IntegerKnapsackGreedy.cpp) | *By Profit*, *By Weight*, dan *By Density* ($p_i/w_i$) | $\mathcal{O}(n \log n)$ | $\mathcal{O}(n)$ |
| 4 | 0/1 Knapsack: Greedy vs *State-Space Tree* | [`KnapsackGreedyDanTree.cpp`](src/07_algoritma_greedy/KnapsackGreedyDanTree.cpp) | Perbandingan 3 heuristik Greedy vs solusi eksak pohon biner ($K = 100$) | Greedy: $\mathcal{O}(n \log n)$ • Tree: $\mathcal{O}(2^n)$ | $\mathcal{O}(n)$ |

</details>

<details>
<summary><strong>05 — Ujian Tengah Semester (UTS PAA) • 3 Soal</strong></summary>

| Berkas | Deskripsi & Konsep |
| :--- | :--- |
| [`Soal1_IfBersarang.cpp`](src/05_uts_bu_tutuk/Soal1_IfBersarang.cpp) | Logika pengkondisian bertingkat (*nested if-else*) untuk evaluasi skenario data dengan validasi input. |
| [`Soal2_Array3D.cpp`](src/05_uts_bu_tutuk/Soal2_Array3D.cpp) | Pengolahan dan penelusuran struktur data Array 3 Dimensi. |
| [`Soal3_Fibonacci.cpp`](src/05_uts_bu_tutuk/Soal3_Fibonacci.cpp) | Analisis komparasi deret Fibonacci pendekatan Rekursif vs Iteratif beserta waktu kalkulasi. |

</details>

<details>
<summary><strong>04 — Analisis Kompleksitas & Optimasi • 4 Program</strong></summary>

| Berkas | Deskripsi & Konsep |
| :--- | :--- |
| [`AlgoritmaKompleks.cpp`](src/04_analisis_kompleksitas/AlgoritmaKompleks.cpp) | Implementasi multi-loop bertingkat dan perhitungan efisiensi waktu komputasi. |
| [`ArsirKodeEfisien.cpp`](src/04_analisis_kompleksitas/ArsirKodeEfisien.cpp) | Optimasi kalkulasi matematika luas daerah arsiran secara efisien tanpa perulangan berlebih. |
| [`LuasDaerahArsir.cpp`](src/04_analisis_kompleksitas/LuasDaerahArsir.cpp) | Perhitungan geometri daerah arsiran bidang. |
| [`ProgramKompleksitasRuang.cpp`](src/04_analisis_kompleksitas/ProgramKompleksitasRuang.cpp) | Analisis kompleksitas memori (*Space Complexity*) serta pengurutan data (*Sorting*). |

</details>

<details>
<summary><strong>03 — Struktur Data Array & Matriks • 2 Program</strong></summary>

| Berkas | Deskripsi & Konsep |
| :--- | :--- |
| [`Array2DPAA.cpp`](src/03_array_dan_matriks/Array2DPAA.cpp) | Manipulasi array 2 dimensi untuk pengolahan matriks data nilai mahasiswa. |
| [`LinearSortingArray1D.cpp`](src/03_array_dan_matriks/LinearSortingArray1D.cpp) | Algoritma pengurutan nilai linier pada array 1 dimensi. |

</details>

<details>
<summary><strong>02 — Rekursif vs Iteratif • 5 Program</strong></summary>

| Berkas | Deskripsi & Konsep |
| :--- | :--- |
| [`FaktorialIteratif.cpp`](src/02_rekursif_dan_iteratif/FaktorialIteratif.cpp) | Perhitungan faktorial pendekatan perulangan linier ($\mathcal{O}(n)$ iteratif). |
| [`FaktorialRekursif.cpp`](src/02_rekursif_dan_iteratif/FaktorialRekursif.cpp) | Perhitungan faktorial pendekatan pemanggilan fungsi rekursif (*call stack*). |
| [`PerpangkatanIteratifRekursif.cpp`](src/02_rekursif_dan_iteratif/PerpangkatanIteratifRekursif.cpp) | Komparasi perhitungan eksponensial ($a^n$) antara perulangan dan rekursi. |
| [`RekursifIteratifOne.cpp`](src/02_rekursif_dan_iteratif/RekursifIteratifOne.cpp) | Evaluasi terintegrasi perbandingan fungsi rekursif dan iteratif dalam satu berkas. |
| [`UjiKomparasi.cpp`](src/02_rekursif_dan_iteratif/UjiKomparasi.cpp) | Program *benchmarking* waktu eksekusi faktorial rekursif vs iteratif. |

</details>

<details>
<summary><strong>01 — Dasar Logika & Percabangan • 6 Program</strong></summary>

| Berkas | Deskripsi & Konsep |
| :--- | :--- |
| [`PencariNilaiTerbesar.cpp`](src/01_dasar_logika_percabangan/PencariNilaiTerbesar.cpp) | Pemindaian linier (*linear scan*) untuk menemukan elemen maksimum. |
| [`PenentuGanjilGenap.cpp`](src/01_dasar_logika_percabangan/PenentuGanjilGenap.cpp) | Penentuan paritas bilangan ganjil atau genap. |
| [`Pertemuan_2_PAA.cpp`](src/01_dasar_logika_percabangan/Pertemuan_2_PAA.cpp) | Praktikum pertemuan ke-2 analisis struktur dasar dan operasi logika algoritma. |
| [`ProgramGanjilGenap.cpp`](src/01_dasar_logika_percabangan/ProgramGanjilGenap.cpp) | Deteksi paritas bilangan ganjil/genap berbasis percabangan. |
| [`ProgramKakeanIfElse.cpp`](src/01_dasar_logika_percabangan/ProgramKakeanIfElse.cpp) | Analisis percabangan majemuk dan *decision tree* dengan banyak kondisi. |
| [`ProgramPercabanganPAA.cpp`](src/01_dasar_logika_percabangan/ProgramPercabanganPAA.cpp) | Implementasi logika seleksi kondisi terstruktur. |

</details>

---

## 🛠️ Panduan Menjalankan Program

### Prasyarat
- **Kompiler C++:** GCC/G++ (direkomendasikan MinGW-w64 / MSYS2 UCRT64 di `C:/msys64/ucrt64/bin/g++.exe`).
- **Standar Bahasa:** C++17 (`-std=c++17`).

### 1. Menggunakan VS Code (Direkomendasikan)
1. Buka folder repositori di VS Code:
   ```powershell
   code "D:\MY CODE\VS CODE\PAA-perancangan-analisis-algoritma"
   ```
2. Buka salah satu berkas `.cpp` di dalam folder `src/`.
3. Tekan **`Ctrl + Shift + B`** untuk melakukan kompilasi otomatis ke folder `output/`.
4. Untuk menjalankan atau melakukan debugging dengan GDB:
   - Jalankan task **`C/C++: g++ build and run active file`** melalui *Terminal -> Run Test Task*.
   - Atau tekan **`F5`** untuk debug menggunakan *External Console* (agar input `cin` berjalan normal) maupun *Integrated Terminal*.

### 2. Menggunakan Terminal / PowerShell
Compile satu berkas langsung ke folder `output/` agar folder `src/` tetap bersih dari file biner `.exe`:

```powershell
# Contoh: menjalankan 0/1 Knapsack Greedy vs State-Space Tree
New-Item -ItemType Directory -Force -Path "output/07_algoritma_greedy" | Out-Null
g++ -std=c++17 -Wall -Wextra src/07_algoritma_greedy/KnapsackGreedyDanTree.cpp -o output/07_algoritma_greedy/knapsack.exe
.\output\07_algoritma_greedy\knapsack.exe
```

Atau compile seluruh file `.cpp` pada satu modul sekaligus (misalnya modul `06_algoritma_brute_force`):

```powershell
New-Item -ItemType Directory -Force -Path "output/06_algoritma_brute_force" | Out-Null
Get-ChildItem "src/06_algoritma_brute_force/*.cpp" | ForEach-Object {
    g++ -std=c++17 -Wall -Wextra $_.FullName -o "output/06_algoritma_brute_force/$($_.BaseName).exe"
}
```

---

## 👤 Kontributor

- **Achmad Rizqi Mubarok** — [@MasRizqi07](https://github.com/MasRizqi07)
- **Mata Kuliah:** Perancangan dan Analisis Algoritma (PAA) — Teknik Informatika, ITATS
