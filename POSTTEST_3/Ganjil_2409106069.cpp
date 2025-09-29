#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

struct Item {
    int id;
    string namaItem;
    int jumlah;
    string tipe;
    string deskripsi;
    int level;
};

struct Node {
    Item item;
    Node* next;
    Node* prev;
};

Node* head = nullptr;
Node* tail = nullptr;
int nextId = 1;

const string NAMA = "Aulia Nur Rachman";
const string NIM = "2409106069";
const int JUMLAH_AWAL = 69;
const int POSISI_SISIP = 10;

void tampilkanHeader() {
    cout << "\n+========================================================================+" << endl;
    cout << "|                    GAME INVENTORY MANAGEMENT                           |" << endl;
    cout << "|                   [ " << NAMA << " - " << NIM << " ]                   |" << endl;
    cout << "+========================================================================+" << endl;
    cout << "| 1. Tambah Item Baru                                                    |" << endl;
    cout << "| 2. Sisipkan Item                                                       |" << endl;
    cout << "| 3. Hapus Item Terakhir                                                 |" << endl;
    cout << "| 4. Gunakan Item                                                        |" << endl;
    cout << "| 5. Tampilkan Inventory (Depan ke Belakang)                             |" << endl;
    cout << "| 6. Tampilkan Inventory (Belakang ke Depan)                             |" << endl;
    cout << "| 7. Cari dan Tampilkan Detail Item                                      |" << endl;
    cout << "| 0. Keluar                                                              |" << endl;
    cout << "+========================================================================+" << endl;
}

void tambahItemBaru() {
    Node* nodeBaru = new Node;
    
    cout << "\n=== TAMBAH ITEM BARU ===" << endl;
    
    nodeBaru->item.id = nextId++;
    
    cout << "Masukkan nama item: ";
    cin.ignore();
    getline(cin, nodeBaru->item.namaItem);
    
    cout << "Masukkan tipe item (Sword/Potion/Armor/Shield): ";
    getline(cin, nodeBaru->item.tipe);
    
    cout << "Masukkan deskripsi item: ";
    getline(cin, nodeBaru->item.deskripsi);
    
    cout << "Masukkan level item: ";
    cin >> nodeBaru->item.level;

    nodeBaru->item.jumlah = JUMLAH_AWAL;
    nodeBaru->next = nullptr;
    nodeBaru->prev = nullptr;
    
    if (head == nullptr) {
        head = nodeBaru;
        tail = nodeBaru;
    } else {
        nodeBaru->next = head;
        head->prev = nodeBaru;
        head = nodeBaru;
    }
    
    cout << "\n>> Item '" << nodeBaru->item.namaItem << "' (ID: " << nodeBaru->item.id 
         << ") berhasil ditambahkan dengan jumlah " << nodeBaru->item.jumlah << " <<" << endl;
}

void sisipkanItem() {
    if (head == nullptr) {
        cout << "\n>> Inventory kosong! Tambahkan item terlebih dahulu <<" << endl;
        return;
    }
    
    Node* nodeBaru = new Node;
    
    cout << "\n=== SISIPKAN ITEM ===" << endl;
    
    nodeBaru->item.id = nextId++;
    
    cout << "Masukkan nama item: ";
    cin.ignore();
    getline(cin, nodeBaru->item.namaItem);
    
    cout << "Masukkan tipe item (Sword/Potion/Armor/Shield): ";
    getline(cin, nodeBaru->item.tipe);
    
    cout << "Masukkan deskripsi item: ";
    getline(cin, nodeBaru->item.deskripsi);
    
    cout << "Masukkan level item: ";
    cin >> nodeBaru->item.level;
    
    nodeBaru->item.jumlah = JUMLAH_AWAL;
    nodeBaru->next = nullptr;
    nodeBaru->prev = nullptr;

    int posisi = POSISI_SISIP;
    
    if (posisi <= 1) {
        nodeBaru->next = head;
        head->prev = nodeBaru;
        head = nodeBaru;
        cout << ">> Item disisipkan di posisi pertama <<" << endl;
        return;
    }
    
    Node* temp = head;
    int hitung = 1;
    
    while (temp->next != nullptr && hitung < posisi - 1) {
        temp = temp->next;
        hitung++;
    }
    
    nodeBaru->next = temp->next;
    nodeBaru->prev = temp;
    
    if (temp->next != nullptr) {
        temp->next->prev = nodeBaru;
    } else {
        tail = nodeBaru;
    }
    
    temp->next = nodeBaru;
    
    cout << ">> Item '" << nodeBaru->item.namaItem << "' (ID: " << nodeBaru->item.id 
         << ") berhasil disisipkan di posisi " << posisi 
         << " dengan jumlah " << nodeBaru->item.jumlah << " <<" << endl;
}

void hapusItemTerakhir() {
    if (head == nullptr) {
        cout << "\n>> Inventory kosong! Tidak ada item untuk dihapus <<" << endl;
        return;
    }
    
    if (head == tail) {
        cout << "\n>> Item '" << head->item.namaItem << "' (ID: " << head->item.id 
             << ") berhasil dihapus dari inventory <<" << endl;
        delete head;
        head = nullptr;
        tail = nullptr;
        return;
    }
    
    Node* temp = tail;
    tail = tail->prev;
    tail->next = nullptr;
    
    cout << "\n>> Item '" << temp->item.namaItem << "' (ID: " << temp->item.id 
         << ") berhasil dihapus dari inventory <<" << endl;
    delete temp;
}

void gunakanItem() {
    if (head == nullptr) {
        cout << "\n>> Inventory kosong! Tidak ada item untuk digunakan <<" << endl;
        return;
    }
    
    string namaItem;
    cout << "\n=== GUNAKAN ITEM ===" << endl;
    cout << "Masukkan nama item yang ingin digunakan: ";
    cin.ignore();
    getline(cin, namaItem);
    
    Node* temp = head;

    while (temp != nullptr) {
        if (temp->item.namaItem == namaItem) {
            cout << "\n>> Item '" << namaItem << "' (ID: " << temp->item.id << ") ditemukan! <<" << endl;
            cout << ">> Jumlah sebelum digunakan: " << temp->item.jumlah << " <<" << endl;

            temp->item.jumlah--;
            
            cout << ">> Item '" << namaItem << "' berhasil digunakan! <<" << endl;
            cout << ">> Jumlah setelah digunakan: " << temp->item.jumlah << " <<" << endl;

            if (temp->item.jumlah == 0) {
                cout << ">> Item '" << namaItem << "' habis dan dihapus dari inventory! <<" << endl;
                
                if (temp->prev == nullptr) {
                    head = temp->next;
                    if (head != nullptr) {
                        head->prev = nullptr;
                    } else {
                        tail = nullptr;
                    }
                } else if (temp->next == nullptr) {
                    tail = temp->prev;
                    tail->next = nullptr;
                } else {
                    temp->prev->next = temp->next;
                    temp->next->prev = temp->prev;
                }
                delete temp;
            }
            return;
        }
        temp = temp->next;
    }
    
    cout << "\n>> Item '" << namaItem << "' tidak ditemukan dalam inventory! <<" << endl;
}

void tampilkanInventory() {
    if (head == nullptr) {
        cout << "\n>> Inventory kosong! Tidak ada item dalam inventory <<" << endl;
        return;
    }
    
    Node* temp = head;
    int nomor = 1;
    
    cout << "\n=== INVENTORY GAME (Depan ke Belakang) ===" << endl;
    cout << left << setw(5) << "No." << setw(6) << "ID" << setw(20) << "Nama Item" 
         << setw(12) << "Tipe" << setw(10) << "Jumlah" << setw(8) << "Level" << endl;
    cout << string(61, '=') << endl;
    
    while (temp != nullptr) {
        cout << left << setw(5) << nomor << setw(6) << temp->item.id 
             << setw(20) << temp->item.namaItem.substr(0, 19)
             << setw(12) << temp->item.tipe.substr(0, 11)
             << setw(10) << temp->item.jumlah 
             << setw(8) << temp->item.level << endl;
        temp = temp->next;
        nomor++;
    }
    cout << string(61, '=') << endl;
}

void tampilkanInventoryReverse() {
    if (tail == nullptr) {
        cout << "\n>> Inventory kosong! Tidak ada item dalam inventory <<" << endl;
        return;
    }
    
    Node* temp = tail;
    int nomor = 1;
    
    cout << "\n=== INVENTORY GAME (Belakang ke Depan) ===" << endl;
    cout << left << setw(5) << "No." << setw(6) << "ID" << setw(20) << "Nama Item" 
         << setw(12) << "Tipe" << setw(10) << "Jumlah" << setw(8) << "Level" << endl;
    cout << string(61, '=') << endl;
    
    while (temp != nullptr) {
        cout << left << setw(5) << nomor << setw(6) << temp->item.id 
             << setw(20) << temp->item.namaItem.substr(0, 19)
             << setw(12) << temp->item.tipe.substr(0, 11)
             << setw(10) << temp->item.jumlah 
             << setw(8) << temp->item.level << endl;
        temp = temp->prev;
        nomor++;
    }
    cout << string(61, '=') << endl;
}

void tampilkanDetailItem() {
    if (head == nullptr) {
        cout << "\n>> Inventory kosong! Tidak ada item untuk ditampilkan <<" << endl;
        return;
    }
    
    int pilihan;
    cout << "\n=== CARI DETAIL ITEM ===" << endl;
    cout << "1. Cari berdasarkan ID" << endl;
    cout << "2. Cari berdasarkan Nama" << endl;
    cout << "Pilihan: ";
    cin >> pilihan;
    
    Node* temp = head;
    bool ditemukan = false;
    
    if (pilihan == 1) {
        int idCari;
        cout << "Masukkan ID item: ";
        cin >> idCari;
        
        while (temp != nullptr) {
            if (temp->item.id == idCari) {
                ditemukan = true;
                break;
            }
            temp = temp->next;
        }
    } else if (pilihan == 2) {
        string namaCari;
        cout << "Masukkan nama item: ";
        cin.ignore();
        getline(cin, namaCari);
        
        while (temp != nullptr) {
            if (temp->item.namaItem == namaCari) {
                ditemukan = true;
                break;
            }
            temp = temp->next;
        }
    } else {
        cout << ">> Pilihan tidak valid! <<" << endl;
        return;
    }
    
    if (ditemukan) {
        cout << "\n+========================================================================+" << endl;
        cout << "|                          DETAIL ITEM                                   |" << endl;
        cout << "+========================================================================+" << endl;
        cout << "| ID Item       : " << left << setw(54) << temp->item.id << "|" << endl;
        cout << "| Nama Item     : " << left << setw(54) << temp->item.namaItem << "|" << endl;
        cout << "| Tipe          : " << left << setw(54) << temp->item.tipe << "|" << endl;
        cout << "| Jumlah        : " << left << setw(54) << temp->item.jumlah << "|" << endl;
        cout << "| Level         : " << left << setw(54) << temp->item.level << "|" << endl;
        cout << "| Deskripsi     : " << left << setw(54) << temp->item.deskripsi.substr(0, 54) << "|" << endl;
        
        if (temp->item.deskripsi.length() > 54) {
            cout << "|                 " << left << setw(54) << temp->item.deskripsi.substr(54, 54) << "|" << endl;
        }
        
        cout << "+========================================================================+" << endl;
        
        // Tampilkan informasi posisi
        cout << "\n>> Informasi Posisi: ";
        if (temp->prev != nullptr) {
            cout << "Setelah '" << temp->prev->item.namaItem << "' (ID: " << temp->prev->item.id << ")";
        } else {
            cout << "Item Pertama";
        }
        
        if (temp->next != nullptr) {
            cout << ", Sebelum '" << temp->next->item.namaItem << "' (ID: " << temp->next->item.id << ")";
        } else {
            cout << ", Item Terakhir";
        }
        cout << " <<" << endl;
    } else {
        cout << "\n>> Item tidak ditemukan dalam inventory! <<" << endl;
    }
}

void clearInventory() {
    Node* temp;
    while (head != nullptr) {
        temp = head;
        head = head->next;
        delete temp;
    }
    tail = nullptr;
}

int main() {
    int pilihan;
    
    do {
        tampilkanHeader();
        cout << "Pilih menu (0-7): ";
        cin >> pilihan;
        
        switch (pilihan) {
            case 1:
                tambahItemBaru();
                break;
            case 2:
                sisipkanItem();
                break;
            case 3:
                hapusItemTerakhir();
                break;
            case 4:
                gunakanItem();
                break;
            case 5:
                tampilkanInventory();
                break;
            case 6:
                tampilkanInventoryReverse();
                break;
            case 7:
                tampilkanDetailItem();
                break;
            case 0:
                cout << "\n>> Keluar dari program. Terima kasih! <<" << endl;
                clearInventory();
                break;
            default:
                cout << "\n>> Pilihan tidak valid! Silakan pilih menu 0-7 <<" << endl;
        }
        
        if (pilihan != 0) {
            cout << "\nTekan Enter untuk melanjutkan...";
            cin.ignore();
            cin.get();
        }
        
    } while (pilihan != 0);
    
    return 0;
}