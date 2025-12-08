#include <iostream>
using namespace std;

struct BSTNode {
    int data;
    BSTNode *left, *right;
    BSTNode(int x) { data = x; left = right = NULL; }
};

class BST {
    BSTNode* root;

    BSTNode* insertNode(BSTNode* node, int x) {
        if (node == NULL) return new BSTNode(x);
        if (x < node->data) node->left = insertNode(node->left, x);
        else if (x > node->data) node->right = insertNode(node->right, x);
        return node;
    }

    BSTNode* searchNode(BSTNode* node, int x) {
        if (node == NULL || node->data == x) return node;
        if (x < node->data) return searchNode(node->left, x);
        else return searchNode(node->right, x);
    }

    BSTNode* minNode(BSTNode* node) {
        while (node && node->left) node = node->left;
        return node;
    }

    BSTNode* deleteNode(BSTNode* node, int x) {
        if (node == NULL) return NULL;
        if (x < node->data) node->left = deleteNode(node->left, x);
        else if (x > node->data) node->right = deleteNode(node->right, x);
        else {
            if (node->left == NULL) {
                BSTNode* r = node->right;
                delete node;
                return r;
            } else if (node->right == NULL) {
                BSTNode* l = node->left;
                delete node;
                return l;
            } else {
                BSTNode* succ = minNode(node->right);
                node->data = succ->data;
                node->right = deleteNode(node->right, succ->data);
            }
        }
        return node;
    }

    void preorder(BSTNode* node) {
        if (!node) return;
        cout << node->data << " ";
        preorder(node->left);
        preorder(node->right);
    }

    void inorder(BSTNode* node) {
        if (!node) return;
        inorder(node->left);
        cout << node->data << " ";
        inorder(node->right);
    }

    void postorder(BSTNode* node) {
        if (!node) return;
        postorder(node->left);
        postorder(node->right);
        cout << node->data << " ";
    }

public:
    BST() { root = NULL; }

    void insert(int x) { root = insertNode(root, x); }
    void remove(int x) { root = deleteNode(root, x); }
    BSTNode* search(int x) { return searchNode(root, x); }
    void preorder() { preorder(root); }
    void inorder() { inorder(root); }
    void postorder() { postorder(root); }
};
