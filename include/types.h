#ifndef TYPES_H
#define TYPES_H

#include <string>
#include <vector>
#include <queue>
#include <iomanip>
#include <cctype>

using namespace std;

// Data setiap lokasi di desa
struct Titik {
    string kode;
    string nama;
    string tipe;  // "Pemukiman", "Gang", "Simpang", "TitikKumpul"
};

// Data jalan/gang yang menghubungkan dua titik
struct Jalur {
    int tujuan;
    int jarak;       // dalam meter
    bool terblokir;  // true jika tertutup bencana
};

// Struktur graf desa menggunakan adjacency list
struct GrafDesa {
    vector<Titik> titik;
    vector<vector<Jalur>> adj;
};

// Ubah teks ke huruf besar agar input kode tidak sensitif huruf besar/kecil
string hurufBesar(string s);

// Cari nomor indeks titik berdasarkan kode, return -1 jika tidak ketemu
int cariIndex(const GrafDesa& g, string kode);

#endif