
#include <iostream>
using namespace std;

// SINGLY LINKED LIST
class SinglyList {
private:
    struct Node {
        int data;
        Node* next;

        Node(int value) {
            data = value;
            next = nullptr;
        }
    };

    Node* head = nullptr;

    Node* reverseRecursive(Node* node) {
        if (node == nullptr || node->next == nullptr)
            return node;

        Node* newHead = reverseRecursive(node->next);
        node->next->next = node;
        node->next = nullptr;

        return newHead;
    }

public:
    void insertHead(int value) {
        Node* n = new Node(value);
        n->next = head;
        head = n;
    }

    void insertTail(int value) {
        Node* n = new Node(value);

        if (head == nullptr) {
            head = n;
            return;
        }

        Node* temp = head;
        while (temp->next != nullptr)
            temp = temp->next;

        temp->next = n;
    }

    void insertPosition(int value, int position) {
        if (position <= 0) {
            insertHead(value);
            return;
        }

        Node* temp = head;

        for (int i = 0; i < position - 1 && temp != nullptr; i++)
            temp = temp->next;

        if (temp == nullptr)
            return;

        Node* n = new Node(value);
        n->next = temp->next;
        temp->next = n;
    }

    void deleteValue(int value) {
        if (head == nullptr)
            return;

        if (head->data == value) {
            Node* temp = head;
            head = head->next;
            delete temp;
            return;
        }

        Node* temp = head;

        while (temp->next != nullptr &&
               temp->next->data != value)
            temp = temp->next;

        if (temp->next != nullptr) {
            Node* del = temp->next;
            temp->next = del->next;
            delete del;
        }
    }

    bool search(int value) {
        Node* temp = head;

        while (temp != nullptr) {
            if (temp->data == value)
                return true;

            temp = temp->next;
        }

        return false;
    }

    void display() {
        Node* temp = head;

        while (temp != nullptr) {
            cout << temp->data << " -> ";
            temp = temp->next;
        }

        cout << "NULL\n";
    }

    void reverseIterative() {
        Node* previous = nullptr;
        Node* current = head;

        while (current != nullptr) {
            Node* nextNode = current->next;
            current->next = previous;
            previous = current;
            current = nextNode;
        }

        head = previous;
    }

    void reverseRecursive() {
        head = reverseRecursive(head);
    }

    bool detectCycle() {
        Node* slow = head;
        Node* fast = head;

        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;

            if (slow == fast)
                return true;
        }

        return false;
    }

    void mergeSorted(SinglyList& other) {
        Node* a = head;
        Node* b = other.head;
        Node* newHead = nullptr;
        Node* tail = nullptr;

        while (a != nullptr || b != nullptr) {
            int value;

            if (b == nullptr || (a != nullptr && a->data <= b->data)) {
                value = a->data;
                a = a->next;
            }
            else {
                value = b->data;
                b = b->next;
            }

            Node* n = new Node(value);

            if (newHead == nullptr)
                newHead = n;
            else
                tail->next = n;

            tail = n;
        }

        head = newHead;
    }

    ~SinglyList() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

// DOUBLY LINKED LIST WITH SENTINEL NODES
class DoublyList {
private:
    struct Node {
        int data;
        Node* next;
        Node* prev;

        Node(int value = 0) {
            data = value;
            next = nullptr;
            prev = nullptr;
        }
    };

    Node* head;
    Node* tail;

public:
    DoublyList() {
        head = new Node();
        tail = new Node();

        head->next = tail;
        tail->prev = head;
    }

    void insert(int value) {
        Node* n = new Node(value);

        n->next = tail;
        n->prev = tail->prev;

        tail->prev->next = n;
        tail->prev = n;
    }

    void deleteValue(int value) {
        Node* temp = head->next;

        while (temp != tail && temp->data != value)
            temp = temp->next;

        if (temp == tail)
            return;

        temp->prev->next = temp->next;
        temp->next->prev = temp->prev;

        delete temp;
    }

    void display() {
        Node* temp = head->next;

        while (temp != tail) {
            cout << temp->data << " ";
            temp = temp->next;
        }

        cout << endl;
    }

    ~DoublyList() {
        Node* temp = head;

        while (temp != nullptr) {
            Node* nextNode = temp->next;
            delete temp;
            temp = nextNode;
        }
    }
};

// CIRCULAR MUSIC PLAYLIST
class Playlist {
private:
    struct Node {
        string song;
        Node* next;

        Node(string name) {
            song = name;
            next = nullptr;
        }
    };

    Node* tail = nullptr;

public:
    void addSong(string name) {
        Node* n = new Node(name);

        if (tail == nullptr) {
            tail = n;
            tail->next = tail;
        }
        else {
            n->next = tail->next;
            tail->next = n;
            tail = n;
        }
    }

    void playPlaylist() {
        if (tail == nullptr)
            return;

        Node* temp = tail->next;

        do {
            cout << temp->song << " -> ";
            temp = temp->next;
        } while (temp != tail->next);

        cout << "(back to beginning)\n";
    }

    ~Playlist() {
        if (tail == nullptr)
            return;

        Node* current = tail->next;
        tail->next = nullptr;

        while (current != nullptr) {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }
};

int main() {

    cout << "===== SINGLY LINKED LIST =====\n";

    SinglyList list;

    list.insertHead(20);
    list.insertHead(10);
    list.insertTail(30);
    list.insertPosition(25, 2);

    list.display();

    cout << "Search 20: "
         << (list.search(20) ? "Found" : "Not Found") << endl;

    list.deleteValue(25);
    list.display();

    list.reverseIterative();
    cout << "Reversed: ";
    list.display();

    cout << "Cycle detected: "
         << (list.detectCycle() ? "Yes" : "No") << endl;

    cout << "\n===== MERGE SORTED LISTS =====\n";

    SinglyList first;
    SinglyList second;

    first.insertTail(1);
    first.insertTail(3);
    first.insertTail(5);

    second.insertTail(2);
    second.insertTail(4);
    second.insertTail(6);

    first.mergeSorted(second);
    first.display();

    cout << "\n===== DOUBLY LINKED LIST =====\n";

    DoublyList doubly;

    doubly.insert(10);
    doubly.insert(20);
    doubly.insert(30);

    doubly.display();

    doubly.deleteValue(20);
    doubly.display();

    cout << "\n===== CIRCULAR PLAYLIST =====\n";

    Playlist playlist;

    playlist.addSong("Song A");
    playlist.addSong("Song B");
    playlist.addSong("Song C");

    playlist.playPlaylist();

    return 0;
}
