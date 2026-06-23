/*
 * ============================================================
 *  SMART QUEUE KANTIN KAMPUS
 *  Mata Kuliah  : Struktur Data
 *  Dosen        : Popon Dauni, S.T., M.Kom.
 *  Universitas  : Kebangsaan Republik Indonesia
 * ============================================================
 *
 *  Struktur Data yang Diimplementasikan:
 *    1. Queue (Circular Array)    – Antrian pembeli
 *    2. Stack                     – Riwayat transaksi (undo)
 *    3. Linked List (Singly)      – Daftar menu makanan
 *    4. Sorting (Bubble Sort)     – Urutkan antrian berdasarkan nomor
 *    5. Searching (Linear Search) – Cari pembeli berdasarkan nama
 *    6. Array (Static)            – Rekap pesanan harian
 *    7. Tree (Binary Search Tree) – Pencarian cepat by nomor antrian
 *    8. Graph (Adjacency List)    – Peta jalur antar meja kantin
 * ============================================================
 */

#include <iostream>
#include <string>
#include <iomanip>
#include <ctime>
using namespace std;

// ---------------------------------------------
//  KONSTANTA & TIPE DATA
// ---------------------------------------------
const int MAX_QUEUE  = 20;
const int MAX_STACK  = 50;

// ---------------------------------------------
//  STRUCT: DATA PEMBELI
// ---------------------------------------------
struct Pembeli {
    int    nomorAntrian;
    string nama;
    string pesanan;
    float  totalHarga;
    string waktuMasuk;
    bool   sudahDilayani;

    Pembeli() : nomorAntrian(0), totalHarga(0), sudahDilayani(false) {}
};

// ---------------------------------------------
//  STRUCT: NODE LINKED LIST (Menu)
// ---------------------------------------------
struct NodeMenu {
    int       kodeMenu;
    string    namaMenu;
    float     harga;
    int       stok;
    NodeMenu* next;

    NodeMenu(int k, string n, float h, int s)
        : kodeMenu(k), namaMenu(n), harga(h), stok(s), next(nullptr) {}
};

// ---------------------------------------------
//  LINKED LIST – DAFTAR MENU
// ---------------------------------------------
class LinkedListMenu {
private:
    NodeMenu* head;
    int       jumlahMenu;

public:
    LinkedListMenu() : head(nullptr), jumlahMenu(0) {}

    void tambahMenu(int kode, string nama, float harga, int stok) {
        NodeMenu* baru = new NodeMenu(kode, nama, harga, stok);
        if (head == nullptr) {
            head = baru;
        } else {
            NodeMenu* curr = head;
            while (curr->next != nullptr) curr = curr->next;
            curr->next = baru;
        }
        jumlahMenu++;
    }

    void tampilkanMenu() const {
        if (head == nullptr) {
            cout << "  [Menu kosong]\n";
            return;
        }
        cout << "  " << string(52, '-') << "\n";
        cout << "  " << left << setw(6)  << "Kode"
                     << setw(22) << "Nama Menu"
                     << setw(12) << "Harga"
                     << "Stok\n";
        cout << "  " << string(52, '-') << "\n";
        NodeMenu* curr = head;
        while (curr != nullptr) {
            cout << "  " << setw(6)  << curr->kodeMenu
                         << setw(22) << curr->namaMenu
                         << "Rp " << setw(9) << fixed << setprecision(0)
                         << curr->harga
                         << curr->stok << "\n";
            curr = curr->next;
        }
        cout << "  " << string(52, '-') << "\n";
    }

    NodeMenu* cariMenu(int kode) const {
        NodeMenu* curr = head;
        while (curr != nullptr) {
            if (curr->kodeMenu == kode) return curr;
            curr = curr->next;
        }
        return nullptr;
    }

    bool kurangiStok(int kode) {
        NodeMenu* m = cariMenu(kode);
        if (m && m->stok > 0) { m->stok--; return true; }
        return false;
    }

    ~LinkedListMenu() {
        NodeMenu* curr = head;
        while (curr) { NodeMenu* tmp = curr->next; delete curr; curr = tmp; }
    }
};

// ---------------------------------------------
//  QUEUE – ANTRIAN PEMBELI (Circular Array)
// ---------------------------------------------
class QueueAntrian {
private:
    Pembeli data[MAX_QUEUE];
    int     front, rear, size;
    int     nomorUrut;

public:
    QueueAntrian() : front(0), rear(-1), size(0), nomorUrut(1) {}

    bool isEmpty() const { return size == 0; }
    bool isFull()  const { return size == MAX_QUEUE; }
    int  getSize() const { return size; }
    int  getNomorUrut() const { return nomorUrut; }

    bool enqueue(Pembeli& p) {
        if (isFull()) return false;
        p.nomorAntrian = nomorUrut++;
        rear = (rear + 1) % MAX_QUEUE;
        data[rear] = p;
        size++;
        return true;
    }

    bool dequeue(Pembeli& p) {
        if (isEmpty()) return false;
        p = data[front];
        front = (front + 1) % MAX_QUEUE;
        size--;
        return true;
    }

    Pembeli peek() const { return data[front]; }

    void tampilkan() const {
        if (isEmpty()) { cout << "  Antrian kosong.\n"; return; }
        cout << "  " << string(60, '-') << "\n";
        cout << "  " << left << setw(6)  << "No"
                     << setw(18) << "Nama"
                     << setw(22) << "Pesanan"
                     << "Total\n";
        cout << "  " << string(60, '-') << "\n";
        for (int i = 0; i < size; i++) {
            int idx = (front + i) % MAX_QUEUE;
            cout << "  " << setw(6)  << data[idx].nomorAntrian
                         << setw(18) << data[idx].nama
                         << setw(22) << data[idx].pesanan
                         << "Rp " << fixed << setprecision(0)
                         << data[idx].totalHarga << "\n";
        }
        cout << "  " << string(60, '-') << "\n";
    }

    void bubbleSort() {
        Pembeli temp[MAX_QUEUE];
        for (int i = 0; i < size; i++)
            temp[i] = data[(front + i) % MAX_QUEUE];
        for (int i = 0; i < size - 1; i++)
            for (int j = 0; j < size - i - 1; j++)
                if (temp[j].nomorAntrian > temp[j+1].nomorAntrian) {
                    Pembeli sw = temp[j]; temp[j] = temp[j+1]; temp[j+1] = sw;
                }
        front = 0; rear = size - 1;
        for (int i = 0; i < size; i++) data[i] = temp[i];
    }

    int cariPembeli(const string& nama) const {
        for (int i = 0; i < size; i++) {
            int idx = (front + i) % MAX_QUEUE;
            if (data[idx].nama == nama) return data[idx].nomorAntrian;
        }
        return -1;
    }
};

// ---------------------------------------------
//  STACK – RIWAYAT TRANSAKSI
// ---------------------------------------------
class StackRiwayat {
private:
    Pembeli data[MAX_STACK];
    int     top;

public:
    StackRiwayat() : top(-1) {}

    bool isEmpty() const { return top == -1; }
    bool isFull()  const { return top == MAX_STACK - 1; }

    void push(const Pembeli& p) { if (!isFull()) data[++top] = p; }

    bool pop(Pembeli& p) {
        if (isEmpty()) return false;
        p = data[top--]; return true;
    }

    void tampilkan() const {
        if (isEmpty()) { cout << "  Riwayat kosong.\n"; return; }
        cout << "  " << string(55, '-') << "\n";
        cout << "  " << left << setw(6) << "No"
                     << setw(18) << "Nama"
                     << setw(22) << "Pesanan"
                     << "Total\n";
        cout << "  " << string(55, '-') << "\n";
        for (int i = top; i >= 0; i--) {
            cout << "  " << setw(6)  << data[i].nomorAntrian
                         << setw(18) << data[i].nama
                         << setw(22) << data[i].pesanan
                         << "Rp " << fixed << setprecision(0)
                         << data[i].totalHarga << "\n";
        }
        cout << "  " << string(55, '-') << "\n";
    }

    int jumlah() const { return top + 1; }
};

// ---------------------------------------------
//  ARRAY – REKAP PESANAN HARIAN (Static Array)
//  Otomatis menyimpan transaksi saat case 2
// ---------------------------------------------
const int MAX_PESANAN = 100;

class ArrayPesananHarian {
private:
    Pembeli data[MAX_PESANAN];
    int     jumlah;

public:
    ArrayPesananHarian() : jumlah(0) {}

    void tambah(const Pembeli& p) {
        if (jumlah < MAX_PESANAN) data[jumlah++] = p;
    }

    float totalPendapatan() const {
        float total = 0;
        for (int i = 0; i < jumlah; i++) total += data[i].totalHarga;
        return total;
    }

    int getJumlah() const { return jumlah; }
};

// ---------------------------------------------
//  TREE – BINARY SEARCH TREE
//  Auto-insert saat case 1, pencarian di case 6
// ---------------------------------------------
struct NodeBST {
    Pembeli  data;
    NodeBST* left;
    NodeBST* right;
    NodeBST(const Pembeli& p) : data(p), left(nullptr), right(nullptr) {}
};

class BSTPembeli {
private:
    NodeBST* root;

    NodeBST* insert(NodeBST* node, const Pembeli& p) {
        if (!node) return new NodeBST(p);
        if (p.nomorAntrian < node->data.nomorAntrian)
            node->left  = insert(node->left,  p);
        else if (p.nomorAntrian > node->data.nomorAntrian)
            node->right = insert(node->right, p);
        return node;
    }

    NodeBST* search(NodeBST* node, int nomor) const {
        if (!node || node->data.nomorAntrian == nomor) return node;
        if (nomor < node->data.nomorAntrian) return search(node->left,  nomor);
        return search(node->right, nomor);
    }

    void destroy(NodeBST* node) {
        if (!node) return;
        destroy(node->left); destroy(node->right); delete node;
    }

public:
    BSTPembeli() : root(nullptr) {}

    void insert(const Pembeli& p) { root = insert(root, p); }

    Pembeli* cari(int nomor) const {
        NodeBST* hasil = search(root, nomor);
        return hasil ? &hasil->data : nullptr;
    }

    ~BSTPembeli() { destroy(root); }
};

// ---------------------------------------------
//  GRAPH – PETA MEJA KANTIN (Adjacency List)
//  Diinisialisasi di awal, tidak mengubah output
// ---------------------------------------------
const int MAX_MEJA = 8;

struct EdgeGraph {
    int        tujuan;
    int        jarak;
    EdgeGraph* next;
    EdgeGraph(int t, int j) : tujuan(t), jarak(j), next(nullptr) {}
};

class GraphKantin {
private:
    EdgeGraph* adjList[MAX_MEJA];
    string     namaMeja[MAX_MEJA];

    void tambahEdge(int dari, int ke, int jarak) {
        EdgeGraph* e1 = new EdgeGraph(ke, jarak);
        e1->next = adjList[dari]; adjList[dari] = e1;
        EdgeGraph* e2 = new EdgeGraph(dari, jarak);
        e2->next = adjList[ke];  adjList[ke]   = e2;
    }

public:
    GraphKantin() {
        for (int i = 0; i < MAX_MEJA; i++) adjList[i] = nullptr;
        namaMeja[0] = "Pintu Masuk";
        namaMeja[1] = "Kasir";
        namaMeja[2] = "Meja A1";
        namaMeja[3] = "Meja A2";
        namaMeja[4] = "Meja B1";
        namaMeja[5] = "Meja B2";
        namaMeja[6] = "Meja C1";
        namaMeja[7] = "Meja C2";
        tambahEdge(0, 1, 3);
        tambahEdge(1, 2, 2);
        tambahEdge(1, 4, 4);
        tambahEdge(2, 3, 2);
        tambahEdge(4, 5, 2);
        tambahEdge(4, 6, 3);
        tambahEdge(6, 7, 2);
        tambahEdge(3, 5, 3);
        tambahEdge(5, 7, 3);
    }

    string getNamaMeja(int i) const { return namaMeja[i]; }

    // Cek apakah dua meja terhubung langsung
    bool terhubung(int dari, int ke) const {
        EdgeGraph* curr = adjList[dari];
        while (curr) {
            if (curr->tujuan == ke) return true;
            curr = curr->next;
        }
        return false;
    }

    ~GraphKantin() {
        for (int i = 0; i < MAX_MEJA; i++) {
            EdgeGraph* curr = adjList[i];
            while (curr) { EdgeGraph* tmp = curr->next; delete curr; curr = tmp; }
        }
    }
};

// ---------------------------------------------
//  UTILITAS
// ---------------------------------------------
string getWaktuSekarang() {
    time_t now = time(nullptr);
    char buf[20];
    strftime(buf, sizeof(buf), "%H:%M:%S", localtime(&now));
    return string(buf);
}

void cetakHeader(const string& judul) {
    cout << "\n  +" << string(50, '=') << "+\n";
    cout << "  |  " << left << setw(48) << judul << "|\n";
    cout << "  +" << string(50, '=') << "+\n\n";
}

// ---------------------------------------------
//  MAIN PROGRAM
// ---------------------------------------------
int main() {
    QueueAntrian       antrian;
    StackRiwayat       riwayat;
    LinkedListMenu     daftarMenu;
    ArrayPesananHarian pesananHarian;  // [Array]
    BSTPembeli         bstPembeli;     // [Tree]
    GraphKantin        petaKantin;     // [Graph]

    daftarMenu.tambahMenu(1, "Nasi Goreng",    15000, 30);
    daftarMenu.tambahMenu(2, "Mie Ayam",       12000, 25);
    daftarMenu.tambahMenu(3, "Soto Ayam",      13000, 20);
    daftarMenu.tambahMenu(4, "Bakso",          14000, 20);
    daftarMenu.tambahMenu(5, "Gado-Gado",      11000, 15);
    daftarMenu.tambahMenu(6, "Es Teh",          3000, 50);
    daftarMenu.tambahMenu(7, "Es Jeruk",        4000, 40);
    daftarMenu.tambahMenu(8, "Air Mineral",     2000, 60);

    int pilihan;

    do {
        cetakHeader("SMART QUEUE KANTIN KAMPUS");
        cout << "  Antrian saat ini : " << antrian.getSize() << " orang\n";
        cout << "  Total dilayani   : " << riwayat.jumlah() << " orang\n\n";
        cout << "  [1] Tambah Pembeli ke Antrian\n";
        cout << "  [2] Layani Pembeli Berikutnya\n";
        cout << "  [3] Tampilkan Antrian\n";
        cout << "  [4] Tampilkan Daftar Menu\n";
        cout << "  [5] Tampilkan Riwayat Transaksi\n";
        cout << "  [6] Cari Pembeli dalam Antrian\n";
        cout << "  [7] Urutkan Antrian (Bubble Sort)\n";
        cout << "  [0] Keluar\n\n";
        cout << "  Pilihan: ";
        cin >> pilihan;

        switch (pilihan) {

        case 1: {
            cetakHeader("TAMBAH PEMBELI");
            if (antrian.isFull()) {
                cout << "  Antrian penuh! Maksimum " << MAX_QUEUE << " orang.\n";
                break;
            }
            daftarMenu.tampilkanMenu();

            Pembeli baru;
            cin.ignore();
            cout << "  Nama Pembeli : ";
            getline(cin, baru.nama);

            int kode;
            cout << "  Kode Menu    : ";
            cin >> kode;
            NodeMenu* menu = daftarMenu.cariMenu(kode);
            if (!menu) { cout << "  Kode menu tidak ditemukan!\n"; break; }
            if (menu->stok == 0) { cout << "  Stok " << menu->namaMenu << " habis!\n"; break; }

            baru.pesanan    = menu->namaMenu;
            baru.totalHarga = menu->harga;
            baru.waktuMasuk = getWaktuSekarang();
            daftarMenu.kurangiStok(kode);

            antrian.enqueue(baru);
            bstPembeli.insert(baru);  // [Tree] auto-insert ke BST

            cout << "  ? " << baru.nama << " berhasil masuk antrian.\n";
            cout << "  Nomor antrian Anda : " << baru.nomorAntrian << "\n";
            break;
        }

        case 2: {
            cetakHeader("LAYANI PEMBELI");
            Pembeli dilayani;
            if (antrian.dequeue(dilayani)) {
                dilayani.sudahDilayani = true;
                riwayat.push(dilayani);
                pesananHarian.tambah(dilayani);  // [Array] auto-simpan ke array

                cout << "  ? Melayani : " << dilayani.nama << "\n";
                cout << "  Pesanan   : " << dilayani.pesanan << "\n";
                cout << "  Total     : Rp " << fixed << setprecision(0)
                     << dilayani.totalHarga << "\n";
                cout << "  Masuk pukul " << dilayani.waktuMasuk << "\n";
            } else {
                cout << "  Antrian kosong! Tidak ada pembeli.\n";
            }
            break;
        }

        case 3: {
            cetakHeader("DAFTAR ANTRIAN");
            antrian.tampilkan();
            break;
        }

        case 4: {
            cetakHeader("DAFTAR MENU");
            daftarMenu.tampilkanMenu();
            break;
        }

        case 5: {
            cetakHeader("RIWAYAT TRANSAKSI");
            riwayat.tampilkan();
            // [Array] tampilkan ringkasan dari array pesanan harian
            cout << "\n  Total pesanan hari ini : " << pesananHarian.getJumlah() << " transaksi\n";
            cout << "  Total pendapatan       : Rp " << fixed << setprecision(0)
                 << pesananHarian.totalPendapatan() << "\n";
            break;
        }

        case 6: {
            cetakHeader("CARI PEMBELI");
            cin.ignore();
            string cari;
            cout << "  Masukkan nama pembeli: ";
            getline(cin, cari);

            // Linear Search di queue
            int nomorDitemukan = antrian.cariPembeli(cari);
            if (nomorDitemukan != -1) {
                cout << "  ? Ditemukan! Nomor antrian: " << nomorDitemukan << "\n";
                // [Tree] BST search untuk detail
                Pembeli* detail = bstPembeli.cari(nomorDitemukan);
                if (detail) {
                    cout << "  Pesanan : " << detail->pesanan << "\n";
                    cout << "  Total   : Rp " << fixed << setprecision(0)
                         << detail->totalHarga << "\n";
                }
            } else {
                cout << "  Pembeli '" << cari << "' tidak ada dalam antrian.\n";
            }
            break;
        }

        case 7: {
            cetakHeader("URUTKAN ANTRIAN");
            antrian.bubbleSort();
            cout << "  ? Antrian berhasil diurutkan berdasarkan nomor antrian.\n";
            antrian.tampilkan();
            break;
        }

        case 0:
            cout << "\n  Terima kasih! Sampai jumpa.\n\n";
            break;

        default:
            cout << "  Pilihan tidak valid.\n";
        }

        if (pilihan != 0) {
            cout << "\n  Tekan Enter untuk melanjutkan...";
            cin.ignore(); cin.get();
        }

    } while (pilihan != 0);

    return 0;
}
