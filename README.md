# Sistem Pencarian Jalur Evakuasi Bencana

Program C++17 untuk mencari jalur evakuasi di dalam gedung memakai **graph**
dengan kombinasi algoritma **BFS (Breadth-First Search)** dan **DFS
(Depth-First Search)**.

Referensi teknis. Untuk penjelasan langkah demi langkah bagi pemula, lihat
[`README2.md`](README2.md).

## Isi folder

| File | Keterangan |
|------|------------|
| `main.cpp` | Graph, BFS, DFS, data gedung, simulasi blokir jalur, menu CLI |
| `Makefile` | Perintah build dan run |
| `README.md` | Dokumentasi ini |
| `README2.md` | Panduan belajar: alur program, trace BFS/DFS, skenario presentasi |

## Model graph

- **Titik (node)** = ruang, koridor, tangga, pintu keluar, dan titik kumpul.
  Total 17 titik.
- **Sisi (edge)** = jalur evakuasi antar titik, berbobot jarak meter.
- Graph **tidak berarah** (bisa dilewati dua arah).
- Setiap sisi punya status **buka / terblokir** untuk simulasi bencana.

```
Lantai 3:  R301 ──┐
           LAB301 ─┴─ KOR3A ──┬── TG-UTAMA ──┬── KOR1A ── EXIT-U ── TK-U
                              └── TG-DARURAT ┘      │
Lantai 2:  R201 ── KOR2A ── KOR2B ── R202          KOR1B ── EXIT-S ── TK-S
                     │                             │
                     └──────── TG-DARURAT ─────────┘
Lantai 1:  R101 ── KOR1A ── KOR1B ── R102
```

Tangga utama dan tangga darurat menghubungkan lantai 1, 2, dan 3. Dua pintu
keluar mengarah ke dua titik kumpul.

Data gedung ada di fungsi `buildBuilding()` pada `main.cpp`. Tambah titik dengan
`addNode(...)` dan jalur dengan `addEdge(...)`.

## Pembagian tugas BFS dan DFS

| Algoritma | Dipakai untuk | Alasan |
|-----------|---------------|--------|
| **BFS** | Jalur evakuasi tercepat | Menjelajah per lapisan, jadi jalur pertama yang ditemukan memakai jumlah langkah paling sedikit |
| **DFS** | Semua jalur alternatif | Penelusuran mendalam dengan backtracking bisa mendata semua jalur sederhana |
| **DFS** | Cek konektivitas evakuasi | Satu kali penelusuran cukup untuk membuktikan ruang bisa atau tidak bisa mencapai titik kumpul |

BFS dijalankan dari setiap titik kumpul. Hasil terbaik dipilih berdasarkan
jumlah langkah paling sedikit; bila seri, total meter terkecil. DFS dipakai saat
pengguna ingin melihat jalur cadangan, dan untuk memeriksa ruang yang terisolasi.

## Fitur

1. **Denah** semua lokasi dan jalur, termasuk status terblokir.
2. **Jalur evakuasi tercepat (BFS)** dari ruang mana pun ke titik kumpul,
   lengkap dengan langkah dan total jarak.
3. **Semua jalur alternatif (DFS)** ke titik kumpul yang dipilih BFS, maksimal
   8 jalur pertama.
4. **Blokir / buka jalur** untuk simulasi bencana, lalu cari rute pengganti.
5. **Cek konektivitas (DFS)** seluruh ruang ke titik kumpul dan laporkan ruang
   yang terisolasi.

## Build

```bash
cd "SMT 3/Struktur Data/sistem-jalur-evakuasi"
make
./evakuasi
```

Tanpa `make`:

```bash
g++ -std=c++17 -O2 -Wall -Wextra -o evakuasi main.cpp
./evakuasi
```

## Contoh pemakaian

Evakuasi dari Lab Komputer 301:

```
Pilih menu: 2
Kode ruang / lokasi awal evakuasi (contoh R301): LAB301
```

Hasil:

```
Jalur evakuasi tercepat (BFS):
 1. [LAB301] Lab Komputer 301 (lantai 3)
      | lewat jalur, 9 m
 2. [KOR3A] Koridor Lantai 3 Sayap A (lantai 3)
      | lewat jalur, 5 m
 3. [TG-UTAMA] Tangga Utama
      | lewat jalur, 6 m
 4. [KOR1A] Koridor Lantai 1 Sayap A (lantai 1)
      | lewat jalur, 10 m
 5. [EXIT-U] Pintu Keluar Utara (lantai 1)
      | lewat jalur, 25 m
 6. [TK-U] Titik Kumpul Lapangan Utara

Tujuan : Titik Kumpul Lapangan Utara
Langkah: 5 | Total: 55 m
```

Blokir jalur lalu evakuasi ulang:

```
Pilih menu: 4
Kode lokasi A (contoh KOR1A): KOR1A
Kode lokasi B (contoh EXIT-U): EXIT-U
Jalur KOR1A -- EXIT-U sekarang TERBLOKIR.

Pilih menu: 2
Kode ruang / lokasi awal evakuasi (contoh R301): R101
```

Rute otomatis beralih ke pintu selatan lewat KOR1B.

## Cara kerja

### BFS

1. Titik kumpul dimasukkan ke queue dengan jarak 0.
2. Ambil titik terdepan, lalu masukkan semua tetangga yang belum dikunjungi dan
   belum terblokir.
3. Simpan `parent` tiap titik untuk membangun jalur.
4. Jalur dibentuk dari ruang menelusuri `parent` sampai titik kumpul.

### DFS

1. Tandai titik awal sudah dikunjungi.
2. Telusuri satu tetangga sedalam mungkin, mundur bila buntu (backtracking).
3. Untuk pencarian jalur, catat jalur saat mencapai tujuan lalu mundur untuk
   mencari kemungkinan lain.
4. Untuk konektivitas, cukup tandai semua titik yang tercapai dari tiap titik
   kumpul.

## Catatan

- BFS mengoptimalkan jumlah langkah, bukan meter. Meter dipakai sebagai
  penentu bila jumlah langkah seri.
- Semua data ada di memori; tidak ada file eksternal atau database.
- Jalur yang terblokir dilewati oleh BFS dan DFS, jadi rute yang ditampilkan
  selalu menghindari jalur tersebut.
- Jumlah jalur alternatif dibatasi 8 agar keluaran tetap ringkas.

## Kompleksitas

Dengan V titik dan E jalur:

| Operasi | Kompleksitas |
|---------|--------------|
| Satu kali BFS | O(V + E) |
| DFS konektivitas | O(V + E) |
| DFS semua jalur | Eksponensial, dibatasi 8 jalur |
| Pencarian kode | O(1) rata-rata (hash map) |
