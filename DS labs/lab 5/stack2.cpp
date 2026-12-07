#include <iostream>
#include <cctype>
#include <string> // Required header for string and getline
using namespace std;

class Stack {
    struct Node {
        char data;
        Node* next;
    };
    Node* top;

public:
    Stack() { top = NULL; }

    // Destructor: Frees remaining memory when the program ends
    ~Stack() {
        while (!isEmpty()) {
            pop();
        }
    }

    void push(char x) {
        Node* newNode = new Node;
        newNode->data = x;
        newNode->next = top;
        top = newNode;
    }

    char pop() {
        if (top == NULL) return '\0';
        char x = top->data;
        Node* temp = top;
        top = top->next;
        delete temp;
        return x;
    }

    char peek() {
        if (top == NULL) return '\0';
        return top->data;
    }

    bool isEmpty() { return top == NULL; }
};

int priority(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    if (op == '^') return 3;
    return 0;
}

string infixToPostfix(string infix) {
    Stack s;
    string postfix = "";

    // Standard loop compatible with both old and modern compilers
    for (int i = 0; i < infix.length(); i++) {
        char ch = infix[i];

        // Ignore whitespace characters
        if (ch == ' ') continue;

        if (isalnum(ch)) {
            postfix += ch;
        }
        else if (ch == '(') {
            s.push(ch);
        }
        else if (ch == ')') {
            while (!s.isEmpty() && s.peek() != '(')
                postfix += s.pop();
            if (!s.isEmpty()) s.pop(); // Remove '(' from the stack
        }
        else {
            // '^' is right-associative, while other operators are left-associative
            while (!s.isEmpty() && s.peek() != '(' &&
                  (priority(s.peek()) > priority(ch) || 
                  (priority(s.peek()) == priority(ch) && ch != '^'))) {
                postfix += s.pop();
            }
            s.push(ch);
        }
    }

    while (!s.isEmpty()) {
        if (s.peek() != '(') // Skip any unmatched '('
            postfix += s.pop();
        else
            s.pop();
    }

    return postfix;
}

int main() {
    string infix;
    cout << "Enter Infix Expression: ";
    getline(cin, infix); // Reads the entire expression including spaces
    cout << "Postfix Expression: " << infixToPostfix(infix) << endl;
    return 0;
}

