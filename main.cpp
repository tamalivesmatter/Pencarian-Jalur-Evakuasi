// Sistem Pencarian Jalur Evakuasi Bencana
// Struktur data Graph (adjacency list) + kombinasi algoritma BFS dan DFS
//
// BFS : mencari jalur evakuasi tercepat (langkah paling sedikit, lalu meter terkecil)
// DFS : mendata semua jalur alternatif dan memeriksa konektivitas evakuasi
//
// Build : make
// Run   : ./evakuasi

#include <algorithm>
#include <climits>
#include <cctype>
#include <iomanip>
#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

namespace {

// ---------------------------------------------------------------- utilitas

string toKey(const string& s) {
    string k = s;
    transform(k.begin(), k.end(), k.begin(),
              [](unsigned char c) { return static_cast<char>(toupper(c)); });
    return k;
}

string trim(const string& s) {
    const size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    const size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

string fit(const string& s, size_t width) {
    if (s.size() <= width) return s;
    if (width <= 3) return s.substr(0, width);
    return s.substr(0, width - 3) + "...";
}

bool readLine(const string& prompt, string& out) {
    cout << prompt << flush;
    if (!getline(cin, out)) return false;
    out = trim(out);
    return true;
}

// ---------------------------------------------------------------- graph

struct Node {
    string code;    // kode unik, contoh "R101", "TK-U"
    string name;
    string type;    // "Ruang", "Koridor", "Tangga", "Pintu", "TitikKumpul"
    int floor = 0;  // 0 untuk tangga / area luar
};

struct Edge {
    int to;
    int meters;
    bool blocked = false;  // jalur terblokir bencana
};

class EvacGraph {
public:
    int addNode(const Node& n) {
        const string key = toKey(n.code);
        const auto it = index_.find(key);
        if (it != index_.end()) return it->second;

        const int id = static_cast<int>(nodes_.size());
        nodes_.push_back(n);
        adj_.push_back({});
        index_[key] = id;
        return id;
    }

    // Jalur evakuasi selalu dua arah.
    void addEdge(const string& a, const string& b, int meters) {
        const int ia = indexOf(a);
        const int ib = indexOf(b);
        if (ia < 0 || ib < 0 || ia == ib || meters <= 0) return;
        adj_[ia].push_back({ib, meters, false});
        adj_[ib].push_back({ia, meters, false});
    }

    int indexOf(const string& code) const {
        const auto it = index_.find(toKey(code));
        return it == index_.end() ? -1 : it->second;
    }

    int size() const { return static_cast<int>(nodes_.size()); }
    const Node& at(int id) const { return nodes_[id]; }
    const vector<Edge>& neighbors(int id) const { return adj_[id]; }

    int edgeCount() const {
        int total = 0;
        for (const auto& list : adj_) total += static_cast<int>(list.size());
        return total / 2;
    }

    int directDistance(int a, int b) const {
        for (const Edge& e : adj_[a])
            if (e.to == b) return e.meters;
        return -1;
    }

    bool isBlocked(int a, int b) const {
        for (const Edge& e : adj_[a])
            if (e.to == b) return e.blocked;
        return false;
    }

    // Blokir / buka jalur dua arah. Mengembalikan false bila jalur tidak ada.
    bool setBlocked(const string& a, const string& b, bool blocked) {
        const int ia = indexOf(a);
        const int ib = indexOf(b);
        if (ia < 0 || ib < 0 || directDistance(ia, ib) < 0) return false;
        for (Edge& e : adj_[ia])
            if (e.to == ib) e.blocked = blocked;
        for (Edge& e : adj_[ib])
            if (e.to == ia) e.blocked = blocked;
        return true;
    }

    // ------------------------------------------------------------ BFS

    struct Bfs {
        vector<int> parent;
        vector<int> hops;
        vector<int> meters;
    };

    // BFS dari satu sumber, melewati jalur yang terblokir.
    Bfs bfs(int start) const {
        Bfs r;
        r.parent.assign(size(), -1);
        r.hops.assign(size(), -1);
        r.meters.assign(size(), -1);
        if (start < 0 || start >= size()) return r;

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

    // Jalur dari node menuju akar pohon BFS (dipakai: ruang -> titik kumpul).
    vector<int> pathToRoot(int node, const Bfs& r) const {
        vector<int> p;
        if (node < 0 || node >= size() || r.hops[node] < 0) return p;
        for (int cur = node; cur != -1; cur = r.parent[cur]) p.push_back(cur);
        return p;
    }

    // ------------------------------------------------------------ DFS

    vector<bool> dfsReachable(int start) const {
        vector<bool> seen(size(), false);
        if (start >= 0 && start < size()) dfsVisit(start, seen);
        return seen;
    }

    // Semua jalur sederhana start -> goal memakai backtracking DFS.
    // Dibatasi maxPaths supaya tidak meledak di graph besar.
    vector<vector<int>> dfsAllPaths(int start, int goal, int maxPaths) const {
        vector<vector<int>> all;
        if (start < 0 || goal < 0 || start >= size() || goal >= size()) return all;
        vector<int> current;
        vector<bool> onPath(size(), false);
        dfsCollect(start, goal, maxPaths, onPath, current, all);
        return all;
    }

    int pathMeters(const vector<int>& path) const {
        int total = 0;
        for (size_t i = 0; i + 1 < path.size(); ++i) {
            const int d = directDistance(path[i], path[i + 1]);
            if (d < 0) return -1;
            total += d;
        }
        return total;
    }

private:
    void dfsVisit(int u, vector<bool>& seen) const {
        seen[u] = true;
        for (const Edge& e : adj_[u])
            if (!e.blocked && !seen[e.to]) dfsVisit(e.to, seen);
    }

    void dfsCollect(int u, int goal, int maxPaths, vector<bool>& onPath,
                    vector<int>& current, vector<vector<int>>& all) const {
        if (static_cast<int>(all.size()) >= maxPaths) return;

        current.push_back(u);
        onPath[u] = true;

        if (u == goal) {
            all.push_back(current);
        } else {
            for (const Edge& e : adj_[u]) {
                if (e.blocked || onPath[e.to]) continue;
                dfsCollect(e.to, goal, maxPaths, onPath, current, all);
                if (static_cast<int>(all.size()) >= maxPaths) break;
            }
        }

        current.pop_back();
        onPath[u] = false;
    }

    vector<Node> nodes_;
    vector<vector<Edge>> adj_;
    unordered_map<string, int> index_;
};

// ---------------------------------------------------------------- data gedung

EvacGraph buildBuilding() {
    EvacGraph g;

    // Ruang, koridor, tangga, pintu keluar, dan titik kumpul.
    g.addNode({"R101", "Ruang Kuliah 101", "Ruang", 1});
    g.addNode({"R102", "Ruang Kuliah 102", "Ruang", 1});
    g.addNode({"R201", "Ruang Kuliah 201", "Ruang", 2});
    g.addNode({"R202", "Ruang Kuliah 202", "Ruang", 2});
    g.addNode({"R301", "Ruang Kuliah 301", "Ruang", 3});
    g.addNode({"LAB301", "Lab Komputer 301", "Ruang", 3});

    g.addNode({"KOR1A", "Koridor Lantai 1 Sayap A", "Koridor", 1});
    g.addNode({"KOR1B", "Koridor Lantai 1 Sayap B", "Koridor", 1});
    g.addNode({"KOR2A", "Koridor Lantai 2 Sayap A", "Koridor", 2});
    g.addNode({"KOR2B", "Koridor Lantai 2 Sayap B", "Koridor", 2});
    g.addNode({"KOR3A", "Koridor Lantai 3 Sayap A", "Koridor", 3});

    g.addNode({"TG-UTAMA", "Tangga Utama", "Tangga", 0});
    g.addNode({"TG-DARURAT", "Tangga Darurat", "Tangga", 0});

    g.addNode({"EXIT-U", "Pintu Keluar Utara", "Pintu", 1});
    g.addNode({"EXIT-S", "Pintu Keluar Selatan", "Pintu", 1});

    g.addNode({"TK-U", "Titik Kumpul Lapangan Utara", "TitikKumpul", 0});
    g.addNode({"TK-S", "Titik Kumpul Parkir Selatan", "TitikKumpul", 0});

    // Jarak dalam meter mengikuti denah gedung.
    g.addEdge("R101", "KOR1A", 8);
    g.addEdge("R102", "KOR1B", 8);
    g.addEdge("KOR1A", "KOR1B", 15);
    g.addEdge("KOR1A", "EXIT-U", 10);
    g.addEdge("KOR1B", "EXIT-S", 12);
    g.addEdge("KOR1A", "TG-UTAMA", 6);
    g.addEdge("KOR1B", "TG-DARURAT", 10);
    g.addEdge("KOR2A", "TG-UTAMA", 5);
    g.addEdge("KOR2A", "TG-DARURAT", 8);
    g.addEdge("KOR2A", "KOR2B", 15);
    g.addEdge("KOR2A", "R201", 7);
    g.addEdge("KOR2B", "R202", 7);
    g.addEdge("KOR3A", "TG-UTAMA", 5);
    g.addEdge("KOR3A", "TG-DARURAT", 6);
    g.addEdge("KOR3A", "R301", 7);
    g.addEdge("KOR3A", "LAB301", 9);
    g.addEdge("EXIT-U", "TK-U", 25);
    g.addEdge("EXIT-S", "TK-S", 20);

    return g;
}

vector<int> assemblyPoints(const EvacGraph& g) {
    vector<int> list;
    for (int i = 0; i < g.size(); ++i)
        if (g.at(i).type == "TitikKumpul") list.push_back(i);
    return list;
}

vector<int> rooms(const EvacGraph& g) {
    vector<int> list;
    for (int i = 0; i < g.size(); ++i)
        if (g.at(i).type == "Ruang") list.push_back(i);
    return list;
}

// ---------------------------------------------------------------- BFS: rute tercepat

struct EvacResult {
    int exit = -1;       // titik kumpul tujuan, -1 bila tidak ada jalur
    vector<int> route;   // ruang -> ... -> titik kumpul
    int hops = 0;
    int meters = 0;
};

// BFS dari setiap titik kumpul, ambil yang langkahnya paling sedikit.
// Bila langkahnya sama, pilih total meter terkecil.
EvacResult findEvacuation(const EvacGraph& g, int room) {
    EvacResult best;
    for (const int exit : assemblyPoints(g)) {
        const EvacGraph::Bfs r = g.bfs(exit);
        if (r.hops[room] < 0) continue;

        const vector<int> route = g.pathToRoot(room, r);
        const int meters = g.pathMeters(route);
        if (meters < 0) continue;

        if (best.exit < 0 || r.hops[room] < best.hops ||
            (r.hops[room] == best.hops && meters < best.meters)) {
            best.exit = exit;
            best.route = route;
            best.hops = r.hops[room];
            best.meters = meters;
        }
    }
    return best;
}

// ---------------------------------------------------------------- tampilan

void printMenu(const EvacGraph& g) {
    cout << "\n+---------------------------------------------+\n"
         << "| JALUR EVAKUASI BENCANA (GRAPH + BFS + DFS)  |\n"
         << "+---------------------------------------------+\n";
    cout << " Lokasi: " << g.size() << " titik | Jalur: " << g.edgeCount() << " sisi\n"
         << " 1. Tampilkan denah (lokasi & jalur)\n"
         << " 2. Cari jalur evakuasi tercepat (BFS)\n"
         << " 3. Lihat semua jalur alternatif (DFS)\n"
         << " 4. Blokir / buka jalur (simulasi bencana)\n"
         << " 5. Cek konektivitas evakuasi seluruh gedung (DFS)\n"
         << " 0. Keluar\n";
}

void printGraph(const EvacGraph& g) {
    cout << "\n== LOKASI ==\n";
    cout << left << setw(12) << "KODE" << setw(30) << "NAMA" << setw(13) << "TIPE"
         << setw(3) << "LT" << "\n";
    cout << string(58, '-') << "\n";
    for (int i = 0; i < g.size(); ++i) {
        const Node& n = g.at(i);
        cout << left << setw(12) << n.code << setw(30) << fit(n.name, 28) << setw(13)
             << n.type << setw(3) << (n.floor > 0 ? to_string(n.floor) : "-") << "\n";
    }

    cout << "\n== JALUR (" << g.edgeCount() << ") ==\n";
    for (int i = 0; i < g.size(); ++i) {
        for (const Edge& e : g.neighbors(i)) {
            if (e.to < i) continue;  // cetak satu arah saja
            cout << " - " << left << setw(11) << g.at(i).code << " -- " << setw(11)
                 << g.at(e.to).code << right << setw(4) << e.meters << " m"
                 << (e.blocked ? "   [TERBLOKIR]" : "") << "\n";
        }
    }
}

void printRoute(const EvacGraph& g, const EvacResult& r) {
    if (r.exit < 0) {
        cout << "Tidak ada jalur evakuasi yang tersedia. Cari jalur lain atau hubungi petugas.\n";
        return;
    }

    cout << "\nJalur evakuasi tercepat (BFS):\n";
    for (size_t i = 0; i < r.route.size(); ++i) {
        const Node& n = g.at(r.route[i]);
        cout << " " << (i + 1) << ". [" << n.code << "] " << n.name;
        if (n.floor > 0) cout << " (lantai " << n.floor << ")";
        cout << "\n";
        if (i + 1 < r.route.size())
            cout << "      | lewat jalur, " << g.directDistance(r.route[i], r.route[i + 1])
                 << " m\n";
    }
    cout << "\nTujuan : " << g.at(r.exit).name << "\n"
         << "Langkah: " << r.hops << " | Total: " << r.meters << " m\n";
}

// ---------------------------------------------------------------- alur menu

bool checkCode(const EvacGraph& g, const string& code, int& id) {
    id = g.indexOf(code);
    if (id < 0) {
        cout << "Lokasi tidak dikenal: " << code << ". Lihat menu 1 untuk daftar kode.\n";
        return false;
    }
    return true;
}

void evacuationFlow(const EvacGraph& g) {
    string code;
    if (!readLine("\nKode ruang / lokasi awal evakuasi (contoh R301): ", code)) return;

    int room = -1;
    if (!checkCode(g, code, room)) return;

    if (g.at(room).type == "TitikKumpul" || g.at(room).type == "Pintu") {
        cout << g.at(room).name << " sudah termasuk area aman.\n";
        return;
    }

    printRoute(g, findEvacuation(g, room));
}

void alternativeFlow(const EvacGraph& g) {
    string code;
    if (!readLine("\nKode ruang awal (contoh LAB301): ", code)) return;

    int room = -1;
    if (!checkCode(g, code, room)) return;

    const EvacResult best = findEvacuation(g, room);
    if (best.exit < 0) {
        cout << "Tidak ada titik kumpul yang bisa dicapai dari " << g.at(room).code << ".\n";
        return;
    }

    const string exitCode = g.at(best.exit).code;
    const vector<vector<int>> routes = g.dfsAllPaths(room, best.exit, 8);

    cout << "\nJalur alternatif yang ditemukan DFS menuju " << g.at(best.exit).name << ":\n";
    for (size_t i = 0; i < routes.size(); ++i) {
        const vector<int>& p = routes[i];
        cout << " " << (i + 1) << ". ";
        for (size_t j = 0; j < p.size(); ++j) {
            if (j > 0) cout << " -> ";
            cout << g.at(p[j]).code;
        }
        cout << "  (" << g.pathMeters(p) << " m)\n";
    }

    cout << "\nBFS memilih jalur terpendek (" << best.hops << " langkah, " << best.meters
         << " m). DFS memetakan semua kemungkinan sebagai jalur cadangan.\n";
    cout << "Jalur terdaftar: " << routes.size();
    if (routes.size() == 8) cout << " (dibatasi 8 jalur pertama)";
    cout << "\n";
}

void toggleFlow(EvacGraph& g) {
    string a;
    string b;
    if (!readLine("\nKode lokasi A (contoh KOR1A): ", a)) return;
    if (!readLine("Kode lokasi B (contoh EXIT-U): ", b)) return;

    const int ia = g.indexOf(a);
    const int ib = g.indexOf(b);
    if (ia < 0 || ib < 0) {
        cout << "Kode lokasi tidak dikenal. Lihat menu 1.\n";
        return;
    }
    if (g.directDistance(ia, ib) < 0) {
        cout << "Tidak ada jalur langsung antara " << g.at(ia).code << " dan "
             << g.at(ib).code << ".\n";
        return;
    }

    const bool wasBlocked = g.isBlocked(ia, ib);
    g.setBlocked(a, b, !wasBlocked);
    cout << "Jalur " << g.at(ia).code << " -- " << g.at(ib).code << " sekarang "
         << (!wasBlocked ? "TERBLOKIR" : "TERBUKA") << ".\n";

    // Jalur yang baru dibuka/diblokir memengaruhi evakuasi ruang sekitarnya.
    if (!wasBlocked)
        cout << "Jalankan menu 2 untuk melihat rute evakuasi pengganti.\n";
}

void connectivityFlow(const EvacGraph& g) {
    const vector<int> exits = assemblyPoints(g);
    if (exits.empty()) {
        cout << "Gedung tidak memiliki titik kumpul.\n";
        return;
    }

    // DFS dari semua titik kumpul digabung: titik yang tercapai berarti aman.
    vector<bool> reachable(g.size(), false);
    int reachableRooms = 0;
    int totalRooms = 0;
    const vector<int> allRooms = rooms(g);

    for (const int exit : exits) {
        const vector<bool> fromExit = g.dfsReachable(exit);
        for (int i = 0; i < g.size(); ++i)
            if (fromExit[i]) reachable[i] = true;
    }

    cout << "\n== KONEKTIVITAS EVAKUASI (DFS) ==\n";
    cout << "Titik kumpul: ";
    for (size_t i = 0; i < exits.size(); ++i) {
        if (i > 0) cout << ", ";
        cout << g.at(exits[i]).code;
    }
    cout << "\n\n";

    for (const int id : allRooms) {
        ++totalRooms;
        if (reachable[id]) {
            ++reachableRooms;
        } else {
            cout << "  [BAHAYA] " << g.at(id).code << " - " << g.at(id).name
                 << " tidak punya jalur ke titik kumpul!\n";
        }
    }

    if (reachableRooms == totalRooms)
        cout << "Semua " << totalRooms << " ruang aman: setiap ruang terhubung ke titik kumpul.\n";
    else
        cout << reachableRooms << " dari " << totalRooms
             << " ruang aman. Periksa jalur yang terblokir.\n";
}

}  // namespace

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    EvacGraph g = buildBuilding();

    cout << "Selamat datang di Sistem Pencarian Jalur Evakuasi Bencana.\n"
         << "Graph gedung: " << g.size() << " lokasi, " << g.edgeCount()
         << " jalur, " << assemblyPoints(g).size() << " titik kumpul.\n";

    while (true) {
        printMenu(g);

        string choice;
        if (!readLine("\nPilih menu: ", choice)) break;  // EOF / Ctrl+D

        if (choice == "0") {
            cout << "Sampai jumpa. Tetap waspada dan utamakan keselamatan.\n";
            break;
        }

        if (choice == "1")
            printGraph(g);
        else if (choice == "2")
            evacuationFlow(g);
        else if (choice == "3")
            alternativeFlow(g);
        else if (choice == "4")
            toggleFlow(g);
        else if (choice == "5")
            connectivityFlow(g);
        else
            cout << "Menu tidak dikenal. Pilih 0-5.\n";
    }

    return 0;
}
