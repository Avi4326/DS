#include <iostream>
using namespace std;

struct SNode {
    int data;
    SNode* next;
    SNode(int x) { data = x; next = NULL; }
};

class SinglyList {
    SNode* head;
public:
    SinglyList() { head = NULL; }

    void insertBegin(int x) {
        SNode* n = new SNode(x);
        n->next = head;
        head = n;
    }

    void insertAtPos(int x, int pos) {
        if (pos <= 1 || head == NULL) {
            insertBegin(x);
            return;
        }
        SNode* temp = head;
        for (int i = 1; i < pos - 1 && temp->next != NULL; i++)
            temp = temp->next;
        SNode* n = new SNode(x);
        n->next = temp->next;
        temp->next = n;
    }

    void deleteBegin() {
        if (head == NULL) return;
        SNode* temp = head;
        head = head->next;
        delete temp;
    }

    void deleteAtPos(int pos) {
        if (head == NULL || pos <= 1) {
            deleteBegin();
            return;
        }
        SNode* temp = head;
        for (int i = 1; i < pos - 1 && temp->next != NULL; i++)
            temp = temp->next;
        if (temp->next == NULL) return;
        SNode* del = temp->next;
        temp->next = del->next;
        delete del;
    }

    SNode* search(int x) {
        SNode* temp = head;
        while (temp != NULL) {
            if (temp->data == x) return temp;
            temp = temp->next;
        }
        return NULL;
    }
};
