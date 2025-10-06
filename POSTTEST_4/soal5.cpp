#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
    Node* prev;
};

// Fungsi untuk menukar posisi head dan tail dalam circular doubly linked list
// TANPA menukar data, hanya memanipulasi pointer
void exchangeHeadAndTail(Node *&head_ref) {
    // Jika list kosong atau hanya ada 1 node, tidak perlu swap
    if (head_ref == nullptr || head_ref->next == head_ref) {
        return;
    }

    Node* head = head_ref;              // Simpan referensi head
    Node* tail = head_ref->prev;        // Tail adalah prev dari head (circular)

    // KASUS KHUSUS: Jika hanya ada 2 node
    // Cukup ganti head_ref saja, koneksi sudah benar
    if (head->next == tail) {
        head_ref = tail;  // Tail menjadi head baru
        return;
    }

    // KASUS UMUM: Ada 3 atau lebih node
    // Simpan tetangga (neighbor) dari head dan tail
    Node* head_next = head->next;       // Node setelah head
    Node* tail_prev = tail->prev;       // Node sebelum tail

    // LANGKAH 1: Putus koneksi head dari posisi aslinya dan pindahkan ke posisi tail
    // head akan disisipkan antara tail_prev dan tail
    head->next = tail;           // head menunjuk ke tail (yang akan jadi tetangga kanan)
    head->prev = tail_prev;      // head menunjuk balik ke tail_prev
    tail_prev->next = head;      // tail_prev menunjuk ke head
    tail->prev = head;           // tail menunjuk balik ke head

    // LANGKAH 2: Putus koneksi tail dari posisi aslinya dan pindahkan ke posisi head
    // tail akan disisipkan sebelum head_next (menjadi head baru)
    tail->next = head_next;      // tail menunjuk ke head_next
    tail->prev = head;           // tail menunjuk balik ke head (sekarang di belakang)
    head_next->prev = tail;      // head_next menunjuk balik ke tail

    // LANGKAH 3: Update head_ref agar menunjuk ke tail (yang sekarang jadi head)
    head_ref = tail;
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

void insertEnd(Node *&head_ref, int data)
{
    Node *newNode = new Node{data, nullptr, nullptr};

    if (head_ref == nullptr)
    {
        newNode->next = newNode;
        newNode->prev = newNode;
        head_ref = newNode;
        return;
    }

    Node *tail = head_ref->prev;
    newNode->next = head_ref;
    newNode->prev = tail;
    head_ref->prev = newNode;
    tail->next = newNode;
}

int main()
{
    Node *head = nullptr;

    // Buat list: 1 <-> 2 <-> 3 <-> 4 <-> 5
    insertEnd(head, 1);
    insertEnd(head, 2);
    insertEnd(head, 3);
    insertEnd(head, 4);
    insertEnd(head, 5);

    cout << "List sebelum exchange: ";
    printList(head);  // Output: 1 2 3 4 5

    exchangeHeadAndTail(head);

    cout << "List setelah exchange head dan tail: ";
    printList(head);  // output: 5 2 3 4 1

    return 0;
}