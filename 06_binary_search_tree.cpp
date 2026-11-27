#include <iostream>
using namespace std;

class TreeNode {
public:
    int data;
    TreeNode *left, *right;
    TreeNode(int val) : data(val), left(NULL), right(NULL) {}
};

class BST {
    TreeNode* root;

    TreeNode* insertRec(TreeNode* node, int val) {
        if (!node) return new TreeNode(val);
        if (val < node->data) node->left = insertRec(node->left, val);
        else if (val > node->data) node->right = insertRec(node->right, val);
        return node;
    }

    TreeNode* findMin(TreeNode* node) {
        while (node && node->left) node = node->left;
        return node;
    }

    TreeNode* deleteRec(TreeNode* node, int val) {
        if (!node) return node;
        if (val < node->data) node->left = deleteRec(node->left, val);
        else if (val > node->data) node->right = deleteRec(node->right, val);
        else {
            if (!node->left) {
                TreeNode* temp = node->right;
                delete node;
                return temp;
            } else if (!node->right) {
                TreeNode* temp = node->left;
                delete node;
                return temp;
            }
            TreeNode* temp = findMin(node->right);
            node->data = temp->data;
            node->right = deleteRec(node->right, temp->data);
        }
        return node;
    }

    void inorder(TreeNode* node) {
        if (!node) return;
        inorder(node->left); cout << node->data << " "; inorder(node->right);
    }
    void preorder(TreeNode* node) {
        if (!node) return;
        cout << node->data << " "; preorder(node->left); preorder(node->right);
    }
    void postorder(TreeNode* node) {
        if (!node) return;
        postorder(node->left); postorder(node->right); cout << node->data << " ";
    }

public:
    BST() : root(NULL) {}
    void insert(int val) { root = insertRec(root, val); }
    void remove(int val) { root = deleteRec(root, val); }
    void inorder() { inorder(root); cout << "\n"; }
    void preorder() { preorder(root); cout << "\n"; }
    void postorder() { postorder(root); cout << "\n"; }
};

int main() {
    BST tree;
    int choice, val;
    do {
        cout << "\n--- Binary Search Tree Menu ---\n";
        cout << "1. Insert\n2. Delete\n3. Inorder\n4. Preorder\n5. Postorder\n6. Exit\nEnter choice: ";
        cin >> choice;
        switch (choice) {
            case 1: cout << "Enter value: "; cin >> val; tree.insert(val); break;
            case 2: cout << "Enter value to delete: "; cin >> val; tree.remove(val); break;
            case 3: tree.inorder(); break;
            case 4: tree.preorder(); break;
            case 5: tree.postorder(); break;
            case 6: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 6);
    return 0;
}
