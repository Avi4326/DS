#include <iostream>
using namespace std;

template <typename T>
class Node {
public:
    T data;
    Node<T>* next;
    Node(T val) : data(val), next(NULL) {}
};

template <typename T>
class CircularLinkedList {
    Node<T>* head;
public:
    CircularLinkedList() : head(NULL) {}

    void insert(T val) {
        Node<T>* newNode = new Node<T>(val);
        if (!head) {
            head = newNode;
            head->next = head;
        } else {
            Node<T>* temp = head;
            while (temp->next != head) temp = temp->next;
            temp->next = newNode;
            newNode->next = head;
        }
        cout << "Inserted " << val << " successfully.\n";
    }

    void remove(T val) {
        if (!head) { cout << "List empty!\n"; return; }
        Node<T>* curr = head;
        Node<T>* prev = NULL;
        do {
            if (curr->data == val) {
                if (curr == head && curr->next == head) {
                    delete curr; head = NULL;
                } else if (curr == head) {
                    Node<T>* tail = head;
                    while (tail->next != head) tail = tail->next;
                    tail->next = head->next;
                    head = head->next;
                    delete curr;
                } else {
                    prev->next = curr->next;
                    delete curr;
                }
                cout << "Deleted " << val << ".\n";
                return;
            }
            prev = curr;
            curr = curr->next;
        } while (curr != head);
        cout << val << " not found.\n";
    }

    void search(T val) {
        if (!head) { cout << "List empty!\n"; return; }
        Node<T>* temp = head;
        int pos = 1;
        do {
            if (temp->data == val) {
                cout << val << " found at position " << pos << ".\n";
                return;
            }
            temp = temp->next;
            pos++;
        } while (temp != head);
        cout << val << " not found.\n";
    }

    void traverse() {
        if (!head) { cout << "List empty!\n"; return; }
        Node<T>* temp = head;
        do {
            cout << temp->data << " -> ";
            temp = temp->next;
        } while (temp != head);
        cout << "(head)\n";
    }
};

int main() {
    CircularLinkedList<int> cll;
    int choice, val;
    do {
        cout << "\n--- Circular Linked List Menu ---\n";
        cout << "1. Insert\n2. Remove\n3. Search\n4. Display\n5. Exit\nEnter choice: ";
        cin >> choice;
        switch (choice) {
            case 1: cout << "Enter value: "; cin >> val; cll.insert(val); break;
            case 2: cout << "Enter value to delete: "; cin >> val; cll.remove(val); break;
            case 3: cout << "Enter value to search: "; cin >> val; cll.search(val); break;
            case 4: cll.traverse(); break;
            case 5: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 5);
    return 0;
}
