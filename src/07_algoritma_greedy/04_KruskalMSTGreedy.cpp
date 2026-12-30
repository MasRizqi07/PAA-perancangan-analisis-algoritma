/*
 * Nama File   : 04_KruskalMSTGreedy.cpp
 * Mahasiswa   : Achmad Rizqi Mubarok
 * Mata Kuliah : Perancangan dan Analisa Algoritma (PAA) - ITATS
 * Dosen       : Dr. Tutuk Indriyani, S.T., M.Kom.
 * Materi      : Algoritma Greedy - Minimum Spanning Tree (Kruskal's Algorithm)
 * Standar     : C++17 modern (tanpa <conio.h>), aman anti-overflow (long long)
 */

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Struktur data sisi (edge) graf tak berarah berbobot
struct Edge {
    int u;                                              // 1 (indeks simpul asal)
    int v;                                              // 1 (indeks simpul tujuan)
    long long weight;                                   // 1 (bobot, anti-overflow)
};

// Comparator pengurutan sisi menaik (tie-breaker deterministik)
bool compareEdge(const Edge& a, const Edge& b) {
    if (a.weight != b.weight) {                         // 1
        return a.weight < b.weight;                     // 1
    }
    if (a.u != b.u) {                                   // 1
        return a.u < b.u;                               // 1
    }
    return a.v < b.v;                                   // 1
}

// Disjoint Set Union (Union-Find) dengan Path Compression + Union by Rank
struct DSU {
    vector<int> parent;                                 // V (ruang)
    vector<int> rnk;                                    // V (ruang)

    explicit DSU(int n) {
        parent.resize(n);                               // V
        rnk.assign(n, 0);                               // V
        for (int i = 0; i < n; ++i) {                   // 1   // V   // V
            parent[i] = i;                              // V
        }
    }

    // Mencari akar komponen + meratakan pohon (Path Compression)
    int findSet(int x) {
        if (parent[x] != x) {                           // 1 (per level rekursi)
            parent[x] = findSet(parent[x]);             // alpha(V) amortized
        }
        return parent[x];                               // 1
    }

    // Menggabungkan dua root komponen yang berbeda (Union by Rank)
    void unionByRoot(int rootU, int rootV) {
        if (rnk[rootU] < rnk[rootV]) {                  // 1
            parent[rootU] = rootV;                      // 1
        } else if (rnk[rootU] > rnk[rootV]) {           // 1
            parent[rootV] = rootU;                      // 1
        } else {
            parent[rootV] = rootU;                      // 1
            ++rnk[rootU];                               // 1
        }
    }
};

// Inti Algoritma Greedy Kruskal untuk membangun MST
void runKruskal(const string& title,
                int V,
                const vector<string>& names,
                vector<Edge> edges) {
    cout << "\n=== " << title << " ===\n";             // 1
    cout << "Jumlah Simpul (V) : " << V << "\n";        // 1
    cout << "Jumlah Sisi   (E) : " << edges.size() << "\n\n"; // 1

    if (V <= 0) {                                       // 1
        cout << "Graf kosong.\n";                       // 1
        return;                                         // 1
    }

    int targetEdges = V - 1;                            // 2 (kurang + assign)
    int edgeCount = static_cast<int>(edges.size());     // 1
    long long totalWeight = 0;                          // 1
    int edgeChecked = 0;                                // 1
    int acceptedCount = 0;                              // 1
    int rejectedCount = 0;                              // 1

    vector<Edge> mst;                                   // 1
    mst.reserve(targetEdges);                           // 1

    // Langkah 1 (Fungsi Seleksi): urutkan semua sisi dari bobot terkecil
    sort(edges.begin(), edges.end(), compareEdge);      // E log E

    // Langkah 2: inisialisasi setiap simpul sebagai komponen terpisah
    DSU dsu(V);                                         // 5V + 1

    cout << left
         << setw(4)  << "No"
         << setw(12) << "Sisi"
         << setw(8)  << "Bobot"
         << setw(10) << "Status"
         << "Keterangan\n";                             // 1
    cout << string(64, '-') << "\n";                    // 1

    // Langkah 3 (Fungsi Kelayakan): evaluasi sisi satu per satu tanpa siklus
    for (int i = 0; i < edgeCount; ++i) {               // 1   // E (WC) / V-1 (BC)   // E (WC) / V-1 (BC)
        if (acceptedCount == targetEdges) {             // 1
            break;                                      // 1 (early stop saat MST lengkap)
        }

        ++edgeChecked;                                  // 1
        string edgeLabel = names[edges[i].u] + " - " + names[edges[i].v]; // 2
        int rootU = dsu.findSet(edges[i].u);            // alpha(V) amortized
        int rootV = dsu.findSet(edges[i].v);            // alpha(V) amortized

        if (rootU != rootV) {                           // 1 (bebas siklus -> feasible)
            dsu.unionByRoot(rootU, rootV);              // 1..3 (konstan)
            mst.push_back(edges[i]);                    // 1 (amortized)
            totalWeight += edges[i].weight;             // 2 (tambah + assign)
            ++acceptedCount;                            // 1

            cout << left
                 << setw(4)  << edgeChecked
                 << setw(12) << edgeLabel
                 << setw(8)  << edges[i].weight
                 << setw(10) << "DITERIMA"
                 << "Bebas siklus (MST: " << acceptedCount << "/" << targetEdges << ")\n"; // 1
        } else {                                        // (membentuk siklus -> ditolak)
            ++rejectedCount;                            // 1

            cout << left
                 << setw(4)  << edgeChecked
                 << setw(12) << edgeLabel
                 << setw(8)  << edges[i].weight
                 << setw(10) << "DITOLAK"
                 << "Membentuk siklus\n";               // 1
        }
    }

    cout << "\n--- Hasil Akhir MST ---\n";              // 1
    if (acceptedCount != targetEdges) {                 // 1
        cout << "Peringatan: Graf tidak terhubung (hasil berupa Spanning Forest).\n"; // 1
    }

    for (int i = 0; i < acceptedCount; ++i) {           // 1   // V-1   // V-1
        cout << (i + 1) << ". "
             << names[mst[i].u] << " - " << names[mst[i].v]
             << " (bobot: " << mst[i].weight << ")\n";  // 1
    }

    cout << "\nTotal Bobot MST     : " << totalWeight << "\n";    // 1
    cout << "Sisi Diterima       : " << acceptedCount << "\n";    // 1
    cout << "Sisi Ditolak Siklus : " << rejectedCount << "\n";    // 1
    cout << "Sisi Dievaluasi     : " << edgeChecked << " dari " << edgeCount << "\n"; // 1
}

// Preset Gambar 1: Slide "Contoh Kruskal's Algorithm" (8 simpul N1-N8, 13 sisi)
void runPresetSlide1() {
    vector<string> names = {"N1", "N2", "N3", "N4", "N5", "N6", "N7", "N8"}; // 1
    vector<Edge> edges = {                              // 1
        {0, 1, 1}, // N1 - N2
        {0, 5, 3}, // N1 - N6
        {1, 2, 2}, // N2 - N3
        {1, 5, 4}, // N2 - N6
        {1, 6, 5}, // N2 - N7
        {2, 3, 4}, // N3 - N4
        {2, 6, 6}, // N3 - N7
        {3, 4, 7}, // N4 - N5
        {3, 6, 7}, // N4 - N7
        {3, 7, 6}, // N4 - N8
        {4, 7, 8}, // N5 - N8 (cek layar asli jika ternyata 6)
        {5, 6, 8}, // N6 - N7 (cek layar asli jika ternyata 6)
        {6, 7, 1}  // N7 - N8
    };
    runKruskal("Slide 1: Contoh Kruskal's Algorithm (N1 - N8)", 8, names, edges); // 1
}

// Preset Gambar 2: Graf MST 6 simpul (a - f, 9 sisi)
void runPresetSlide2() {
    vector<string> names = {"a", "b", "c", "d", "e", "f"}; // 1
    vector<Edge> edges = {                              // 1
        {0, 1, 10}, // a - b
        {1, 2, 20}, // b - c
        {0, 3, 15}, // a - d
        {1, 4, 13}, // b - e
        {2, 4, 5},  // c - e
        {2, 5, 12}, // c - f
        {3, 4, 11}, // d - e
        {4, 5, 21}, // e - f
        {3, 5, 16}  // d - f
    };
    runKruskal("Slide 2: Graf MST 6 Simpul (a - f)", 6, names, edges); // 1
}

// Input graf manual untuk demo interaktif
void runManualInput() {
    int V = 0;                                          // 1
    int E = 0;                                          // 1
    cout << "\nMasukkan jumlah simpul (V): " << flush;  // 1
    if (!(cin >> V) || V <= 0) {                        // 2
        cout << "Input V tidak valid.\n";               // 1
        return;                                         // 1
    }
    cout << "Masukkan jumlah sisi (E): " << flush;      // 1
    if (!(cin >> E) || E < 0) {                         // 2
        cout << "Input E tidak valid.\n";               // 1
        return;                                         // 1
    }

    vector<string> names(V);                            // V
    for (int i = 0; i < V; ++i) {                       // 1   // V   // V
        names[i] = "N" + to_string(i + 1);              // 2
    }

    vector<Edge> edges;                                 // 1
    edges.reserve(E);                                   // 1
    cout << "Format tiap sisi: u v bobot (nomor simpul 1.." << V << ")\n"; // 1
    for (int i = 0; i < E; ++i) {                       // 1   // E   // E
        int u = 0;                                      // 1
        int v = 0;                                      // 1
        long long w = 0;                                // 1
        cout << "Sisi " << (i + 1) << ": " << flush;    // 1
        if (!(cin >> u >> v >> w)) {                    // 1
            cout << "Input sisi tidak valid.\n";        // 1
            return;                                     // 1
        }
        if (u < 1 || u > V || v < 1 || v > V) {         // 4
            cout << "Nomor simpul harus di antara 1 sampai " << V << ".\n"; // 1
            --i;                                        // 1
            continue;                                   // 1
        }
        edges.push_back({u - 1, v - 1, w});             // 3
    }

    runKruskal("Input Manual Kruskal's Algorithm", V, names, edges); // 1
}

int main() {
    ios_base::sync_with_stdio(false);                   // 1
    cin.tie(nullptr);                                   // 1

    while (true) {                                      // loop menu
        cout << "\n=== PROGRAM PAA: KRUSKAL'S ALGORITHM (MST) ===\n"
             << "1. Demo Gambar 1 (Slide Kruskal: N1 - N8, 13 sisi)\n"
             << "2. Demo Gambar 2 (Graf 6 Simpul: a - f, 9 sisi)\n"
             << "3. Input Graf Manual\n"
             << "0. Keluar\n"
             << "Pilih menu (0-3): " << flush;          // 1

        int pilihan = -1;                               // 1
        if (!(cin >> pilihan)) {                        // 1
            break;                                      // 1
        }

        if (pilihan == 1) {                             // 1
            runPresetSlide1();                          // 1 (pemanggilan fungsi)
        } else if (pilihan == 2) {                      // 1
            runPresetSlide2();                          // 1
        } else if (pilihan == 3) {                      // 1
            runManualInput();                           // 1
        } else if (pilihan == 0) {                      // 1
            cout << "Selesai.\n";                       // 1
            break;                                      // 1
        } else {
            cout << "Pilihan tidak tersedia.\n";        // 1
        }
    }

    return 0;                                           // 1
}

/*
 * ============================================================================
 * ANALISIS KOMPLEKSITAS ALGORITMA KRUSKAL (STEP COUNTING & ASIMTOTIK)
 * ============================================================================
 * Definisi: V = jumlah simpul (vertices), E = jumlah sisi (edges).
 *
 * 1. Rincian Kompleksitas Waktu T(V, E):
 *    a. Pengurutan sisi (std::sort / Introsort)   : O(E log E)
 *    b. Inisialisasi DSU (parent & rnk)           : 5V + 1          -> O(V)
 *    c. Loop evaluasi sisi Greedy + DSU:
 *       - Best Case  (V - 1 sisi awal langsung
 *         membentuk MST tanpa siklus)             : ~ O((V - 1) * alpha(V))
 *       - Worst Case (harus cek seluruh E sisi)   : ~ O(E * alpha(V))
 *         dengan alpha(V) = inverse Ackermann (sangat kecil, <= 4 untuk input nyata).
 *    d. Cetak daftar MST (maksimal V - 1 sisi)    : 4(V - 1) + 1    -> O(V)
 *    e. Operasi inisialisasi & I/O konstan        : O(1)
 *
 *    Dominasi Kompleksitas Waktu T(V, E):
 *    - Best Case    (BC) : Omega(E log E)  [seluruh E sisi tetap diurutkan dulu]
 *    - Average Case (AC) : Theta(E log E)
 *    - Worst Case   (WC) : O(E log E)
 *    Catatan graf sederhana: karena E <= V^2, maka log E <= 2 log V, sehingga
 *    O(E log E) ekuivalen dengan O(E log V).
 *    Catatan DSU naif: jika tidak memakai Path Compression & Union by Rank,
 *    tahap seleksi bisa memburuk menjadi O(E * V) pada Worst Case.
 *
 * 2. Rincian Kompleksitas Ruang S(V, E):
 *    - Vector edges (menyimpan seluruh sisi)      : O(E)
 *    - Vector mst (menyimpan V - 1 sisi terpilih) : O(V)
 *    - Vector parent & rnk pada DSU               : O(V)
 *    - Call stack rekursi findSet (union by rank) : O(log V)
 *    Total Kompleksitas Ruang S(V, E)             : O(V + E)
 * ============================================================================
 */
