#include <iostream>
using namespace std;

struct CNode {
    int data;
    CNode* next;
    CNode(int x) { data = x; next = NULL; }
};

class CircularList {
    CNode* last;      // points to last node, last->next is first
public:
    CircularList() { last = NULL; }

    void insert(int x) {
        CNode* n = new CNode(x);
        if (last == NULL) {
            last = n;
            last->next = last;
        } else {
            n->next = last->next;
            last->next = n;
            last = n;
        }
    }

    CNode* search(int x) {
        if (last == NULL) return NULL;
        CNode* temp = last->next;
        do {
            if (temp->data == x) return temp;
            temp = temp->next;
        } while (temp != last->next);
        return NULL;
    }

    void remove(int x) {
        if (last == NULL) return;
        CNode* curr = last->next;
        CNode* prev = last;
        do {
            if (curr->data == x) {
                if (curr == last && curr->next == last) {
                    last = NULL;
                } else {
                    if (curr == last) last = prev;
                    prev->next = curr->next;
                }
                delete curr;
                return;
            }
            prev = curr;
            curr = curr->next;
        } while (curr != last->next);
    }
};
