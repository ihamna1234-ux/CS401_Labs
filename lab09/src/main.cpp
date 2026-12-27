
#include <iostream>
#include <algorithm>
using namespace std;

struct Node {
    int data;
    int height;
    Node* left;
    Node* right;

    Node(int value) {
        data = value;
        height = 1;
        left = nullptr;
        right = nullptr;
    }
};

class AVL {
private:
    Node* root;

    int getHeight(Node* node) {
        if (node == nullptr)
            return 0;

        return node->height;
    }

    int getBalance(Node* node) {
        if (node == nullptr)
            return 0;

        return getHeight(node->left) - getHeight(node->right);
    }

    void updateHeight(Node* node) {
        node->height = 1 + max(
            getHeight(node->left),
            getHeight(node->right)
        );
    }

    // Right rotation (LL case)
    Node* rotateRight(Node* y) {
        Node* x = y->left;
        Node* temp = x->right;

        x->right = y;
        y->left = temp;

        updateHeight(y);
        updateHeight(x);

        return x;
    }

    // Left rotation (RR case)
    Node* rotateLeft(Node* x) {
        Node* y = x->right;
        Node* temp = y->left;

        y->left = x;
        x->right = temp;

        updateHeight(x);
        updateHeight(y);

        return y;
    }

    Node* insert(Node* node, int value) {
        if (node == nullptr)
            return new Node(value);

        if (value < node->data)
            node->left = insert(node->left, value);
        else if (value > node->data)
            node->right = insert(node->right, value);
        else
            return node;

        updateHeight(node);

        int balance = getBalance(node);

        // LL case
        if (balance > 1 && value < node->left->data)
            return rotateRight(node);

        // RR case
        if (balance < -1 && value > node->right->data)
            return rotateLeft(node);

        // LR case
        if (balance > 1 && value > node->left->data) {
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }

        // RL case
        if (balance < -1 && value < node->right->data) {
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }

        return node;
    }

    bool search(Node* node, int value) {
        if (node == nullptr)
            return false;

        if (node->data == value)
            return true;

        if (value < node->data)
            return search(node->left, value);

        return search(node->right, value);
    }

    void inorder(Node* node) {
        if (node == nullptr)
            return;

        inorder(node->left);
        cout << node->data << " ";
        inorder(node->right);
    }

    bool isBalanced(Node* node) {
        if (node == nullptr)
            return true;

        int balance = getBalance(node);

        if (balance > 1 || balance < -1)
            return false;

        return isBalanced(node->left) &&
               isBalanced(node->right);
    }

    void destroy(Node* node) {
        if (node == nullptr)
            return;

        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    AVL() {
        root = nullptr;
    }

    ~AVL() {
        destroy(root);
    }

    void insert(int value) {
        root = insert(root, value);
    }

    bool search(int value) {
        return search(root, value);
    }

    void display() {
        cout << "Inorder: ";
        inorder(root);
        cout << endl;
    }

    void displayHeight() {
        cout << "Tree Height: " << getHeight(root) << endl;
    }

    void checkBalance() {
        if (isBalanced(root))
            cout << "AVL tree is balanced.\n";
        else
            cout << "AVL tree is NOT balanced.\n";
    }
};

int main() {
    AVL tree;
    int choice, value;

    do {
        cout << "\n===== AVL TREE =====\n";
        cout << "1. Insert\n";
        cout << "2. Search\n";
        cout << "3. Display Inorder\n";
        cout << "4. Display Height\n";
        cout << "5. Check Balance\n";
        cout << "0. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter value: ";
                cin >> value;
                tree.insert(value);
                cout << "Value inserted.\n";
                break;

            case 2:
                cout << "Enter value to search: ";
                cin >> value;

                if (tree.search(value))
                    cout << "Value found!\n";
                else
                    cout << "Value not found.\n";
                break;

            case 3:
                tree.display();
                break;

            case 4:
                tree.displayHeight();
                break;

            case 5:
                tree.checkBalance();
                break;

            case 0:
                cout << "Program ended.\n";
                break;

            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 0);

    return 0;
}
