#include <iostream>
#include <stack>
#include <string> // string aur getline ke liye zaroori header
using namespace std;

bool isBalanced(string str) {
    stack<char> s;

    // Purane aur naye har compiler par chalne wala standard loop
    for (int i = 0; i < str.length(); i++) {
        char ch = str[i];

        if (ch == '(' || ch == '[' || ch == '{') {
            s.push(ch);
        }
        else if (ch == ')' || ch == ']' || ch == '}') {
            if (s.empty())
                return false;

            char top = s.top();
            s.pop();

            if (ch == ')' && top != '(') return false;
            if (ch == ']' && top != '[') return false;
            if (ch == '}' && top != '{') return false;
        }
    }
    return s.empty();
}

int main() {
    string str;
    cout << "Enter brackets or expression: ";
    getline(cin, str); // Spaces wali poori expression read karne ke liye

    if (isBalanced(str))
        cout << "Balanced" << endl;
    else
        cout << "Not Balanced" << endl;

    return 0;
}

