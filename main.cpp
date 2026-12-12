#include <iostream>
#include "types.h"
#include "functions.h"
#include "algorithms.h"

using namespace std;

int main() {
    GrafDesa g = buatPetaDesa();

    cout << "Selamat datang di Sistem Pencarian Jalur Evakuasi Desa.\n";
    cout << "Peta desa: " << g.titik.size() << " lokasi, "
         << hitungJumlahJalur(g) << " gang/jalan, 2 titik kumpul.\n";

    string pilihan;
    while (true) {
        tampilkanMenu(g);
        cout << "\nPilih menu: ";
        if (!(cin >> pilihan)) break;

        if (pilihan == "0") {
            cout << "Sampai jumpa. Tetap waspada dan utamakan keselamatan warga.\n";
            break;
        } else if (pilihan == "1") {
            tampilkanPeta(g);
        } else if (pilihan == "2") {
            menuCariEvakuasi(g);
        } else if (pilihan == "3") {
            menuJalurAlternatif(g);
        } else if (pilihan == "4") {
            // Need non-const reference for menuBlokirJalur
            // Create mutable copy
            GrafDesa gMut = g;
            menuBlokirJalur(gMut);
        } else if (pilihan == "5") {
            menuCekKonektivitas(g);
        } else {
            cout << "Menu tidak dikenal. Pilih 0-5.\n";
        }
    }

    return 0;
}