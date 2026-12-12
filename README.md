# Sistem Pencarian Jalur Evakuasi Desa

Program C++17 untuk mencari jalur evakuasi warga desa saat terjadi bencana
memakai **graph** dengan kombinasi algoritma **BFS (Breadth-First Search)** dan
**DFS (Depth-First Search)**.

Referensi teknis. Untuk penjelasan langkah demi langkah bagi pemula, lihat
[`README2.md`](README2.md).

## Isi folder

| File | Keterangan |
|------|------------|
| `main.cpp` | Graph desa, BFS, DFS, data gang pemukiman, simulasi blokir, menu CLI |
| `Makefile` | Perintah build dan run |
| `README.md` | Dokumentasi ini |
| `README2.md` | Panduan belajar: alur program, trace BFS/DFS, skenario presentasi |

## Model graph

- **Titik (node)** = area pemukiman/fasilitas desa, gang pemukiman, simpang
  jalan utama, dan titik kumpul. Total 15 titik.
- **Sisi (edge)** = gang atau jalan penghubung antar titik, berbobot jarak
  dalam meter.
- Graph **tidak berarah** (bisa dilewati dua arah).
- Setiap sisi punya status **terbuka / terblokir** untuk simulasi bencana
  (banjir, pohon tumbang, atau longsor).

```
RT01 ──┐
       ├─ GG-MAWAR ──┬─ SP-UTARA ─── TK-LAPANGAN
RT02 ──┤             │      │
       │             │  GG-KENANGA ──┬─ RT03
BALAI ─┴─ GG-MELATI ─┘      │        └─ SD
             │          GG-BAMBU ──┐
          GG-SAWO ─────────────────┼─ RT04
             │                     │
             └──── SP-SELATAN ─────┴─ TK-POSKO
```

Gang-gang pemukiman (`GG-MAWAR`, `GG-MELATI`, `GG-KENANGA`, `GG-BAMBU`,
`GG-SAWO`) saling terhubung menuju dua simpang utama (`SP-UTARA` dan
`SP-SELATAN`) yang mengarah ke dua titik kumpul (`TK-LAPANGAN` dan `TK-POSKO`).

Data peta desa ada di fungsi `buatPetaDesa()` pada `main.cpp`. Tambah lokasi
dengan `tambahTitik(...)` dan gang/jalan dengan `tambahJalur(...)`.

## Pembagian tugas BFS dan DFS

| Algoritma | Dipakai untuk | Alasan |
|-----------|---------------|--------|
| **BFS** | Jalur evakuasi tercepat | Menjelajah per lapisan, jadi jalur pertama yang ditemukan memakai jumlah langkah paling sedikit |
| **DFS** | Semua jalur alternatif | Penelusuran mendalam dengan backtracking bisa mendata semua jalur cadangan |
| **DFS** | Cek konektivitas evakuasi | Satu kali penelusuran cukup untuk membuktikan pemukiman bisa atau tidak bisa mencapai titik kumpul |

BFS dijalankan dari setiap titik kumpul. Hasil terbaik dipilih berdasarkan
jumlah langkah paling sedikit; bila seri, total meter terkecil. DFS dipakai saat
pengguna ingin melihat jalur cadangan lewat gang lain, dan untuk memeriksa
pemukiman yang terisolasi.

## Fitur

1. **Peta desa** semua lokasi dan gang/jalan, termasuk status terblokir.
2. **Jalur evakuasi tercepat (BFS)** dari lokasi mana pun ke titik kumpul,
   lengkap dengan langkah dan total jarak.
3. **Semua jalur alternatif (DFS)** ke titik kumpul yang dipilih BFS, maksimal
   8 jalur pertama.
4. **Blokir / buka gang** untuk simulasi bencana, lalu cari rute pengganti.
5. **Cek konektivitas (DFS)** seluruh area pemukiman ke titik kumpul dan
   laporkan wilayah yang terisolasi.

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

Evakuasi dari Pemukiman RT 04:

```
Pilih menu: 2
Masukkan kode lokasi awal (contoh RT04): RT04
```

Hasil:

```
Jalur evakuasi tercepat (BFS):
 1. [RT04] Pemukiman RT 04
      | lewat gang/jalan, 60 m
 2. [GG-BAMBU] Gang Bambu
      | lewat gang/jalan, 70 m
 3. [SP-SELATAN] Simpang Jalan Selatan
      | lewat gang/jalan, 110 m
 4. [TK-POSKO] Titik Kumpul Posko Bukit

Tujuan : Titik Kumpul Posko Bukit
Langkah: 3 | Total jarak: 240 m
```

Blokir gang lalu evakuasi ulang:

```
Pilih menu: 4
Masukkan kode lokasi A (contoh GG-MAWAR): GG-BAMBU
Masukkan kode lokasi B (contoh SP-UTARA): SP-SELATAN
Jalur GG-BAMBU -- SP-SELATAN sekarang TERBLOKIR.

Pilih menu: 2
Masukkan kode lokasi awal (contoh RT04): RT04
```

Rute otomatis beralih lewat `GG-SAWO` menuju `SP-SELATAN` dan `TK-POSKO`
(3 langkah, 245 m).

## Cara kerja

### BFS

1. Titik kumpul dimasukkan ke `queue` dengan langkah 0.
2. Ambil titik terdepan, lalu masukkan semua tetangga yang belum dikunjungi dan
   tidak terblokir.
3. Simpan `parent` tiap titik untuk membangun jalur.
4. Jalur dibentuk dari lokasi awal menelusuri `parent` sampai titik kumpul.

### DFS

1. Tandai titik awal sudah dikunjungi.
2. Telusuri satu gang/jalan sedalam mungkin, mundur bila buntu (backtracking).
3. Untuk pencarian jalur alternatif, catat jalur saat mencapai tujuan lalu
   mundur untuk mencari kemungkinan lewat gang lain.
4. Untuk konektivitas, cukup tandai semua titik yang tercapai dari tiap titik
   kumpul.

## Catatan

- BFS mengoptimalkan jumlah langkah, bukan meter. Meter dipakai sebagai
  penentu bila jumlah langkah seri.
- Semua data ada di memori; tidak ada file eksternal atau database.
- Gang yang terblokir dilewati oleh BFS dan DFS, jadi rute yang ditampilkan
  selalu menghindari jalur tersebut.
- Jumlah jalur alternatif dibatasi 8 agar keluaran tetap ringkas.

## Kompleksitas

Dengan V titik dan E jalur:

| Operasi | Kompleksitas |
|---------|--------------|
| Satu kali BFS | O(V + E) |
| DFS konektivitas | O(V + E) |
| DFS semua jalur | Eksponensial, dibatasi 8 jalur |
| Pencarian kode | O(V) (perulangan sederhana) |
