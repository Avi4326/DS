#include <iostream>
#include <algorithm>
#include <cctype>
using namespace std;

class Node {
public:
    char data;
    Node* next;
    Node(char c) : data(c), next(NULL) {}
};

bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/' || c == '^';
}

int precedence(char c) {
    if (c == '^') return 3;
    if (c == '*' || c == '/') return 2;
    if (c == '+' || c == '-') return 1;
    return -1;
}

void push(Node*& top, char c) {
    Node* temp = new Node(c);
    temp->next = top;
    top = temp;
}

char pop(Node*& top) {
    if (!top) return '\0';
    char val = top->data;
    Node* temp = top;
    top = top->next;
    delete temp;
    return val;
}

void infixToPrefix(string exp) {
    reverse(exp.begin(), exp.end());
    Node* top = NULL;
    string result = "";
    for (char c : exp) {
        if (isalnum(static_cast<unsigned char>(c))) result += c;
        else if (c == ')') push(top, c);
        else if (c == '(') {
            while (top && top->data != ')') result += pop(top);
            if (top) pop(top);
        } else if (isOperator(c)) {
            while (top && precedence(top->data) > precedence(c))
                result += pop(top);
            push(top, c);
        }
    }
    while (top) result += pop(top);
    reverse(result.begin(), result.end());
    cout << "Prefix Expression: " << result << endl;
}

int main() {
    string exp;
    cout << "Enter infix expression: ";
    cin >> exp;
    infixToPrefix(exp);
    return 0;
}
