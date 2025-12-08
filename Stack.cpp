#include <iostream>
#include <stack>
using namespace std;

int applyOp(int a, int b, char op) {
    if (op == '+') return a + b;
    if (op == '-') return a - b;
    if (op == '*') return a * b;
    if (op == '/') return a / b;
    return 0;
}

int evalPostfix(string exp) {
    stack<int> s;
    for (int i = 0; i < exp.length(); i++) {
        char ch = exp[i];
        if (ch >= '0' && ch <= '9')
            s.push(ch - '0');
        else {
            int b = s.top(); s.pop();
            int a = s.top(); s.pop();
            s.push(applyOp(a, b, ch));
        }
    }
    return s.top();
}

int evalPrefix(string exp) {
    stack<int> s;
    for (int i = exp.length() - 1; i >= 0; i--) {
        char ch = exp[i];
        if (ch >= '0' && ch <= '9')
            s.push(ch - '0');
        else {
            int a = s.top(); s.pop();
            int b = s.top(); s.pop();
            s.push(applyOp(a, b, ch));
        }
    }
    return s.top();
}

int main() {
    string postfix = "23*54*+9-";
    string prefix  = "-+*23*549";

    cout << "Postfix result: " << evalPostfix(postfix) << endl;
    cout << "Prefix result : " << evalPrefix(prefix) << endl;

    return 0;
}
