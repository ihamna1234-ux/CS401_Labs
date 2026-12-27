
#include <iostream>
#include <queue>
using namespace std;

struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int value) {
        data = value;
        left = nullptr;
        right = nullptr;
    }
};

class BST {
private:
    Node* root;

    // Insert a new value
    Node* insert(Node* node, int value) {
        if (node == nullptr) {
            return new Node(value);
        }

        if (value < node->data) {
            node->left = insert(node->left, value);
        }
        else if (value > node->data) {
            node->right = insert(node->right, value);
        }

        return node;
    }

    // Search for a value
    bool search(Node* node, int value) {
        if (node == nullptr) {
            return false;
        }

        if (node->data == value) {
            return true;
        }

        if (value < node->data) {
            return search(node->left, value);
        }

        return search(node->right, value);
    }

    // Find the smallest value
    Node* findMin(Node* node) {
        while (node->left != nullptr) {
            node = node->left;
        }
        return node;
    }

    // Delete a value
    Node* deleteNode(Node* node, int value) {
        if (node == nullptr) {
            return nullptr;
        }

        if (value < node->data) {
            node->left = deleteNode(node->left, value);
        }
        else if (value > node->data) {
            node->right = deleteNode(node->right, value);
        }
        else {
            // Case 1: No children (leaf node)
            if (node->left == nullptr &&
                node->right == nullptr) {
                delete node;
                return nullptr;
            }

            // Case 2: Only one child
            if (node->left == nullptr) {
                Node* temp = node->right;
                delete node;
                return temp;
            }

            if (node->right == nullptr) {
                Node* temp = node->left;
                delete node;
                return temp;
            }

            // Case 3: Two children
            Node* temp = findMin(node->right);
            node->data = temp->data;
            node->right = deleteNode(node->right, temp->data);
        }

        return node;
    }

    // Inorder: Left, Root, Right
    void inorder(Node* node) {
        if (node == nullptr) return;

        inorder(node->left);
        cout << node->data << " ";
        inorder(node->right);
    }

    // Preorder: Root, Left, Right
    void preorder(Node* node) {
        if (node == nullptr) return;

        cout << node->data << " ";
        preorder(node->left);
        preorder(node->right);
    }

    // Postorder: Left, Right, Root
    void postorder(Node* node) {
        if (node == nullptr) return;

        postorder(node->left);
        postorder(node->right);
        cout << node->data << " ";
    }

    // Calculate height
    int height(Node* node) {
        if (node == nullptr) return 0;

        int leftHeight = height(node->left);
        int rightHeight = height(node->right);

        return 1 + max(leftHeight, rightHeight);
    }

    // Count nodes
    int countNodes(Node* node) {
        if (node == nullptr) return 0;

        return 1 + countNodes(node->left)
                 + countNodes(node->right);
    }

    // Level order traversal
    void levelOrder(Node* node) {
        if (node == nullptr) return;

        queue<Node*> q;
        q.push(node);

        while (!q.empty()) {
            Node* current = q.front();
            q.pop();

            cout << current->data << " ";

            if (current->left != nullptr) {
                q.push(current->left);
            }

            if (current->right != nullptr) {
                q.push(current->right);
            }
        }
    }

    // Free memory
    void destroy(Node* node) {
        if (node == nullptr) return;

        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BST() {
        root = nullptr;
    }

    ~BST() {
        destroy(root);
    }

    void insert(int value) {
        root = insert(root, value);
    }

    bool search(int value) {
        return search(root, value);
    }

    void deleteValue(int value) {
        root = deleteNode(root, value);
    }

    void displayTraversals() {
        cout << "\nInorder: ";
        inorder(root);

        cout << "\nPreorder: ";
        preorder(root);

        cout << "\nPostorder: ";
        postorder(root);

        cout << "\nLevel Order: ";
        levelOrder(root);

        cout << endl;
    }

    void displayHeight() {
        cout << "Tree Height: " << height(root) << endl;
    }

    void displayCount() {
        cout << "Total Nodes: " << countNodes(root) << endl;
    }
};

int main() {
    BST tree;
    int choice, value;

    do {
        cout << "\n===== BINARY SEARCH TREE =====\n";
        cout << "1. Insert\n";
        cout << "2. Search\n";
        cout << "3. Delete\n";
        cout << "4. Display Traversals\n";
        cout << "5. Calculate Height\n";
        cout << "6. Count Nodes\n";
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

                if (tree.search(value)) {
                    cout << "Value found!\n";
                }
                else {
                    cout << "Value not found.\n";
                }
                break;

            case 3:
                cout << "Enter value to delete: ";
                cin >> value;

                if (tree.search(value)) {
                    tree.deleteValue(value);
                    cout << "Value deleted.\n";
                }
                else {
                    cout << "Value not found.\n";
                }
                break;

            case 4:
                tree.displayTraversals();
                break;

            case 5:
                tree.displayHeight();
                break;

            case 6:
                tree.displayCount();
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
