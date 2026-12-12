#include "functions.h"
#include "types.h"

// Data setiap lokasi di desa
void tambahTitik(GrafDesa& g, string kode, string nama, string tipe) {
    if (cariIndex(g, kode) != -1) return;
    Titik t;
    t.kode = kode;
    t.nama = nama;
    t.tipe = tipe;
    g.titik.push_back(t);
    g.adj.push_back(vector<Jalur>());
}

// Ubah teks ke huruf besar agar input kode tidak sensitif huruf besar/kecil
string hurufBesar(string s) {
    for (int i = 0; i < (int)s.size(); i++) {
        s[i] = toupper((unsigned char)s[i]);
    }
    return s;
}

// Cari nomor indeks titik berdasarkan kode, return -1 jika tidak ketemu
int cariIndex(const GrafDesa& g, string kode) {
    string target = hurufBesar(kode);
    for (int i = 0; i < (int)g.titik.size(); i++) {
        if (hurufBesar(g.titik[i].kode) == target) {
            return i;
        }
    }
    return -1;
}

// Data jalan/gang yang menghubungkan dua titik
void tambahJalur(GrafDesa& g, string kodeA, string kodeB, int jarak) {
    int a = cariIndex(g, kodeA);
    int b = cariIndex(g, kodeB);
    if (a == -1 || b == -1 || a == b || jarak <= 0) return;

    g.adj[a].push_back({b, jarak, false});
    g.adj[b].push_back({a, jarak, false});
}

// Hitung jumlah jalur di graf
int hitungJumlahJalur(const GrafDesa& g) {
    int total = 0;
    for (int i = 0; i < (int)g.adj.size(); i++) {
        total += (int)g.adj[i].size();
    }
    return total / 2;
}

// Cari jarak langsung antara dua titik
int jarakLangsung(const GrafDesa& g, int a, int b) {
    for (int i = 0; i < (int)g.adj[a].size(); i++) {
        if (g.adj[a][i].tujuan == b) {
            return g.adj[a][i].jarak;
        }
    }
    return -1;
}

// Cek apakah jalur terblokir
bool apakahTerblokir(const GrafDesa& g, int a, int b) {
    for (int i = 0; i < (int)g.adj[a].size(); i++) {
        if (g.adj[a][i].tujuan == b) {
            return g.adj[a][i].terblokir;
        }
    }
    return false;
}

// Ubah status blokir jalur
bool ubahStatusBlokir(GrafDesa& g, int a, int b, bool blokir) {
    if (jarakLangsung(g, a, b) == -1) return false;
    for (int i = 0; i < (int)g.adj[a].size(); i++) {
        if (g.adj[a][i].tujuan == b) g.adj[a][i].terblokir = blokir;
    }
    for (int i = 0; i < (int)g.adj[b].size(); i++) {
        if (g.adj[b][i].tujuan == a) g.adj[b][i].terblokir = blokir;
    }
    return true;
}

// Buat peta desa lengkap dengan titik dan jalur
GrafDesa buatPetaDesa() {
    GrafDesa g;

    // Area pemukiman dan fasilitas warga
    tambahTitik(g, "RT01", "Pemukiman RT 01", "Pemukiman");
    tambahTitik(g, "RT02", "Pemukiman RT 02", "Pemukiman");
    tambahTitik(g, "RT03", "Pemukiman RT 03", "Pemukiman");
    tambahTitik(g, "RT04", "Pemukiman RT 04", "Pemukiman");
    tambahTitik(g, "BALAI", "Balai Desa", "Pemukiman");
    tambahTitik(g, "SD", "SDN 01 Desa", "Pemukiman");

    // Gang-gang pemukiman
    tambahTitik(g, "GG-MAWAR", "Gang Mawar", "Gang");
    tambahTitik(g, "GG-MELATI", "Gang Melati", "Gang");
    tambahTitik(g, "GG-KENANGA", "Gang Kenanga", "Gang");
    tambahTitik(g, "GG-BAMBU", "Gang Bambu", "Gang");
    tambahTitik(g, "GG-SAWO", "Gang Sawo", "Gang");

    // Simpang jalan utama desa
    tambahTitik(g, "SP-UTARA", "Simpang Jalan Utara", "Simpang");
    tambahTitik(g, "SP-SELATAN", "Simpang Jalan Selatan", "Simpang");

    // Titik kumpul evakuasi
    tambahTitik(g, "TK-LAPANGAN", "Titik Kumpul Lapangan Desa", "TitikKumpul");
    tambahTitik(g, "TK-POSKO", "Titik Kumpul Posko Bukit", "TitikKumpul");

    // Koneksi antar titik (jarak dalam meter)
    tambahJalur(g, "RT01", "GG-MAWAR", 40);
    tambahJalur(g, "RT02", "GG-MAWAR", 50);
    tambahJalur(g, "RT02", "GG-MELATI", 45);
    tambahJalur(g, "BALAI", "GG-MELATI", 35);
    tambahJalur(g, "RT03", "GG-KENANGA", 55);
    tambahJalur(g, "SD", "GG-KENANGA", 40);
    tambahJalur(g, "RT04", "GG-BAMBU", 60);
    tambahJalur(g, "RT04", "GG-SAWO", 50);

    tambahJalur(g, "GG-MAWAR", "GG-MELATI", 70);
    tambahJalur(g, "GG-MAWAR", "SP-UTARA", 80);
    tambahJalur(g, "GG-MELATI", "GG-SAWO", 65);
    tambahJalur(g, "GG-MELATI", "SP-SELATAN", 75);
    tambahJalur(g, "GG-KENANGA", "GG-BAMBU", 60);
    tambahJalur(g, "GG-KENANGA", "SP-UTARA", 90);
    tambahJalur(g, "GG-BAMBU", "SP-SELATAN", 70);
    tambahJalur(g, "GG-SAWO", "SP-SELATAN", 85);

    tambahJalur(g, "SP-UTARA", "TK-LAPANGAN", 100);
    tambahJalur(g, "SP-SELATAN", "TK-POSKO", 110);

    return g;
}
