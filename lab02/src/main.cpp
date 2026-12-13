
#include <iostream>
#include <vector>
#include <stack>
#include <string>
#include <sstream>
using namespace std;

// ARRAY STACK
template <typename T>
class ArrayStack {
private:
    vector<T> data;

public:
    void push(T value) {
        data.push_back(value);
    }

    void pop() {
        if (!isEmpty())
            data.pop_back();
    }

    T top() {
        return data.back();
    }

    bool isEmpty() {
        return data.empty();
    }
};

// LINKED STACK
template <typename T>
class LinkedStack {
private:
    struct Node {
        T data;
        Node* next;

        Node(T value) {
            data = value;
            next = nullptr;
        }
    };

    Node* head = nullptr;

public:
    void push(T value) {
        Node* newNode = new Node(value);
        newNode->next = head;
        head = newNode;
    }

    void pop() {
        if (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    T top() {
        return head->data;
    }

    bool isEmpty() {
        return head == nullptr;
    }

    ~LinkedStack() {
        while (!isEmpty())
            pop();
    }
};

// BALANCED BRACKETS
bool balanced(string expression) {
    stack<char> st;

    for (char c : expression) {
        if (c == '(' || c == '{' || c == '[') {
            st.push(c);
        }
        else if (c == ')' || c == '}' || c == ']') {
            if (st.empty())
                return false;

            char opening = st.top();
            st.pop();

            if ((c == ')' && opening != '(') ||
                (c == '}' && opening != '{') ||
                (c == ']' && opening != '['))
                return false;
        }
    }

    return st.empty();
}

// OPERATOR PRECEDENCE
int precedence(char op) {
    if (op == '^') return 3;
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

// INFIX TO POSTFIX
string infixToPostfix(string expression) {
    stack<char> st;
    string result;
    stringstream ss(expression);
    string token;

    while (ss >> token) {
        if (isdigit(token[0])) {
            result += token + " ";
        }
        else if (token == "(") {
            st.push('(');
        }
        else if (token == ")") {
            while (!st.empty() && st.top() != '(') {
                result += st.top();
                result += " ";
                st.pop();
            }
            if (!st.empty())
                st.pop();
        }
        else {
            while (!st.empty() && st.top() != '(' &&
                   precedence(st.top()) >= precedence(token[0])) {
                result += st.top();
                result += " ";
                st.pop();
            }
            st.push(token[0]);
        }
    }

    while (!st.empty()) {
        result += st.top();
        result += " ";
        st.pop();
    }

    return result;
}

// POSTFIX EVALUATION
int evaluatePostfix(string expression) {
    stack<int> st;
    stringstream ss(expression);
    string token;

    while (ss >> token) {
        if (isdigit(token[0])) {
            st.push(stoi(token));
        }
        else {
            int b = st.top();
            st.pop();

            int a = st.top();
            st.pop();

            switch (token[0]) {
                case '+': st.push(a + b); break;
                case '-': st.push(a - b); break;
                case '*': st.push(a * b); break;
                case '/': st.push(a / b); break;
            }
        }
    }

    return st.top();
}

// SIMPLE UNDO FEATURE
void undoEditor() {
    stack<string> history;
    string text = "";

    history.push(text);

    text += "Hello ";
    history.push(text);

    text += "World";
    history.push(text);

    cout << "\nBefore Undo: " << text << endl;

    history.pop();
    text = history.top();

    cout << "After Undo: " << text << endl;
}

int main() {

    cout << "===== ARRAY STACK =====\n";

    ArrayStack<int> s;
    s.push(10);
    s.push(20);
    s.push(30);

    cout << "Top: " << s.top() << endl;
    s.pop();
    cout << "After Pop: " << s.top() << endl;

    cout << "\n===== LINKED STACK =====\n";

    LinkedStack<int> ls;
    ls.push(100);
    ls.push(200);

    cout << "Top: " << ls.top() << endl;
    ls.pop();
    cout << "After Pop: " << ls.top() << endl;

    cout << "\n===== BRACKET MATCHING =====\n";

    cout << "({[]}) : "
         << (balanced("({[]})") ? "Balanced" : "Not Balanced") << endl;

    cout << "({[}) : "
         << (balanced("({[})") ? "Balanced" : "Not Balanced") << endl;

    cout << "\n===== INFIX TO POSTFIX =====\n";

    string infix = "3 + 4 * 2";
    string postfix = infixToPostfix(infix);

    cout << "Infix: " << infix << endl;
    cout << "Postfix: " << postfix << endl;
    cout << "Result: " << evaluatePostfix(postfix) << endl;

    cout << "\n===== UNDO FEATURE =====\n";
    undoEditor();

    return 0;
}
