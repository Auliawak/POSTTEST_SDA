#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node* prev;
};

// Fungsi untuk menyisipkan node baru ke dalam circular doubly linked list
// dengan tetap menjaga urutan ascending (dari kecil ke besar)

void sortedInsert(Node *&head_ref, int data) {
    Node* newNode = new Node{data, nullptr, nullptr};

    // KASUS 1: List masih kosong
    if (head_ref == nullptr) {
        // Node baru menunjuk ke dirinya sendiri (circular)
        newNode->next = newNode;
        newNode->prev = newNode;
        head_ref = newNode;
        return;
    }

    // KASUS 2: Data baru lebih kecil dari head (harus menjadi head baru)
    if (data < head_ref->data) {
        Node* tail = head_ref->prev;  // Tail adalah node sebelum head
        
        // Sisipkan newNode sebelum head
        newNode->next = head_ref;     // newNode menunjuk ke head lama
        newNode->prev = tail;          // newNode menunjuk balik ke tail
        head_ref->prev = newNode;      // head lama menunjuk balik ke newNode
        tail->next = newNode;          // tail menunjuk ke newNode  
        head_ref = newNode;            // Update head ke newNode
        return;
    }

    // KASUS 3: Cari posisi yang tepat untuk menyisipkan (di tengah atau akhir)
    Node* current = head_ref;
    
    // Loop untuk mencari posisi yang tepat
    // Berhenti jika sudah sampai akhir list atau menemukan data yang lebih besar
    while (current->next != head_ref && current->next->data < data) {
        current = current->next;
    }
    
    // Sekarang sisipkan newNode setelah current
    // Simpan referensi ke node setelah current
    Node* nextNode = current->next;
    
    // Hubungkan newNode dengan current dan nextNode
    newNode->next = nextNode;         // newNode menunjuk ke nextNode
    newNode->prev = current;          // newNode menunjuk balik ke current
    current->next = newNode;          // current menunjuk ke newNode
    nextNode->prev = newNode;         // nextNode menunjuk balik ke newNode
}

void printList(Node *head_ref)
{
    if (head_ref == nullptr)
    {
        cout << "List kosong" << endl;
        return;
    }

    Node *current = head_ref;
    do
    {
        cout << current->data << " ";
        current = current->next;
    } while (current != head_ref);
    cout << endl;
}

int main()
{
    Node *head = nullptr;

    // Test sorted insert dengan urutan acak
    sortedInsert(head, 30);  // List: 30
    sortedInsert(head, 10);  // List: 10 30 (10 jadi head karena lebih kecil)
    sortedInsert(head, 40);  // List: 10 30 40 (40 di akhir)
    sortedInsert(head, 20);  // List: 10 20 30 40 (20 di tengah)

    cout << "Circular Doubly Linked List (sorted): ";
    // output: 10 20 30 40
    printList(head);

    return 0;
}