#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node *next, *prev;
    Node(int val) : data(val), next(NULL), prev(NULL) {}
};

class DoublyLinkedList {
    Node *head, *tail;
public:
    DoublyLinkedList() : head(NULL), tail(NULL) {}

    void insertHead(int val) {
        Node* n = new Node(val);
        n->next = head;
        if (head) head->prev = n;
        else tail = n;
        head = n;
        cout << "Inserted " << val << " at beginning.\n";
    }

    void insertTail(int val) {
        if (!head) { insertHead(val); return; }
        Node* n = new Node(val);
        tail->next = n;
        n->prev = tail;
        tail = n;
        cout << "Inserted " << val << " at end.\n";
    }

    void deleteHead() {
        if (!head) { cout << "List empty!\n"; return; }
        Node* temp = head;
        head = head->next;
        if (head) head->prev = NULL;
        else tail = NULL;
        delete temp;
        cout << "Deleted from beginning.\n";
    }

    void deleteTail() {
        if (!tail) { cout << "List empty!\n"; return; }
        Node* temp = tail;
        tail = tail->prev;
        if (tail) tail->next = NULL;
        else head = NULL;
        delete temp;
        cout << "Deleted from end.\n";
    }

    void display() {
        if (!head) { cout << "List empty!\n"; return; }
        for (Node* temp = head; temp; temp = temp->next)
            cout << temp->data << " <-> ";
        cout << "NULL\n";
    }
};

int main() {
    DoublyLinkedList dll;
    int choice, val;
    do {
        cout << "\n--- Doubly Linked List Menu ---\n";
        cout << "1. Insert at beginning\n2. Insert at end\n3. Delete from beginning\n4. Delete from end\n5. Display\n6. Exit\nEnter choice: ";
        cin >> choice;
        switch (choice) {
            case 1: cout << "Enter value: "; cin >> val; dll.insertHead(val); break;
            case 2: cout << "Enter value: "; cin >> val; dll.insertTail(val); break;
            case 3: dll.deleteHead(); break;
            case 4: dll.deleteTail(); break;
            case 5: dll.display(); break;
            case 6: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 6);
    return 0;
}
