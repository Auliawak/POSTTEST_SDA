#include <iostream>
#include <string>
using namespace std;

struct Node {
    char data;
    Node* next;
};

// Fungsi untuk memasukkan data ke stack (menambah node di atas)
void push(Node*& top, char data) {
    Node* newNode = new Node{data, top};
    top = newNode;
}

// Fungsi untuk mengeluarkan data dari stack (mengambil node teratas)
char pop(Node*& top) {
    if (top == nullptr) return '\0'; // Return null character jika stack kosong
    Node* temp = top;
    char poppedValue = temp->data;
    top = top->next;
    delete temp;
    return poppedValue;
}

string reverseString(string s) {
    Node* stackTop = nullptr;  // Inisialisasi pointer top stack sebagai null
    string reversed = "";       // String untuk menampung hasil pembalikan
    
    // LANGKAH 1: Push semua karakter ke dalam stack
    // Loop melalui setiap karakter dalam string s
    for (int i = 0; i < s.length(); i++) {
        push(stackTop, s[i]);  // Masukkan karakter ke-i ke dalam stack
    }
    
    // LANGKAH 2: Pop semua karakter dari stack dan susun menjadi string baru
    // Karena stack bersifat LIFO, karakter terakhir akan keluar duluan
    while (stackTop != nullptr) {
        reversed += pop(stackTop);  // Ambil karakter dari stack dan tambahkan ke string reversed
    }
    
    return reversed;  // Kembalikan string yang sudah terbalik
}

int main() {
    string text = "Struktur Data";
    cout << "Teks asli: " << text << endl;
    cout << "Teks terbalik: " << reverseString(text) << endl; // Output: ataD ruturtS
    return 0;
}