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

void postOrderTraversal(Node* root) {
    // Base case: jika node adalah nullptr, kita sudah mencapai akhir cabang, jadi return
    if (root == nullptr) {
        return;
    }
    
    // Step 1: Rekursi ke subtree kiri terlebih dahulu
    postOrderTraversal(root->left);
    
    // Step 2: Rekursi ke subtree kanan
    postOrderTraversal(root->right);
    
    // Step 3: Cetak data dari node sekarang (diproses paling akhir dalam post-order)
    cout << root->data << " ";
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

    cout << "Post-order traversal dari tree adalah: ";
    postOrderTraversal(root); // Output: 20 40 30 60 80 70 50
    cout << endl;
    return 0;
}