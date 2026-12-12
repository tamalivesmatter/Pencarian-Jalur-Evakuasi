#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include "types.h"

// Data setiap lokasi di desa
void tambahTitik(GrafDesa& g, string kode, string nama, string tipe);

// Data jalan/gang yang menghubungkan dua titik
void tambahJalur(GrafDesa& g, string kodeA, string kodeB, int jarak);

// Hitung jumlah jalur di graf
int hitungJumlahJalur(const GrafDesa& g);

// Cari jarak langsung antara dua titik
int jarakLangsung(const GrafDesa& g, int a, int b);

// Cek apakah jalur terblokir
bool apakahTerblokir(const GrafDesa& g, int a, int b);

// Ubah status blokir jalur
bool ubahStatusBlokir(GrafDesa& g, int a, int b, bool blokir);

// Buat peta desa lengkap dengan titik dan jalur
GrafDesa buatPetaDesa();

#endif
