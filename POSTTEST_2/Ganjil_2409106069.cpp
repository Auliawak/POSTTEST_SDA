#include <iostream>
#include <string>
using namespace std;

struct Item {
    string namaItem;
    int jumlah;
    string tipe;
};

struct Node {
    Item item;
    Node* next;
};

Node* head = nullptr;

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
    cout << "| 5. Tampilkan Inventory                                                 |" << endl;
    cout << "| 0. Keluar                                                              |" << endl;
    cout << "+========================================================================+" << endl;
}

void tambahItemBaru() {
    Node* nodeBaru = new Node;
    
    cout << "\n=== TAMBAH ITEM BARU ===" << endl;
    cout << "Masukkan nama item: ";
    cin.ignore();
    getline(cin, nodeBaru->item.namaItem);
    
    cout << "Masukkan tipe item (Sword/Potion/Armor/Shield): ";
    getline(cin, nodeBaru->item.tipe);

    nodeBaru->item.jumlah = JUMLAH_AWAL;
    
    nodeBaru->next = head;
    head = nodeBaru;
    
    cout << ">> Item '" << nodeBaru->item.namaItem << "' berhasil ditambahkan dengan jumlah " 
         << nodeBaru->item.jumlah << " <<" << endl;
}

void sisipkanItem() {
    if (head == nullptr) {
        cout << "\n>> Inventory kosong! Tambahkan item terlebih dahulu <<" << endl;
        return;
    }
    
    Node* nodeBaru = new Node;
    
    cout << "\n=== SISIPKAN ITEM ===" << endl;
    cout << "Masukkan nama item: ";
    cin.ignore();
    getline(cin, nodeBaru->item.namaItem);
    
    cout << "Masukkan tipe item (Sword/Potion/Armor/Shield): ";
    getline(cin, nodeBaru->item.tipe);
    
    nodeBaru->item.jumlah = JUMLAH_AWAL;

    int posisi = POSISI_SISIP;
    
    if (posisi <= 1) {
        nodeBaru->next = head;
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
    temp->next = nodeBaru;
    
    cout << ">> Item '" << nodeBaru->item.namaItem << "' berhasil disisipkan di posisi " 
         << posisi << " dengan jumlah " << nodeBaru->item.jumlah << " <<" << endl;
}

void hapusItemTerakhir() {
    if (head == nullptr) {
        cout << "\n>> Inventory kosong! Tidak ada item untuk dihapus <<" << endl;
        return;
    }
    
    if (head->next == nullptr) {
        cout << "\n>> Item '" << head->item.namaItem << "' berhasil dihapus dari inventory <<" << endl;
        delete head;
        head = nullptr;
        return;
    }
    
    Node* temp = head;
    while (temp->next->next != nullptr) {
        temp = temp->next;
    }
    
    cout << "\n>> Item '" << temp->next->item.namaItem << "' berhasil dihapus dari inventory <<" << endl;
    delete temp->next;
    temp->next = nullptr;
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
    Node* prev = nullptr;

    while (temp != nullptr) {
        if (temp->item.namaItem == namaItem) {
            cout << "\n>> Item '" << namaItem << "' ditemukan! <<" << endl;
            cout << ">> Jumlah sebelum digunakan: " << temp->item.jumlah << " <<" << endl;

            temp->item.jumlah--;
            
            cout << ">> Item '" << namaItem << "' berhasil digunakan! <<" << endl;
            cout << ">> Jumlah setelah digunakan: " << temp->item.jumlah << " <<" << endl;

            if (temp->item.jumlah == 0) {
                cout << ">> Item '" << namaItem << "' habis dan dihapus dari inventory! <<" << endl;
                
                if (prev == nullptr) {
                    head = temp->next;
                } else {
                    prev->next = temp->next;
                }
                delete temp;
            }
            return;
        }
        prev = temp;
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
    
    cout << "\n=== INVENTORY GAME ===" << endl;
    cout << "No. | Nama Item          | Tipe      | Jumlah" << endl;
    cout << "----|--------------------|-----------|---------" << endl;
    
    while (temp != nullptr) {
        cout << nomor << ".  | " << temp->item.namaItem 
             << string(19 - temp->item.namaItem.length(), ' ') << "| " 
             << temp->item.tipe << string(10 - temp->item.tipe.length(), ' ') 
             << "| " << temp->item.jumlah << endl;
        temp = temp->next;
        nomor++;
    }
    cout << "=============================================" << endl;
}

void clearInventory() {
    Node* temp;
    while (head != nullptr) {
        temp = head;
        head = head->next;
        delete temp;
    }
}

int main() {
    int pilihan;
    
    do {
        tampilkanHeader();
        cout << "Pilih menu (0-5): ";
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
            case 0:
                cout << "\n>> Keluar dari program. Terima kasih! <<" << endl;
                clearInventory();
                break;
            default:
                cout << "\n>> Pilihan tidak valid! Silakan pilih menu 1-6 <<" << endl;
        }
        
        if (pilihan != 0) {
            cout << "\nTekan Enter untuk melanjutkan...";
            cin.ignore();
            cin.get();
        }
        
    } while (pilihan != 0);
    
    return 0;
}