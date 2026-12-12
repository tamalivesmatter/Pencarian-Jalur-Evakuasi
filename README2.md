# Panduan Belajar: Sistem Pencarian Jalur Evakuasi Desa

Penjelasan langkah demi langkah untuk pemula: cara kerja program, alur kode,
contoh perhitungan BFS dan DFS, sampai skenario presentasi.

Referensi teknis singkat ada di [`README.md`](README.md). Dokumen ini untuk
dibaca pelan-pelan sambil membuka `main.cpp`.

Program ini mencari jalan keluar tercepat dari area pemukiman warga menuju
titik kumpul saat terjadi bencana di desa (misalnya banjir atau longsor), lalu
bisa menampilkan jalur-jalur alternatif lewat gang lain. Semua perhitungan
memakai **graph** dengan dua algoritma: **BFS** dan **DFS**.

## 1. Cara menjalankan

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

Saat program jalan, kamu melihat menu:

```
 1. Tampilkan peta desa (lokasi & gang)
 2. Cari jalur evakuasi tercepat (BFS)
 3. Lihat semua jalur alternatif (DFS)
 4. Blokir / buka gang (simulasi bencana)
 5. Cek konektivitas evakuasi seluruh desa (DFS)
 0. Keluar
```

Semua kode ada di satu file: `main.cpp`.

## 2. Gambaran singkat

Bayangkan peta sebuah desa. Area pemukiman (RT, Balai Desa, SD), gang-gang
pemukiman, simpang jalan, dan titik kumpul adalah **titik**. Gang atau jalan
yang menghubungkan antar titik adalah **garis**. Program mencari urutan titik
dari rumah warga sampai ke titik kumpul aman.

Analogi sederhana:

- Titik = lokasi di desa (RT, gang, simpang, titik kumpul).
- Jalur = gang atau jalan penghubung antar titik.
- Bobot = panjang gang/jalan dalam meter.
- Blokir = gang ditutup karena banjir, pohon tumbang, atau longsor.
- Tujuan = mencari rute keluar dengan jumlah persimpangan/langkah paling sedikit.

## 3. Istilah graph yang dipakai

| Istilah | Arti di program ini | Contoh |
|---------|---------------------|--------|
| Node / titik | Satu lokasi di desa | `RT01`, `GG-MAWAR`, `TK-LAPANGAN` |
| Edge / sisi | Gang atau jalan antara dua lokasi | `RT01 -- GG-MAWAR` |
| Bobot | Panjang gang/jalan dalam meter | 40 m |
| Graph tidak berarah | Gang bisa dilewati dua arah | `A -- B` sama dengan `B -- A` |
| Adjacency list | Daftar tetangga tiap titik | `GG-MAWAR` bertetangga dengan `RT01`, `RT02`, `GG-MELATI`, `SP-UTARA` |
| Terblokir | Sisi tidak boleh dilewati | simulasi bencana |
| Path | Urutan titik yang saling tersambung | `RT01 -> GG-MAWAR -> SP-UTARA -> TK-LAPANGAN` |

Di kode, titik disimpan dengan `struct` sederhana:

```cpp
struct Titik {
    string kode;  // contoh: "RT01", "GG-MAWAR", "TK-LAPANGAN"
    string nama;
    string tipe;  // "Pemukiman", "Gang", "Simpang", "TitikKumpul"
};
```

Sisi disimpan sebagai daftar tetangga:

```cpp
struct Jalur {
    int tujuan;      // indeks titik tujuan
    int jarak;       // panjang gang/jalan (meter)
    bool terblokir;  // true = gang ditutup
};
```

Grafnya sendiri dibungkus dalam `struct GrafDesa`:

```cpp
struct GrafDesa {
    vector<Titik> titik;
    vector<vector<Jalur>> adj;
};
```

Setiap titik punya `vector<Jalur>`. Jadi `g.adj[6]` berisi semua gang/jalan
yang tersambung ke titik nomor 6. Cara ini disebut **adjacency list**.

## 4. Data desa

Peta desa contoh punya **15 titik** dan **18 jalur**, dengan **2 titik kumpul**.
Data dibuat di fungsi `buatPetaDesa()`.

### 4.1 Daftar titik

| Kode | Nama Lokasi | Tipe |
|------|-------------|------|
| RT01 | Pemukiman RT 01 | Pemukiman |
| RT02 | Pemukiman RT 02 | Pemukiman |
| RT03 | Pemukiman RT 03 | Pemukiman |
| RT04 | Pemukiman RT 04 | Pemukiman |
| BALAI | Balai Desa | Pemukiman |
| SD | SDN 01 Desa | Pemukiman |
| GG-MAWAR | Gang Mawar | Gang |
| GG-MELATI | Gang Melati | Gang |
| GG-KENANGA | Gang Kenanga | Gang |
| GG-BAMBU | Gang Bambu | Gang |
| GG-SAWO | Gang Sawo | Gang |
| SP-UTARA | Simpang Jalan Utara | Simpang |
| SP-SELATAN | Simpang Jalan Selatan | Simpang |
| TK-LAPANGAN | Titik Kumpul Lapangan Desa | TitikKumpul |
| TK-POSKO | Titik Kumpul Posko Bukit | TitikKumpul |

### 4.2 Daftar gang & jalan

| Jalur | Jarak |
|-------|-------|
| RT01 -- GG-MAWAR | 40 m |
| RT02 -- GG-MAWAR | 50 m |
| RT02 -- GG-MELATI | 45 m |
| BALAI -- GG-MELATI | 35 m |
| RT03 -- GG-KENANGA | 55 m |
| SD -- GG-KENANGA | 40 m |
| RT04 -- GG-BAMBU | 60 m |
| RT04 -- GG-SAWO | 50 m |
| GG-MAWAR -- GG-MELATI | 70 m |
| GG-MAWAR -- SP-UTARA | 80 m |
| GG-MELATI -- GG-SAWO | 65 m |
| GG-MELATI -- SP-SELATAN | 75 m |
| GG-KENANGA -- GG-BAMBU | 60 m |
| GG-KENANGA -- SP-UTARA | 90 m |
| GG-BAMBU -- SP-SELATAN | 70 m |
| GG-SAWO -- SP-SELATAN | 85 m |
| SP-UTARA -- TK-LAPANGAN | 100 m |
| SP-SELATAN -- TK-POSKO | 110 m |

### 4.3 Bentuk peta desa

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

## 5. Peta kode

Semua ada di `main.cpp` dengan gaya prosedural (tanpa `class` yang rumit).
Urutannya:

| Bagian | Fungsi | Tugas |
|--------|--------|-------|
| Struktur data | `Titik`, `Jalur`, `GrafDesa` | Menyimpan daftar lokasi dan adjacency list |
| Utilitas | `hurufBesar`, `cariIndex`, `tambahTitik`, `tambahJalur` | Kelola titik, jalur, dan pencarian kode |
| Data desa | `buatPetaDesa` | Mengisi peta desa contoh (15 titik, 18 jalur) |
| BFS | `jalankanBfs`, `cariEvakuasiTercepat` | Mencari rute tercepat ke titik kumpul |
| DFS | `dfsKunjungan`, `dfsSemuaJalur`, `hitungJarakJalur` | Mencari jalur alternatif & cek konektivitas |
| Menu | `tampilkanPeta`, `menuCariEvakuasi`, `menuJalurAlternatif`, `menuBlokirJalur`, `menuCekKonektivitas` | Interaksi pengguna |
| Kendali | `main` | Loop menu utama |

## 6. Alur program dari awal sampai keluar

```
main()
 ├── buatPetaDesa()           isi graf 15 titik
 ├── tampilkan sambutan
 └── loop:
      ├── tampilkanMenu()
      ├── baca pilihan
      ├── 1 -> tampilkanPeta()
      ├── 2 -> menuCariEvakuasi()     -> cariEvakuasiTercepat() -> jalankanBfs()
      ├── 3 -> menuJalurAlternatif()  -> dfsSemuaJalur()
      ├── 4 -> menuBlokirJalur()      -> ubahStatusBlokir()
      ├── 5 -> menuCekKonektivitas()  -> dfsKunjungan()
      └── 0 -> keluar
```

### Langkah detail menu 2 (BFS)

1. Program minta kode lokasi awal, contoh `RT04`.
2. `cariIndex` mengubah kode menjadi nomor indeks titik.
3. `cariEvakuasiTercepat` menjalankan BFS dari **setiap** titik kumpul
   (`TK-LAPANGAN` dan `TK-POSKO`).
4. Setiap BFS menghasilkan jumlah langkah dan jarak meter ke semua titik.
5. Program memilih titik kumpul dengan **langkah paling sedikit**. Kalau sama,
   pilih yang **jarak meternya lebih kecil**.
6. Jalur disusun dari `parent` sampai titik kumpul, lalu dicetak ke layar.

### Langkah detail menu 3 (DFS)

1. Program menjalankan BFS dulu untuk menentukan titik kumpul terbaik.
2. `dfsSemuaJalur` menelusuri semua jalur sederhana dari lokasi awal ke titik
   kumpul itu.
3. Setiap kali mencapai tujuan, jalur dicatat lalu program **mundur**
   (backtracking) mencari kemungkinan lewat gang lain.
4. Dibatasi maksimal 8 jalur agar tampilan tetap ringkas.

### Langkah detail menu 4 (blokir)

1. Program minta dua kode lokasi, contoh `GG-BAMBU` dan `SP-SELATAN`.
2. `ubahStatusBlokir` mengubah `terblokir` menjadi `true` di **kedua arah**.
3. BFS dan DFS otomatis melewati jalur tersebut pada pencarian berikutnya.
4. Memilih menu 4 lagi untuk pasangan yang sama akan membuka jalur kembali.

### Langkah detail menu 5 (konektivitas)

1. Untuk setiap titik kumpul, jalankan `dfsKunjungan`.
2. Gabungkan hasilnya: titik yang bisa dicapai dari salah satu titik kumpul
   dianggap aman.
3. Semua area `Pemukiman` yang tidak tercapai dicetak dengan label `[BAHAYA]`.

## 7. BFS: mencari jalur evakuasi tercepat

### 7.1 Konsep

BFS = **Breadth-First Search** = pencarian melebar.

Bayangkan air mengalir di persimpangan gang. Air menyebar dulu ke semua gang
terdekat (1 langkah), baru ke gang berikutnya (2 langkah), dan seterusnya.
Karena itu, titik yang pertama kali ditemukan pasti lewat jalur dengan jumlah
langkah paling sedikit.

Alat bantunya `queue` (antrian). Aturannya FIFO: yang masuk dulu, keluar dulu.

### 7.2 Kode aslinya

```cpp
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
```

Angka `-1` artinya belum dikunjungi (atau belum punya `parent`).

### 7.3 Contoh perhitungan dari RT04

Ketika mencari evakuasi dari `RT04`:

- Dari `TK-POSKO`:
  - `RT04 -> GG-BAMBU -> SP-SELATAN -> TK-POSKO`: **3 langkah**, total 60 + 70 + 110 = **240 m**.
  - `RT04 -> GG-SAWO -> SP-SELATAN -> TK-POSKO`: **3 langkah**, total 50 + 85 + 110 = **245 m**.
- Dari `TK-LAPANGAN`:
  - `RT04 -> GG-BAMBU -> GG-KENANGA -> SP-UTARA -> TK-LAPANGAN`: **4 langkah**, total 310 m.

Karena jumlah langkah sama-sama 3 menuju `TK-POSKO`, program memilih yang
jaraknya lebih pendek, yaitu lewat `GG-BAMBU` (**240 m**).

## 8. DFS: melihat semua jalur alternatif

### 8.1 Konsep

DFS = **Depth-First Search** = pencarian mendalam.

Bayangkan kamu berjalan masuk ke satu gang dan terus maju sampai buntu atau
sampai tujuan, lalu mundur ke persimpangan terakhir untuk mencoba gang lain.
Itulah DFS: **maju sedalam mungkin, lalu mundur (backtracking)**.

Di kode, DFS memakai rekursi.

### 8.2 Kode aslinya

```cpp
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
```

Variabel `sedangLewat` mencegah rute berputar-putar di gang yang sama. Baris
`jalurSekarang.pop_back()` dan `sedangLewat[u] = false` adalah inti
**backtracking** agar titik tersebut bisa dipakai lagi di cabang jalur lain.

## 9. BFS dan DFS dibandingkan

| Aspek | BFS | DFS |
|-------|-----|-----|
| Cara jalan | Melebar per lapisan | Menyelam ke satu cabang |
| Alat bantu | Queue (FIFO) | Rekursi / stack (LIFO) |
| Ditemukan pertama | Jalur dengan langkah paling sedikit | Tergantung urutan tetangga |
| Dipakai di program | Rute evakuasi tercepat | Semua jalur alternatif, cek konektivitas |
| Kekurangan | Memori queue bisa besar | Tidak menjamin jalur terpendek |

## 10. Skenario demo presentasi (sekitar 5 menit)

**Pembuka (30 detik).**

> "Program ini mencari jalur evakuasi warga desa saat terjadi bencana. Peta
> desa dimodelkan sebagai graph: 15 titik dan 18 gang/jalan. Titiknya berupa
> area pemukiman, gang pemukiman, simpang jalan, dan titik kumpul. Saya memakai
> BFS untuk rute tercepat dan DFS untuk jalur alternatif serta cek konektivitas."

**Demo 1 — peta desa (menu 1).**

Tunjukkan daftar lokasi (`RT01`–`RT04`, `BALAI`, `SD`, gang-gang, simpang) dan
dua titik kumpul: `TK-LAPANGAN` dan `TK-POSKO`.

**Demo 2 — evakuasi tercepat (menu 2).**

```
Pilih menu: 2
Masukkan kode lokasi awal (contoh RT04): RT04
```

Tunjukkan hasil: 3 langkah, 240 m, lewat `GG-BAMBU` dan `SP-SELATAN` menuju
`TK-POSKO`.

**Demo 3 — jalur alternatif (menu 3).**

```
Pilih menu: 3
Masukkan kode lokasi awal (contoh RT04): RT04
```

Tunjukkan berbagai jalur cadangan lewat `GG-SAWO`, `GG-MELATI`, hingga
`GG-KENANGA`.

**Demo 4 — simulasi bencana (menu 4 lalu menu 2).**

```
Pilih menu: 4
Masukkan kode lokasi A (contoh GG-MAWAR): GG-BAMBU
Masukkan kode lokasi B (contoh SP-UTARA): SP-SELATAN
Pilih menu: 2
Masukkan kode lokasi awal (contoh RT04): RT04
```

Sekarang rute otomatis berpindah lewat `GG-SAWO`: 3 langkah, 245 m.

**Demo 5 — cek konektivitas (menu 5).**

Tunjukkan semua 6 pemukiman aman. Lalu blokir `SP-UTARA -- TK-LAPANGAN` dan
`SP-SELATAN -- TK-POSKO`, jalankan menu 5 lagi, dan tunjukkan seluruh pemukiman
berlabel `[BAHAYA]`. Jangan lupa buka kembali jalurnya sebelum demo selesai.

## 11. Pertanyaan dosen yang mungkin muncul

**Kenapa BFS, bukan Dijkstra?**

BFS optimal untuk graf tanpa bobot, yaitu meminimalkan jumlah langkah/persimpangan.
Di sini jarak meter dipakai sebagai penentu saat jumlah langkahnya seri. Kalau
yang diminta murni jarak meter terkecil tanpa peduli jumlah belokan, Dijkstra
lebih tepat.

**Apa bedanya graph berarah dan tidak berarah?**

Di program ini graf tidak berarah karena gang pemukiman bisa dilewati warga
dari dua arah. Fungsi `tambahJalur` menambahkan sisi ke kedua titik.

**Kenapa kode dibuat prosedural dengan `struct` dan `vector`?**

Agar struktur graf (adjacency list) lebih transparan dan mudah dipelajari:
mahasiswa bisa langsung melihat `g.titik` dan `g.adj` tanpa terhalang sintaks
OOP yang kompleks.

**Bagaimana blokir bekerja?**

Setiap `Jalur` memiliki `bool terblokir`. `ubahStatusBlokir` mengubah nilainya
di kedua arah. BFS dan DFS melewati sisi yang `terblokir == true`.

**Kenapa DFS jalur alternatif dibatasi 8?**

Jumlah jalur sederhana pada graf yang punya banyak persimpangan gang bisa
tumbuh eksponensial. Batas 8 menjaga program tetap cepat dan keluaran mudah
dibaca.
