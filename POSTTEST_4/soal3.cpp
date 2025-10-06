#include <iostream>
#include <string>
using namespace std;

struct Node {
    string document;
    Node* next;
};

// Fungsi untuk menambahkan dokumen ke antrian (di belakang/rear)
void enqueue(Node*& front, Node*& rear, string document) {
    Node* newNode = new Node{document, nullptr};  // Buat node baru dengan next = null
    
    // KONDISI 1: Jika queue masih kosong
    if (front == nullptr) {
        front = newNode;  // Node baru menjadi front
        rear = newNode;   // Sekaligus menjadi rear (karena hanya ada 1 node)
    } 
    // KONDISI 2: Jika queue sudah ada isinya
    else {
        rear->next = newNode;  // Sambungkan node terakhir ke node baru
        rear = newNode;         // Update rear ke node baru (node paling belakang)
    }
}

// Fungsi untuk mengambil dokumen dari antrian (dari depan/front)
string dequeue(Node*& front, Node*& rear) {
    if (front == nullptr) return "";  // Queue kosong, tidak ada yang bisa diambil
    
    // Simpan data dari node paling depan
    string document = front->document;
    
    // Simpan referensi ke node yang akan dihapus
    Node* temp = front;
    
    // Geser front ke node berikutnya
    front = front->next;
    
    // Jika front menjadi nullptr (queue menjadi kosong), set rear juga nullptr
    if (front == nullptr) {
        rear = nullptr;
    }
    
    // Hapus node lama dari memori
    delete temp;
    
    // Kembalikan data dokumen yang diambil
    return document;
}

// Fungsi untuk memproses semua dokumen dalam antrian
void processAllDocuments(Node*& front, Node*& rear) {
    // Loop selama queue masih ada isinya
    while (front != nullptr) {
        // Ambil dokumen dari depan antrian
        string doc = dequeue(front, rear);
        
        // Tampilkan informasi pemrosesan
        cout << "Memproses: " << doc << endl;
    }
}

int main() {
    Node* front = nullptr;  // Pointer ke depan antrian (akan diambil duluan)
    Node* rear = nullptr;   // Pointer ke belakang antrian (tempat masuk baru)

    // Tambahkan dokumen ke antrian
    enqueue(front, rear, "Document1.pdf");
    enqueue(front, rear, "Report.docx");
    enqueue(front, rear, "Presentation.pptx");

    cout << "Memulai pemrosesan antrian printer:" << endl;
    processAllDocuments(front, rear);

    return 0;
}