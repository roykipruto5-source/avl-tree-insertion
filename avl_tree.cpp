#include <iostream>
#include <algorithm>
using namespace std;

struct Node {
    int key, height;
    Node *left, *right;
    Node(int k) : key(k), height(1), left(nullptr), right(nullptr) {}
};

int height(Node* n) { return n ? n->height : 0; }
int balanceFactor(Node* n) { return n ? height(n->left) - height(n->right) : 0; }
void updateHeight(Node* n) { n->height = 1 + max(height(n->left), height(n->right)); }

Node* rotateRight(Node* y) {
    Node* x = y->left;
    y->left = x->right;
    x->right = y;
    updateHeight(y);
    updateHeight(x);
    return x;
}

Node* rotateLeft(Node* x) {
    Node* y = x->right;
    x->right = y->left;
    y->left = x;
    updateHeight(x);
    updateHeight(y);
    return y;
}

Node* insert(Node* node, int key) {
    // 1. Normal BST insertion
    if (!node) return new Node(key);
    if (key < node->key)      node->left  = insert(node->left, key);
    else if (key > node->key) node->right = insert(node->right, key);
    else return node;  // duplicates not allowed

    // 2. Update height and check balance
    updateHeight(node);
    int b = balanceFactor(node);

    // 3. Correct imbalance
    if (b > 1 && key < node->left->key)            // Left-Left
        return rotateRight(node);
    if (b < -1 && key > node->right->key)          // Right-Right
        return rotateLeft(node);
    if (b > 1 && key > node->left->key) {          // Left-Right
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    if (b < -1 && key < node->right->key) {        // Right-Left
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }
    return node;
}

void inorder(Node* n) {
    if (!n) return;
    inorder(n->left);
    cout << n->key << " ";
    inorder(n->right);
}

void preorder(Node* n) {
    if (!n) return;
    cout << n->key << " ";
    preorder(n->left);
    preorder(n->right);
}

int main() {
    Node* root = nullptr;
    int keys[] = {40, 30, 50, 20, 60, 35, 45, 46, 41, 70};
    for (int k : keys) {
        root = insert(root, k);
        cout << "Inserted " << k << " -> preorder: ";
        preorder(root);
        cout << "\n";
    }
    cout << "\nInserting 44 (triggers Right-Left rotation at 40)\n";
    root = insert(root, 44);
    cout << "Preorder after 44: ";
    preorder(root);
    cout << "\n";
    cout << "Inorder (sorted): ";
    inorder(root);
    cout << "\nRoot: " << root->key << ", height: " << root->height << "\n";
    return 0;
}
