#include <iostream>
#include "algorithms.h"
#include "functions.h"

// BFS dari satu titik sumber, otomatis melewati jalur yang terblokir
HasilBfs jalankanBfs(const GrafDesa& g, int mulai) {
    int n = (int)g.titik.size();
    HasilBfs hasil;
    hasil.parent.assign(n, -1);
    hasil.langkah.assign(n, -1);
    hasil.jarak.assign(n, -1);

    queue<int> antrian;
    hasil.langkah[mulai] = 0;
    hasil.jarak[mulai] = 0;
    antrian.push(mulai);

    while (!antrian.empty()) {
        int u = antrian.front();
        antrian.pop();

        for (int i = 0; i < (int)g.adj[u].size(); i++) {
            Jalur j = g.adj[u][i];
            if (j.terblokir || hasil.langkah[j.tujuan] != -1) continue;

            hasil.langkah[j.tujuan] = hasil.langkah[u] + 1;
            hasil.jarak[j.tujuan] = hasil.jarak[u] + j.jarak;
            hasil.parent[j.tujuan] = u;
            antrian.push(j.tujuan);
        }
    }

    return hasil;
}

// Jalankan BFS dari setiap titik kumpul, pilih yang langkahnya paling sedikit.
// Jika jumlah langkah sama, pilih yang total jaraknya paling pendek.
RuteEvakuasi cariEvakuasiTercepat(const GrafDesa& g, int awal) {
    RuteEvakuasi terbaik;

    for (int i = 0; i < (int)g.titik.size(); i++) {
        if (g.titik[i].tipe != "TitikKumpul") continue;

        HasilBfs bfs = jalankanBfs(g, i);
        if (bfs.langkah[awal] == -1) continue;

        int langkah = bfs.langkah[awal];
        int totalJarak = bfs.jarak[awal];

        if (terbaik.tujuan == -1 || langkah < terbaik.langkah ||
            (langkah == terbaik.langkah && totalJarak < terbaik.totalJarak)) {
            terbaik.tujuan = i;
            terbaik.langkah = langkah;
            terbaik.totalJarak = totalJarak;
            terbaik.jalur.clear();

            // Susun jalur dari titik awal menuju titik kumpul
            for (int cur = awal; cur != -1; cur = bfs.parent[cur]) {
                terbaik.jalur.push_back(cur);
            }
        }
    }

    return terbaik;
}

// DFS kunjungan
void dfsKunjungan(const GrafDesa& g, int u, vector<bool>& dikunjungi) {
    dikunjungi[u] = true;
    for (int i = 0; i < (int)g.adj[u].size(); i++) {
        Jalur j = g.adj[u][i];
        if (!j.terblokir && !dikunjungi[j.tujuan]) {
            dfsKunjungan(g, j.tujuan, dikunjungi);
        }
    }
}

// DFS semua jalur (dengan batas jumlah jalur)
void dfsSemuaJalur(const GrafDesa& g, int u, int tujuan, int batas,
                   vector<bool>& sedangLewat, vector<int>& jalurSekarang,
                   vector<vector<int>>& semuaJalur) {
    if ((int)semuaJalur.size() >= batas) return;

    jalurSekarang.push_back(u);
    sedangLewat[u] = true;

    if (u == tujuan) {
        semuaJalur.push_back(jalurSekarang);
    } else {
        for (int i = 0; i < (int)g.adj[u].size(); i++) {
            Jalur j = g.adj[u][i];
            if (j.terblokir || sedangLewat[j.tujuan]) continue;

            dfsSemuaJalur(g, j.tujuan, tujuan, batas, sedangLewat, jalurSekarang, semuaJalur);
            if ((int)semuaJalur.size() >= batas) break;
        }
    }

    jalurSekarang.pop_back();
    sedangLewat[u] = false;
}

// Hitung jalur total dalam jalur
int hitungJarakJalur(const GrafDesa& g, const vector<int>& jalur) {
    int total = 0;
    for (int i = 0; i + 1 < (int)jalur.size(); i++) {
        int d = jarakLangsung(g, jalur[i], jalur[i + 1]);
        if (d == -1) return -1;
        total += d;
    }
    return total;
}

// Menu tampilan
void tampilkanMenu(const GrafDesa& g) {
    cout << "\n+---------------------------------------------+\n";
    cout << "|   JALUR EVAKUASI DESA (GRAPH + BFS + DFS)   |\n";
    cout << "+---------------------------------------------+\n";
    cout << " Lokasi: " << g.titik.size() << " titik | Jalur: " << hitungJumlahJalur(g) << " gang/jalan\n";
    cout << " 1. Tampilkan peta desa (lokasi & gang)\n";
    cout << " 2. Cari jalur evakuasi tercepat (BFS)\n";
    cout << " 3. Lihat semua jalur alternatif (DFS)\n";
    cout << " 4. Blokir / buka gang (simulasi bencana)\n";
    cout << " 5. Cek konektivitas evakuasi seluruh desa (DFS)\n";
    cout << " 0. Keluar\n";
}

void tampilkanPeta(const GrafDesa& g) {
    cout << "\n== DAFTAR LOKASI DESA ==\n";
    cout << left << setw(14) << "KODE" << setw(28) << "NAMA LOKASI" << "TIPE\n";
    cout << "-------------------------------------------------------\n";
    for (int i = 0; i < (int)g.titik.size(); i++) {
        cout << left << setw(14) << g.titik[i].kode
             << setw(28) << g.titik[i].nama
             << g.titik[i].tipe << "\n";
    }

    cout << "\n== DAFTAR GANG & JALAN (" << hitungJumlahJalur(g) << ") ==\n";
    for (int i = 0; i < (int)g.titik.size(); i++) {
        for (int k = 0; k < (int)g.adj[i].size(); k++) {
            Jalur j = g.adj[i][k];
            if (j.tujuan < i) continue;  // cetak satu kali saja untuk setiap pasang titik
            cout << " - " << left << setw(12) << g.titik[i].kode
                 << " -- " << setw(12) << g.titik[j.tujuan].kode
                 << right << setw(4) << j.jarak << " m"
                 << (j.terblokir ? "   [TERBLOKIR]" : "") << "\n";
        }
    }
}

void menuCariEvakuasi(const GrafDesa& g) {
    string kode;
    cout << "\nMasukkan kode lokasi awal (contoh RT04): ";
    cin >> kode;

    int awal = cariIndex(g, kode);
    if (awal == -1) {
        cout << "Lokasi tidak ditemukan: " << kode << ". Lihat menu 1 untuk daftar kode.\n";
        return;
    }

    if (g.titik[awal].tipe == "TitikKumpul") {
        cout << g.titik[awal].nama << " sudah merupakan titik kumpul aman.\n";
        return;
    }

    RuteEvakuasi rute = cariEvakuasiTercepat(g, awal);
    if (rute.tujuan == -1) {
        cout << "Tidak ada jalur evakuasi yang bisa dilewati! Hubungi petugas desa.\n";
        return;
    }

    cout << "\nJalur evakuasi tercepat (BFS):\n";
    for (int i = 0; i < (int)rute.jalur.size(); i++) {
        Titik t = g.titik[rute.jalur[i]];
        cout << " " << (i + 1) << ". [" << t.kode << "] " << t.nama << "\n";
        if (i + 1 < (int)rute.jalur.size()) {
            int d = jarakLangsung(g, rute.jalur[i], rute.jalur[i + 1]);
            cout << "      | lewat gang/jalan, " << d << " m\n";
        }
    }
    cout << "\nTujuan : " << g.titik[rute.tujuan].nama << "\n";
    cout << "Langkah: " << rute.langkah << " | Total jarak: " << rute.totalJarak << " m\n";
}

void menuJalurAlternatif(const GrafDesa& g) {
    string kode;
    cout << "\nMasukkan kode lokasi awal (contoh RT04): ";
    cin >> kode;

    int awal = cariIndex(g, kode);
    if (awal == -1) {
        cout << "Lokasi tidak ditemukan: " << kode << ". Lihat menu 1.\n";
        return;
    }

    RuteEvakuasi terbaik = cariEvakuasiTercepat(g, awal);
    if (terbaik.tujuan == -1) {
        cout << "Tidak ada titik kumpul yang bisa dicapai dari " << g.titik[awal].kode << ".\n";
        return;
    }

    int batas = 8;
    vector<bool> sedangLewat(g.titik.size(), false);
    vector<int> jalurSekarang;
    vector<vector<int>> semuaJalur;

    dfsSemuaJalur(g, awal, terbaik.tujuan, batas, sedangLewat, jalurSekarang, semuaJalur);

    cout << "\nJalur alternatif (DFS) menuju " << g.titik[terbaik.tujuan].nama << ":\n";
    for (int i = 0; i < (int)semuaJalur.size(); i++) {
        cout << " " << (i + 1) << ". ";
        for (int j = 0; j < (int)semuaJalur[i].size(); j++) {
            if (j > 0) cout << " -> ";
            cout << g.titik[semuaJalur[i][j]].kode;
        }
        cout << "  (" << hitungJarakJalur(g, semuaJalur[i]) << " m)\n";
    }

    cout << "\nBFS memilih jalur dengan langkah paling sedikit (" << terbaik.langkah
         << " langkah, " << terbaik.totalJarak << " m).\n";
    cout << "DFS menampilkan semua jalur cadangan (ditemukan " << semuaJalur.size() << " jalur).\n";
}

void menuBlokirJalur(GrafDesa& g) {
    string kodeA, kodeB;
    cout << "\nMasukkan kode lokasi A (contoh GG-MAWAR): ";
    cin >> kodeA;
    cout << "Masukkan kode lokasi B (contoh SP-UTARA): ";
    cin >> kodeB;

    int a = cariIndex(g, kodeA);
    int b = cariIndex(g, kodeB);
    if (a == -1 || b == -1) {
        cout << "Kode lokasi tidak ditemukan. Lihat menu 1.\n";
        return;
    }

    if (jarakLangsung(g, a, b) == -1) {
        cout << "Tidak ada jalur langsung antara " << g.titik[a].kode
             << " dan " << g.titik[b].kode << ".\n";
        return;
    }

    bool blokirBaru = !apakahTerblokir(g, a, b);
    ubahStatusBlokir(g, a, b, blokirBaru);

    cout << "Jalur " << g.titik[a].kode << " -- " << g.titik[b].kode
         << " sekarang " << (blokirBaru ? "TERBLOKIR" : "TERBUKA") << ".\n";
    if (blokirBaru) {
        cout << "Gunakan menu 2 untuk melihat rute evakuasi pengganti.\n";
    }
}

void menuCekKonektivitas(const GrafDesa& g) {
    vector<bool> aman(g.titik.size(), false);
    vector<int> daftarTk;

    // DFS dari setiap titik kumpul: semua titik yang tercapai berarti punya jalur keluar
    for (int i = 0; i < (int)g.titik.size(); i++) {
        if (g.titik[i].tipe == "TitikKumpul") {
            daftarTk.push_back(i);
            vector<bool> dikunjungi(g.titik.size(), false);
            dfsKunjungan(g, i, dikunjungi);
            for (int j = 0; j < (int)g.titik.size(); j++) {
                if (dikunjungi[j]) aman[j] = true;
            }
        }
    }

    cout << "\n== KONEKTIVITAS EVAKUASI DESA (DFS) ==\n";
    cout << "Titik kumpul: ";
    for (int i = 0; i < (int)daftarTk.size(); i++) {
        if (i > 0) cout << ", ";
        cout << g.titik[daftarTk[i]].kode;
    }
    cout << "\n\n";

    int totalPemukiman = 0;
    int pemukimanAman = 0;
    for (int i = 0; i < (int)g.titik.size(); i++) {
        if (g.titik[i].tipe != "Pemukiman") continue;
        totalPemukiman++;
        if (aman[i]) {
            pemukimanAman++;
        } else {
            cout << "  [BAHAYA] " << g.titik[i].kode << " - " << g.titik[i].nama
                 << " terisolasi, tidak ada jalur ke titik kumpul!\n";
        }
    }

    if (pemukimanAman == totalPemukiman) {
        cout << "Semua " << totalPemukiman << " area pemukiman aman dan terhubung ke titik kumpul.\n";
    } else {
        cout << pemukimanAman << " dari " << totalPemukiman
             << " area pemukiman aman. Periksa gang/jalan yang terblokir.\n";
    }
}
