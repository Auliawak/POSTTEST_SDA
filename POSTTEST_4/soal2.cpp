#include <iostream>
#include <string>
using namespace std;

struct Node {
    char data;
    Node* next;
};

// Fungsi untuk memasukkan data ke stack
void push(Node*& top, char data) {
    Node* newNode = new Node{data, top};
    top = newNode;
}

// Fungsi untuk mengeluarkan data dari stack
char pop(Node*& top) {
    if (top == nullptr) return '\0';
    Node* temp = top;
    char poppedValue = temp->data;
    top = top->next;
    delete temp;
    return poppedValue;
}

// Fungsi helper untuk mengecek apakah kurung buka dan tutup cocok
bool isMatchingPair(char opening, char closing) {
    if (opening == '(' && closing == ')') return true;
    if (opening == '{' && closing == '}') return true;
    if (opening == '[' && closing == ']') return true;
    return false;
}

bool areBracketsBalanced(string expr) {
    Node* stackTop = nullptr;  // Inisialisasi stack kosong
    
    // Loop melalui setiap karakter dalam string
    for (int i = 0; i < expr.length(); i++) {
        char current = expr[i];
        
        // KONDISI 1: Jika karakter adalah kurung buka, push ke stack
        if (current == '(' || current == '{' || current == '[') {
            push(stackTop, current);
        }
        // KONDISI 2: Jika karakter adalah kurung tutup
        else if (current == ')' || current == '}' || current == ']') {
            // Cek apakah stack kosong (artinya tidak ada kurung buka yang cocok)
            if (stackTop == nullptr) {
                return false;  // Kurung tutup tanpa kurung buka -> tidak seimbang
            }
            
            // Pop kurung buka terakhir dari stack
            char lastOpening = pop(stackTop);
            
            // Cek apakah kurung buka dan tutup cocok
            if (!isMatchingPair(lastOpening, current)) {
                return false;  // Kurung tidak cocok -> tidak seimbang
            }
        }
        // Karakter lain (bukan kurung) diabaikan
    }
    
    // Setelah loop selesai, cek apakah stack kosong
    // Jika kosong, artinya semua kurung buka sudah dipasangkan dengan kurung tutup
    // Jika tidak kosong, artinya ada kurung buka yang tidak berpasangan
    return (stackTop == nullptr);
}

int main() {
    string expr1 = "{[()]}";
    cout << expr1 << " -> " << (areBracketsBalanced(expr1) ? "Seimbang" : "Tidak Seimbang") << endl;
    // Expected output: Seimbang
    
    string expr2 = "{[(])}";
    cout << expr2 << " -> " << (areBracketsBalanced(expr2) ? "Seimbang" : "Tidak Seimbang") << endl;
    // Expected output: Tidak Seimbang

    return 0;
}