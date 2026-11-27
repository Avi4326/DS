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
class Queue {
    Node<T>* front;
    Node<T>* rear;
public:
    Queue() : front(NULL), rear(NULL) {}

    void enqueue(T val) {
        Node<T>* n = new Node<T>(val);
        if (!rear) front = rear = n;
        else { rear->next = n; rear = n; }
        cout << "Enqueued " << val << ".\n";
    }

    void dequeue() {
        if (!front) { cout << "Queue empty!\n"; return; }
        Node<T>* temp = front;
        cout << "Dequeued " << front->data << ".\n";
        front = front->next;
        if (!front) rear = NULL;
        delete temp;
    }

    void display() {
        if (!front) { cout << "Queue empty!\n"; return; }
        for (Node<T>* t = front; t; t = t->next) cout << t->data << " -> ";
        cout << "NULL\n";
    }
};

int main() {
    Queue<int> q;
    int choice, val;
    do {
        cout << "\n--- Queue Menu ---\n";
        cout << "1. Enqueue\n2. Dequeue\n3. Display\n4. Exit\nEnter choice: ";
        cin >> choice;
        switch (choice) {
            case 1: cout << "Enter value: "; cin >> val; q.enqueue(val); break;
            case 2: q.dequeue(); break;
            case 3: q.display(); break;
            case 4: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 4);
    return 0;
}
