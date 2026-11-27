#include <iostream>
#include <algorithm>
using namespace std;

class Node {
public:
    int data, height;
    Node *left, *right;
    Node(int val) : data(val), height(1), left(NULL), right(NULL) {}
};

class AVL {
    Node* root;

    int height(Node* n) { return n ? n->height : 0; }
    int getBalance(Node* n) { return n ? height(n->left) - height(n->right) : 0; }

    Node* rightRotate(Node* y) {
        Node* x = y->left;
        Node* T2 = x->right;
        x->right = y;
        y->left = T2;
        y->height = max(height(y->left), height(y->right)) + 1;
        x->height = max(height(x->left), height(x->right)) + 1;
        return x;
    }

    Node* leftRotate(Node* x) {
        Node* y = x->right;
        Node* T2 = y->left;
        y->left = x;
        x->right = T2;
        x->height = max(height(x->left), height(x->right)) + 1;
        y->height = max(height(y->left), height(y->right)) + 1;
        return y;
    }

    Node* insertRec(Node* node, int key) {
        if (!node) return new Node(key);
        if (key < node->data) node->left = insertRec(node->left, key);
        else if (key > node->data) node->right = insertRec(node->right, key);
        else return node;

        node->height = 1 + max(height(node->left), height(node->right));
        int balance = getBalance(node);

        if (balance > 1 && key < node->left->data) return rightRotate(node);
        if (balance < -1 && key > node->right->data) return leftRotate(node);
        if (balance > 1 && key > node->left->data) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
        if (balance < -1 && key < node->right->data) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }
        return node;
    }

    void inorder(Node* node) {
        if (node) {
            inorder(node->left);
            cout << node->data << " ";
            inorder(node->right);
        }
    }

public:
    AVL() : root(NULL) {}
    void insert(int key) { root = insertRec(root, key); }
    void inorder() { inorder(root); cout << "\n"; }
};

int main() {
    AVL avl;
    int choice, val;
    do {
        cout << "\n--- AVL Tree Menu ---\n";
        cout << "1. Insert\n2. Display (Inorder)\n3. Exit\nEnter choice: ";
        cin >> choice;
        switch (choice) {
            case 1: cout << "Enter value: "; cin >> val; avl.insert(val); break;
            case 2: cout << "Inorder Traversal: "; avl.inorder(); break;
            case 3: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 3);
    return 0;
}
