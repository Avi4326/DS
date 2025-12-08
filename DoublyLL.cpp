#include <iostream>
using namespace std;

struct DNode {
    int data;
    DNode* prev;
    DNode* next;
    DNode(int x) { data = x; prev = next = NULL; }
};

class DoublyList {
    DNode* head;
    DNode* tail;
public:
    DoublyList() { head = tail = NULL; }

    void insertBegin(int x) {
        DNode* n = new DNode(x);
        n->next = head;
        if (head != NULL) head->prev = n;
        else tail = n;
        head = n;
    }

    void insertEnd(int x) {
        DNode* n = new DNode(x);
        n->prev = tail;
        if (tail != NULL) tail->next = n;
        else head = n;
        tail = n;
    }

    void deleteBegin() {
        if (head == NULL) return;
        DNode* temp = head;
        head = head->next;
        if (head != NULL) head->prev = NULL;
        else tail = NULL;
        delete temp;
    }

    void deleteEnd() {
        if (tail == NULL) return;
        DNode* temp = tail;
        tail = tail->prev;
        if (tail != NULL) tail->next = NULL;
        else head = NULL;
        delete temp;
    }
};
