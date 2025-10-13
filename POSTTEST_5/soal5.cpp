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

void preOrderTraversal(Node* root) {
    // Base case: jika node adalah nullptr, kita sudah mencapai akhir cabang, jadi return
    if (root == nullptr) {
        return;
    }
    
    // Step 1: Cetak data dari node sekarang terlebih dahulu (diproses paling awal dalam pre-order)
    cout << root->data << " ";
    
    // Step 2: Rekursi ke subtree kiri
    preOrderTraversal(root->left);
    
    // Step 3: Rekursi ke subtree kanan
    preOrderTraversal(root->right);
}

int main() {
    Node* root = nullptr;
    root = insert(root, 50);
    insert(root, 30);
    insert(root, 70);
    insert(root, 20);
    insert(root, 40);
    insert(root, 60);
    insert(root, 80);

    cout << "Pre-order traversal dari tree adalah: ";
    preOrderTraversal(root); // Output: 50 30 20 40 70 60 80
    cout << endl;
    return 0;
}