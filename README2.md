# Panduan Belajar: Sistem Pencarian Jalur Evakuasi Bencana

Penjelasan langkah demi langkah untuk pemula: cara kerja program, alur kode,
contoh perhitungan BFS dan DFS, sampai skenario presentasi.

Referensi teknis singkat ada di [`README.md`](README.md). Dokumen ini untuk
dibaca pelan-pelan sambil membuka `main.cpp`.

Program ini mencari jalan keluar tercepat dari sebuah ruangan menuju titik
kumpul saat terjadi bencana, lalu bisa menampilkan jalur-jalur alternatif.
Semua perhitungan memakai **graph** dengan dua algoritma: **BFS** dan **DFS**.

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
 1. Tampilkan denah (lokasi & jalur)
 2. Cari jalur evakuasi tercepat (BFS)
 3. Lihat semua jalur alternatif (DFS)
 4. Blokir / buka jalur (simulasi bencana)
 5. Cek konektivitas evakuasi seluruh gedung (DFS)
 0. Keluar
```

Semua kode ada di satu file: `main.cpp`.

## 2. Gambaran singkat

Bayangkan gedung sebagai peta. Ruang, koridor, tangga, pintu keluar, dan titik
kumpul adalah **titik**. Jalur antar titik adalah **garis**. Program mencari
urutan titik dari ruangmu sampai titik kumpul.

Analogi sederhana:

- Titik = persimpangan di peta.
- Jalur = jalan yang menghubungkan persimpangan.
- Bobot = panjang jalan dalam meter.
- Blokir = jalan ditutup karena kebakaran atau reruntuhan.
- Tujuan = mencari jalan keluar dengan langkah paling sedikit.

## 3. Istilah graph yang dipakai

| Istilah | Arti di program ini | Contoh |
|---------|---------------------|--------|
| Node / titik | Satu lokasi di gedung | `R101`, `KOR1A`, `TK-U` |
| Edge / sisi | Jalur antara dua lokasi | `R101 -- KOR1A` |
| Bobot | Panjang jalur dalam meter | 8 m |
| Graph tidak berarah | Jalur bisa dilewati dua arah | `A -- B` sama dengan `B -- A` |
| Adjacency list | Daftar tetangga tiap titik | `KOR1A` bertetangga dengan `R101`, `KOR1B`, `EXIT-U`, `TG-UTAMA` |
| Terblokir | Sisi tidak boleh dilewati | simulasi bencana |
| Path | Urutan titik yang saling tersambung | `R101 -> KOR1A -> EXIT-U -> TK-U` |

Di kode, node disimpan seperti ini:

```cpp
struct Node {
    string code;    // "R101"
    string name;    // "Ruang Kuliah 101"
    string type;    // "Ruang", "Koridor", "Tangga", "Pintu", "TitikKumpul"
    int floor;      // 1, 2, 3 (0 untuk tangga / area luar)
};
```

Sisi disimpan sebagai daftar tetangga:

```cpp
struct Edge {
    int to;          // indeks titik tujuan
    int meters;      // panjang jalur
    bool blocked;    // true = jalur ditutup
};
```

Setiap titik punya `vector<Edge>`. Jadi `adj_[3]` berisi semua jalur yang
tersambung ke titik nomor 3. Cara ini disebut **adjacency list**, hemat memori
untuk graph yang jarang tersambung.

## 4. Data gedung

Gedung contoh punya **17 titik** dan **18 jalur**, dengan **2 titik kumpul**.
Data dibuat di fungsi `buildBuilding()`.

### 4.1 Daftar titik

| Kode | Nama | Tipe | Lantai |
|------|------|------|--------|
| R101 | Ruang Kuliah 101 | Ruang | 1 |
| R102 | Ruang Kuliah 102 | Ruang | 1 |
| R201 | Ruang Kuliah 201 | Ruang | 2 |
| R202 | Ruang Kuliah 202 | Ruang | 2 |
| R301 | Ruang Kuliah 301 | Ruang | 3 |
| LAB301 | Lab Komputer 301 | Ruang | 3 |
| KOR1A | Koridor Lantai 1 Sayap A | Koridor | 1 |
| KOR1B | Koridor Lantai 1 Sayap B | Koridor | 1 |
| KOR2A | Koridor Lantai 2 Sayap A | Koridor | 2 |
| KOR2B | Koridor Lantai 2 Sayap B | Koridor | 2 |
| KOR3A | Koridor Lantai 3 Sayap A | Koridor | 3 |
| TG-UTAMA | Tangga Utama | Tangga | - |
| TG-DARURAT | Tangga Darurat | Tangga | - |
| EXIT-U | Pintu Keluar Utara | Pintu | 1 |
| EXIT-S | Pintu Keluar Selatan | Pintu | 1 |
| TK-U | Titik Kumpul Lapangan Utara | TitikKumpul | - |
| TK-S | Titik Kumpul Parkir Selatan | TitikKumpul | - |

### 4.2 Daftar jalur

| Jalur | Jarak |
|-------|-------|
| R101 -- KOR1A | 8 m |
| R102 -- KOR1B | 8 m |
| KOR1A -- KOR1B | 15 m |
| KOR1A -- EXIT-U | 10 m |
| KOR1B -- EXIT-S | 12 m |
| KOR1A -- TG-UTAMA | 6 m |
| KOR1B -- TG-DARURAT | 10 m |
| KOR2A -- TG-UTAMA | 5 m |
| KOR2A -- TG-DARURAT | 8 m |
| KOR2A -- KOR2B | 15 m |
| KOR2A -- R201 | 7 m |
| KOR2B -- R202 | 7 m |
| KOR3A -- TG-UTAMA | 5 m |
| KOR3A -- TG-DARURAT | 6 m |
| KOR3A -- R301 | 7 m |
| KOR3A -- LAB301 | 9 m |
| EXIT-U -- TK-U | 25 m |
| EXIT-S -- TK-S | 20 m |

### 4.3 Bentuk denah

```
LANTAI 3   R301 ──┐
          LAB301 ─┴── KOR3A ──┬── TG-UTAMA ──┐
                              └── TG-DARURAT ┤
LANTAI 2   R201 ── KOR2A ── KOR2B ── R202     │
                     │                        │
                     ├── TG-UTAMA ────────────┤
                     └── TG-DARURAT ──────────┤
LANTAI 1   R101 ── KOR1A ── KOR1B ── R102     │
                     │         │              │
                  EXIT-U    EXIT-S            │
                     │         │              │
                   TK-U      TK-S             │
```

Tangga Utama dan Tangga Darurat adalah "lift" vertikal: keduanya tersambung ke
lantai 1, 2, dan 3.

## 5. Peta kode

Semua di `main.cpp`. Urutannya:

| Bagian | Isi | Fungsi |
|--------|-----|--------|
| Utilitas | `toKey`, `trim`, `fit`, `readLine` | Rapikan input, ubah kode jadi huruf besar, potong nama panjang |
| Graph | `struct Node`, `struct Edge`, `class EvacGraph` | Menyimpan titik, jalur, blokir |
| Data | `buildBuilding()` | Mengisi gedung contoh |
| Pencarian | `findEvacuation()` | BFS ke semua titik kumpul, pilih terbaik |
| Tampilan | `printGraph`, `printRoute` | Cetak denah dan rute |
| Menu | `evacuationFlow`, `alternativeFlow`, `toggleFlow`, `connectivityFlow` | Aksi tiap menu |
| Kendali | `main()` | Loop menu |

Fungsi penting di `EvacGraph`:

| Fungsi | Tugas |
|--------|-------|
| `addNode` | Tambah titik baru |
| `addEdge` | Tambah jalur dua arah |
| `indexOf` | Cari nomor titik dari kode (`"R101"` -> 0) |
| `bfs` | BFS dari satu titik, hasil: induk, langkah, meter |
| `pathToRoot` | Susun jalur dari titik ke akar BFS (titik kumpul) |
| `dfsReachable` | DFS tandai titik yang bisa dicapai |
| `dfsAllPaths` | DFS catat semua jalur sederhana |
| `setBlocked` | Blokir / buka jalur dua arah |

## 6. Alur program dari awal sampai keluar

```
main()
 ├── buildBuilding()          isi graph 17 titik
 ├── tampilkan sambutan
 └── loop:
      ├── printMenu()
      ├── baca pilihan
      ├── 1 -> printGraph()
      ├── 2 -> evacuationFlow()   -> findEvacuation() -> bfs()
      ├── 3 -> alternativeFlow()  -> dfsAllPaths()
      ├── 4 -> toggleFlow()       -> setBlocked()
      ├── 5 -> connectivityFlow() -> dfsReachable()
      └── 0 -> keluar
```

### Langkah detail menu 2 (BFS)

1. Program minta kode ruang, contoh `LAB301`.
2. `indexOf` mengubah kode menjadi nomor titik.
3. `findEvacuation` menjalankan BFS dari **setiap** titik kumpul (`TK-U` dan
   `TK-S`).
4. Setiap BFS menghasilkan jarak langkah dan meter ke semua titik.
5. Program memilih titik kumpul dengan **langkah paling sedikit**. Kalau sama,
   pilih yang **meter-nya lebih kecil**.
6. `pathToRoot` menyusun jalur dari ruang menuju titik kumpul.
7. `printRoute` mencetak langkah, jarak tiap segmen, dan total.

### Langkah detail menu 3 (DFS)

1. Program menjalankan BFS dulu untuk menentukan titik kumpul terbaik.
2. `dfsAllPaths` menelusuri semua jalur sederhana dari ruang ke titik kumpul
   itu.
3. Setiap kali mencapai tujuan, jalur dicatat lalu program **mundur**
   (backtracking) mencari kemungkinan lain.
4. Maksimal 8 jalur, supaya tidak terlalu banyak.

### Langkah detail menu 4 (blokir)

1. Program minta dua kode lokasi, contoh `KOR1A` dan `EXIT-U`.
2. `setBlocked` mengubah flag `blocked` menjadi `true` di **kedua arah**.
3. BFS dan DFS otomatis melewati jalur tersebut pada pencarian berikutnya.
4. Menu 4 lagi akan membuka jalur itu kembali.

### Langkah detail menu 5 (konektivitas)

1. Untuk setiap titik kumpul, jalankan `dfsReachable`.
2. Gabungkan hasilnya: titik yang bisa dicapai dari salah satu titik kumpul
   dianggap aman.
3. Semua ruang yang tidak tercapai dicetak dengan label `[BAHAYA]`.

## 7. BFS: mencari jalur evakuasi tercepat

### 7.1 Konsep

BFS = **Breadth-First Search** = pencarian melebar.

Bayangkan air yang menetes di satu titik lantai. Air menyebar dulu ke semua
tetangga terdekat, baru ke tetangga yang lebih jauh. Karena itu, titik pertama
kali ditemukan selalu lewat jalur dengan jumlah langkah paling sedikit.

Alat bantunya **queue** (antrian). Aturannya FIFO: yang masuk dulu, keluar
dulu.

```
masuk:  [A]        keluar: A
masuk:  [B C]      keluar: B
masuk:  [C D E]    keluar: C
```

### 7.2 Pseudocode

```
BFS(start):
    siapkan parent, hops, meters, semuanya -1
    hops[start] = 0
    queue.push(start)

    selama queue tidak kosong:
        u = queue.pop()
        untuk setiap tetangga v dari u:
            jika jalur u-v terblokir: lewati
            jika v sudah dikunjungi: lewati
            hops[v]   = hops[u] + 1
            meters[v] = meters[u] + jarak(u,v)
            parent[v] = u
            queue.push(v)
```

Arti angka `-1`: belum dikunjungi. Pemeriksaan `hops[v] != -1` adalah cara
program tahu sebuah titik sudah pernah dilewati.

### 7.3 Kode aslinya

```cpp
Bfs bfs(int start) const {
    Bfs r;
    r.parent.assign(size(), -1);
    r.hops.assign(size(), -1);
    r.meters.assign(size(), -1);

    queue<int> q;
    r.hops[start] = 0;
    r.meters[start] = 0;
    q.push(start);

    while (!q.empty()) {
        const int u = q.front();
        q.pop();
        for (const Edge& e : adj_[u]) {
            if (e.blocked || r.hops[e.to] != -1) continue;
            r.hops[e.to] = r.hops[u] + 1;
            r.meters[e.to] = r.meters[u] + e.meters;
            r.parent[e.to] = u;
            q.push(e.to);
        }
    }
    return r;
}
```

### 7.4 Contoh perhitungan sungguhan

BFS dari titik kumpul `TK-U`:

| # | Keluar dari queue | Tetangga baru | Langkah, meter | Isi queue setelahnya |
|---|-------------------|---------------|----------------|----------------------|
| 1 | TK-U | EXIT-U | 1, 25 | EXIT-U |
| 2 | EXIT-U | KOR1A | 2, 35 | KOR1A |
| 3 | KOR1A | R101, KOR1B, TG-UTAMA | 3, 43 / 3, 50 / 3, 41 | R101, KOR1B, TG-UTAMA |
| 4 | R101 | (tidak ada) | - | KOR1B, TG-UTAMA |
| 5 | KOR1B | R102, EXIT-S | 4, 58 / 4, 62 | TG-UTAMA, R102, EXIT-S |
| 6 | TG-UTAMA | KOR2A, KOR3A | 4, 46 / 4, 46 | R102, EXIT-S, KOR2A, KOR3A |
| 7 | R102 | (tidak ada) | - | EXIT-S, KOR2A, KOR3A |
| 8 | EXIT-S | TK-S | 5, 82 | KOR2A, KOR3A, TK-S |
| 9 | KOR2A | TG-DARURAT, KOR2B, R201 | 5, 54 / 5, 61 / 5, 53 | KOR3A, TK-S, TG-DARURAT, KOR2B, R201 |
| 10 | KOR3A | R301, LAB301 | 5, 53 / 5, 55 | ... |

Angka meter adalah akumulasi dari `TK-U` sampai titik itu.

Untuk `LAB301`, `parent`-nya:

```
LAB301 -> KOR3A -> TG-UTAMA -> KOR1A -> EXIT-U -> TK-U
```

Jalur dibaca **mundur** dari `LAB301` mengikuti `parent` sampai tidak ada induk
lagi (`-1`). Fungsi `pathToRoot` melakukan ini:

```cpp
for (int cur = node; cur != -1; cur = r.parent[cur])
    p.push_back(cur);
```

Hasilnya sudah dalam urutan ruang ke titik kumpul, jadi tidak perlu dibalik.

Total: 5 langkah, 9 + 5 + 6 + 10 + 25 = **55 meter**.

### 7.5 Kenapa BFS dipilih untuk rute tercepat?

Karena BFS menjelajah per lapisan. Titik tujuan yang ditemukan pada lapisan
paling awal pasti lewat jalur dengan langkah paling sedikit. DFS tidak punya
jaminan itu: jalur pertama yang ditemukan bisa sangat panjang.

Kekurangannya: BFS meminimalkan **jumlah langkah**, bukan meter. Meter hanya
dipakai sebagai penentu kalau jumlah langkahnya seri. Untuk meter minimum
murni, algoritma yang tepat adalah Dijkstra.

## 8. DFS: melihat semua jalur alternatif

### 8.1 Konsep

DFS = **Depth-First Search** = pencarian mendalam.

Bayangkan kamu masuk labirin. Kamu memilih satu lorong dan terus maju sampai
buntu, lalu mundur ke persimpangan terakhir dan coba lorong lain. Itulah
DFS: **maju sedalam mungkin, lalu mundur (backtracking)**.

Di kode, DFS memakai rekursi. Rekursi memakai **call stack** bawaan program,
jadi tidak perlu `queue` seperti BFS.

### 8.2 Pseudocode pencarian semua jalur

```
DFS(u):
    tandai u ada di jalur sekarang
    masukkan u ke jalur

    jika u == tujuan:
        simpan salinan jalur
    selain itu:
        untuk setiap tetangga v dari u:
            jika v terblokir atau v sudah ada di jalur: lewati
            DFS(v)

    keluarkan u dari jalur
    hapus tanda
```

Baris "keluarkan u dari jalur" adalah inti backtracking: setelah semua
kemungkinan dari `u` dicoba, program mundur dan mencoba cabang lain.

`onPath` mencegah jalur berputar-putar (siklus), misalnya
`KOR1A -> TG-UTAMA -> KOR1A`.

### 8.3 Kode aslinya

```cpp
void dfsCollect(int u, int goal, int maxPaths, vector<bool>& onPath,
                vector<int>& current, vector<vector<int>>& all) const {
    if ((int)all.size() >= maxPaths) return;

    current.push_back(u);
    onPath[u] = true;

    if (u == goal) {
        all.push_back(current);
    } else {
        for (const Edge& e : adj_[u]) {
            if (e.blocked || onPath[e.to]) continue;
            dfsCollect(e.to, goal, maxPaths, onPath, current, all);
            if ((int)all.size() >= maxPaths) break;
        }
    }

    current.pop_back();
    onPath[u] = false;
}
```

### 8.4 Contoh hasil

Untuk `LAB301` menuju `TK-U`, DFS menemukan 4 jalur:

```
1. LAB301 -> KOR3A -> TG-UTAMA -> KOR1A -> EXIT-U -> TK-U                    (55 m)
2. LAB301 -> KOR3A -> TG-UTAMA -> KOR2A -> TG-DARURAT -> KOR1B -> KOR1A -> EXIT-U -> TK-U  (87 m)
3. LAB301 -> KOR3A -> TG-DARURAT -> KOR1B -> KOR1A -> EXIT-U -> TK-U         (75 m)
4. LAB301 -> KOR3A -> TG-DARURAT -> KOR2A -> TG-UTAMA -> KOR1A -> EXIT-U -> TK-U  (69 m)
```

Jalur 1 adalah hasil BFS: paling sedikit langkah (5) dan paling pendek (55 m).
Jalur 2, 3, dan 4 adalah cadangan. Kalau jalur 1 terblokir, petugas bisa
memakai salah satunya.

### 8.5 Konektivitas

Menu 5 memakai DFS tanpa menyimpan jalur, hanya menandai titik yang tercapai:

```cpp
void dfsVisit(int u, vector<bool>& seen) const {
    seen[u] = true;
    for (const Edge& e : adj_[u])
        if (!e.blocked && !seen[e.to]) dfsVisit(e.to, seen);
}
```

Kalau ada ruang yang tidak ditandai dari titik kumpul mana pun, ruang itu
terisolasi dan dicetak `[BAHAYA]`.

## 9. BFS dan DFS dibandingkan

| Aspek | BFS | DFS |
|-------|-----|-----|
| Cara jalan | Melebar per lapisan | Menyelam ke satu cabang |
| Alat bantu | Queue (FIFO) | Rekursi / stack (LIFO) |
| Ditemukan pertama | Jalur dengan langkah paling sedikit | Tergantung urutan tetangga |
| Dipakai di program | Rute evakuasi tercepat | Semua jalur alternatif, cek konektivitas |
| Kelebihan | Optimal untuk jumlah langkah | Cepat menemukan solusi, hemat memori pada graph dalam |
| Kekurangan | Memori queue bisa besar | Tidak menjamin jalur terpendek |

### Kenapa digabung?

BFS menjawab "jalan keluar tercepat". DFS menjawab "jalan keluar apa saja yang
tersedia". Dua pertanyaan itu penting saat bencana: jalur tercepat bisa
terblokir, jadi perlu rencana cadangan.

## 10. Kompleksitas

Dengan V = jumlah titik (17) dan E = jumlah jalur (18):

| Operasi | Kompleksitas | Alasan |
|---------|--------------|--------|
| BFS satu kali | O(V + E) | Setiap titik dan setiap sisi dicek sekali |
| Menu 2 | O(V + E) | BFS dijalankan untuk 2 titik kumpul; konstanta tidak mengubah orde |
| DFS konektivitas | O(V + E) | Sama, tiap titik dikunjungi sekali |
| DFS semua jalur | O(2^V) kasus terburuk | Banyaknya jalur bisa eksponensial, dibatasi 8 |
| Cari titik (`indexOf`) | O(1) rata-rata | Memakai `unordered_map` (tabel hash) |

## 11. Skenario demo presentasi (sekitar 5 menit)

Urutan ini sudah pasti berjalan.

**Pembuka (30 detik).**

> "Program ini mencari jalur evakuasi di gedung tiga lantai. Gedung saya
> gambarkan sebagai graph: 17 titik, 18 jalur. Titiknya berupa ruang, koridor,
> tangga, pintu keluar, dan titik kumpul. Saya memakai BFS untuk rute tercepat
> dan DFS untuk jalur alternatif."

**Demo 1 — denah (menu 1).**

Tunjukkan tabel lokasi dan jalur. Sebutkan dua titik kumpul: `TK-U` dan `TK-S`.

**Demo 2 — evakuasi tercepat (menu 2).**

```
Pilih menu: 2
Kode ruang: LAB301
```

Tunjukkan hasil 5 langkah, 55 m, lewat `TG-UTAMA` dan `EXIT-U`. Jelaskan BFS
memilih ini karena jumlah langkah paling sedikit.

**Demo 3 — jalur alternatif (menu 3).**

```
Pilih menu: 3
Kode ruang awal: LAB301
```

Tunjukkan 4 jalur. Jelaskan DFS menyusun cadangan, dan jalur 1 adalah yang
dipilih BFS.

**Demo 4 — simulasi bencana (menu 4 lalu menu 2).**

```
Pilih menu: 4
Kode lokasi A: KOR1A
Kode lokasi B: EXIT-U
Pilih menu: 2
Kode ruang: R101
```

Sekarang `R101` tidak bisa lewat pintu utara, jadi rute pindah ke `EXIT-S`:
4 langkah, 55 m. Jelaskan flag `blocked` membuat BFS melewati jalur itu.

**Demo 5 — cek konektivitas (menu 5).**

Tunjukkan semua ruang aman. Lalu blokir `KOR1B -- EXIT-S` juga, jalankan menu 5
lagi, dan tunjukkan 6 ruang berlabel `[BAHAYA]`. Jangan lupa buka kembali
jalurnya sebelum presentasi selesai.

**Penutup (20 detik).**

> "BFS menjamin rute tercepat, DFS memberi jalur cadangan dan mendeteksi ruang
> terisolasi. Kombinasi keduanya membuat sistem tidak hanya memberi satu jalan,
> tapi juga alternatif saat jalur utama terblokir."

## 12. Pertanyaan dosen yang mungkin muncul

**Kenapa BFS, bukan Dijkstra?**

BFS optimal untuk graph tanpa bobot, yaitu meminimalkan jumlah langkah. Di sini
meter hanya dipakai sebagai penentu saat langkahnya seri. Kalau yang diminta
meter minimum murni, Dijkstra lebih tepat karena memakai priority queue.

**Apa bedanya graph berarah dan tidak berarah?**

Di program ini graph tidak berarah karena koridor bisa dilewati dua arah.
`addEdge` menambahkan sisi ke kedua titik.

**Bagaimana jalur bisa terbentuk dari `parent`?**

Saat BFS pertama kali menemukan titik, program mencatat dari mana titik itu
ditemukan. Hasilnya pohon BFS: tiap titik punya satu induk. Jalur dibentuk
dengan mengikuti induk dari tujuan sampai akar, yaitu titik kumpul.

**Kenapa pakai `-1` sebagai penanda?**

Karena nomor titik selalu 0 atau lebih. `-1` berarti "tidak ada", dipakai untuk
"belum dikunjungi" dan "tidak punya induk".

**Bagaimana blokir bekerja?**

Tiap sisi punya `bool blocked`. `setBlocked` mengubahnya di kedua arah. BFS dan
DFS melewati sisi yang `blocked`.

**Apa yang terjadi kalau semua jalur terblokir?**

`findEvacuation` tidak menemukan titik kumpul, hasilnya `exit = -1`, dan
program mencetak pesan bahwa tidak ada jalur evakuasi.

**Kenapa DFS dibatasi 8 jalur?**

Jumlah jalur sederhana bisa tumbuh eksponensial. Batas 8 menjaga program tetap
cepat dan hasil tetap mudah dibaca.

**Apa itu adjacency list?**

Array of vector. Tiap titik menyimpan daftar tetangganya. Ukuran totalnya
O(V + E), lebih hemat daripada matriks O(V²) untuk graph jarang.

## 13. Batasan program

- BFS mengoptimalkan jumlah langkah, bukan meter.
- Data gedung statis di dalam kode; belum membaca file atau database.
- Belum ada bobot dinamis seperti tingkat bahaya atau kepadatan orang.
- Blokir hanya per jalur, belum per ruangan.
- Jalur alternatif dibatasi 8 agar keluaran tetap ringkas.

## 14. Ringkasan satu menit

1. Gedung dimodelkan sebagai graph 17 titik dan 18 jalur.
2. BFS dari tiap titik kumpul menghasilkan jarak langkah dan meter ke semua
   titik.
3. Titik kumpul terbaik dipilih: langkah paling sedikit, lalu meter terkecil.
4. `parent` dari BFS menyusun jalur ruang menuju titik kumpul.
5. DFS mendaftar semua jalur alternatif dan memeriksa ruang terisolasi.
6. Jalur bisa diblokir untuk simulasi bencana, lalu rute dihitung ulang.
