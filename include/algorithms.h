#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include "types.h"
#include "functions.h"

// Hasil BFS dari satu titik sumber
struct HasilBfs {
    vector<int> parent;
    vector<int> langkah;
    vector<int> jarak;
};

// BFS dari satu titik sumber, otomatis melewati jalur yang terblokir
HasilBfs jalankanBfs(const GrafDesa& g, int mulai);

// Rute evakuasi tercepat
struct RuteEvakuasi {
    int tujuan = -1;
    vector<int> jalur;
    int langkah = 0;
    int totalJarak = 0;
};

// Jalankan BFS dari setiap titik kumpul, pilih yang langkahnya paling sedikit.
// Jika jumlah langkah sama, pilih yang total jaraknya paling pendek.
RuteEvakuasi cariEvakuasiTercepat(const GrafDesa& g, int awal);

// DFS kunjungan
void dfsKunjungan(const GrafDesa& g, int u, vector<bool>& dikunjungi);

// DFS semua jalur (dengan batas jumlah jalur)
void dfsSemuaJalur(const GrafDesa& g, int u, int tujuan, int batas,
                   vector<bool>& sedangLewat, vector<int>& jalurSekarang,
                   vector<vector<int>>& semuaJalur);

// Hitung jalur total dalam jalur
int hitungJarakJalur(const GrafDesa& g, const vector<int>& jalur);

// Menu tampilan
void tampilkanMenu(const GrafDesa& g);
void tampilkanPeta(const GrafDesa& g);
void menuCariEvakuasi(const GrafDesa& g);
void menuJalurAlternatif(const GrafDesa& g);
void menuBlokirJalur(GrafDesa& g);
void menuCekKonektivitas(const GrafDesa& g);

#endif