#include <iostream>
using namespace std;

// Struktur Node untuk Binary Tree
struct Node {
    int data;
    Node* left;
    Node* right;

    // Constructor
    Node(int val) {
        data = val;
        left = nullptr;
        right = nullptr;
    }
};

// Fungsi insert untuk membangun tree
Node* insert(Node* root, int val) {
    if (root == nullptr) {
        return new Node(val);
    }
    if (val < root->data) {
        root->left = insert(root->left, val);
    } else if (val > root->data) {
        root->right = insert(root->right, val);
    }
    return root;
}

int findMinValue(Node* root) {
    // Cek jika tree kosong, return -1 sebagai penanda tree kosong
    if (root == nullptr) {
        return -1;
    }
    
    // Terus telusuri ke arah kiri (left child) karena nilai terkecil di BST selalu di paling kiri
    // Ketika sudah tidak bisa ke kiri lagi (left child nullptr), maka node itu adalah nilai minimum
    while (root->left != nullptr) {
        root = root->left;
    }
    
    // Return data dari node yang paling kiri, yaitu nilai terkecil
    return root->data;
}

int main() {
    Node* root = nullptr;
    root = insert(root, 50);
    insert(root, 30);
    insert(root, 70);
    insert(root, 20);
    insert(root, 40);

    cout << "Nilai terkecil dalam tree adalah: " << findMinValue(root) << endl; // Output: 20
    return 0;
}