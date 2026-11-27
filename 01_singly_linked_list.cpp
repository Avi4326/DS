#include <iostream>
using namespace std;

template <class T>
class Node {
public:
    T data;
    Node<T>* next;
    Node(T val) : data(val), next(NULL) {}
};

template <class T>
class SinglyLinkedList {
    Node<T>* head;
public:
    SinglyLinkedList() : head(NULL) {}

    void insertHead(T val) {
        Node<T>* n = new Node<T>(val);
        n->next = head;
        head = n;
    }

    void insertPosition(T val, int pos) {
        if (pos < 1) { cout << "Invalid position!\n"; return; }
        if (pos == 1) { insertHead(val); return; }
        Node<T>* n = new Node<T>(val);
        Node<T>* temp = head;
        for (int i = 1; temp && i < pos - 1; i++) temp = temp->next;
        if (!temp) { cout << "Position exceeds list size!\n"; delete n; return; }
        n->next = temp->next;
        temp->next = n;
    }

    void deleteHead() {
        if (!head) { cout << "List empty!\n"; return; }
        Node<T>* temp = head;
        head = head->next;
        delete temp;
    }

    void deletePosition(int pos) {
        if (pos < 1 || !head) { cout << "Invalid position!\n"; return; }
        if (pos == 1) { deleteHead(); return; }
        Node<T>* temp = head;
        for (int i = 1; temp && i < pos - 1; i++) temp = temp->next;
        if (!temp || !temp->next) { cout << "Position exceeds list size!\n"; return; }
        Node<T>* delNode = temp->next;
        temp->next = delNode->next;
        delete delNode;
    }

    void searchElement(T val) {
        Node<T>* temp = head;
        int pos = 1;
        while (temp) {
            if (temp->data == val) {
                cout << val << " found at position " << pos << "\n";
                return;
            }
            temp = temp->next;
            pos++;
        }
        cout << "Element not found\n";
    }

    void traverse() {
        if (!head) { cout << "List empty!\n"; return; }
        for (Node<T>* t = head; t; t = t->next) cout << t->data << " -> ";
        cout << "NULL\n";
    }
};

int main() {
    SinglyLinkedList<int> s;
    s.insertHead(10);
    s.insertHead(20);
    s.insertPosition(15, 2);
    s.traverse();
    s.searchElement(10);
    return 0;
}
