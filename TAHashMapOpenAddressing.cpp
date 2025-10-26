#include <iostream>
#include <string>
using namespace std;

const int SIZE = 10;
enum State { EMPTY, OCCUPIED, DELETED };

struct Reservasi {
    int id, kamar;
    string nama;
    State state = EMPTY;
};

int hashFunction(int key) { return key % SIZE; }

void init(Reservasi t[]) { for (int i = 0; i < SIZE; i++) t[i].state = EMPTY; }

bool insert(Reservasi t[], int id, string nama, int kamar) {
    int idx = hashFunction(id);
    for (int i = 0; i < SIZE; i++) {
        int pos = (idx + i) % SIZE;
        if (t[pos].state != OCCUPIED || t[pos].id == id) {
            t[pos] = {id, kamar, nama, OCCUPIED};
            return true;
        }
    }
    return false;
}

Reservasi* cari(Reservasi t[], int id) {
    int idx = hashFunction(id);
    for (int i = 0; i < SIZE; i++) {
        int pos = (idx + i) % SIZE;
        if (t[pos].state == EMPTY) return nullptr;
        if (t[pos].state == OCCUPIED && t[pos].id == id) return &t[pos];
    }
    return nullptr;
}

bool hapus(Reservasi t[], int id) {
    Reservasi* r = cari(t, id);
    if (!r) return false;
    r->state = DELETED;
    return true;
}

void tampil(Reservasi t[]) {
    cout << "\n=== Daftar Reservasi Hotel ===\n";
    for (int i = 0; i < SIZE; i++) {
        cout << "[" << i << "] ";
        if (t[i].state == EMPTY) cout << "Kosong\n";
        else if (t[i].state == DELETED) cout << "Dihapus\n";
        else cout << "ID:" << t[i].id << ", " << t[i].nama << ", Kamar:" << t[i].kamar << "\n";
    }
}

int main() {
    Reservasi t[SIZE]; init(t);
    int pilih, id, kamar; string nama;
    do {
        cout << "\n1.Tambah  2.Cari  3.Hapus  4.Lihat  5.Keluar\nPilih: ";
        cin >> pilih;
        switch (pilih) {
            case 1:
                cout << "ID: "; cin >> id;
                cout << "Nama: "; cin.ignore(); getline(cin, nama);
                cout << "Kamar: "; cin >> kamar;
                cout << (insert(t, id, nama, kamar) ? "Ditambah!\n" : "Penuh!\n"); break;
            case 2:
                cout << "ID dicari: "; cin >> id;
                if (auto r = cari(t, id))
                    cout << "Ditemukan " << r->nama << " (Kamar " << r->kamar << ")\n";
                else cout << "Tidak ditemukan!\n"; break;
            case 3:
                cout << "ID hapus: "; cin >> id;
                cout << (hapus(t, id) ? "Dihapus.\n" : "Tak ada.\n"); break;
            case 4:
                tampil(t); break;
        }
    } while (pilih != 5);
}