
#include <iostream>
#include <unordered_map>
#include <vector>
#include <queue>
#include <string>
#include <cctype>
using namespace std;

struct Contact {
    int id;
    string name;
    string phone;
};

// TRIE NODE
struct TrieNode {
    TrieNode* children[26]{};
    vector<int> contactIDs;
};

// TRIE FOR AUTOCOMPLETE
class Trie {
private:
    TrieNode* root;

    string normalize(string name) {
        string result;

        for (char c : name) {
            if (isalpha(static_cast<unsigned char>(c))) {
                result += static_cast<char>(
                    tolower(static_cast<unsigned char>(c))
                );
            }
        }

        return result;
    }

    void collect(TrieNode* node, vector<int>& results) {
        if (node == nullptr)
            return;

        for (int id : node->contactIDs)
            results.push_back(id);

        for (TrieNode* child : node->children) {
            if (child != nullptr)
                collect(child, results);
        }
    }

    void destroy(TrieNode* node) {
        if (node == nullptr)
            return;

        for (TrieNode* child : node->children)
            destroy(child);

        delete node;
    }

public:
    Trie() {
        root = new TrieNode();
    }

    ~Trie() {
        destroy(root);
    }

    void insert(string name, int id) {
        string key = normalize(name);

        if (key.empty())
            return;

        TrieNode* current = root;

        for (char c : key) {
            int index = c - 'a';

            if (current->children[index] == nullptr)
                current->children[index] = new TrieNode();

            current = current->children[index];
        }

        current->contactIDs.push_back(id);
    }

    vector<int> autocomplete(string prefix) {
        string key = normalize(prefix);
        vector<int> results;

        if (key.empty())
            return results;

        TrieNode* current = root;

        for (char c : key) {
            int index = c - 'a';

            if (current->children[index] == nullptr)
                return results;

            current = current->children[index];
        }

        collect(current, results);
        return results;
    }
};

// CONTACT DIRECTORY
class ContactDirectory {
private:
    unordered_map<int, Contact> contacts;
    Trie nameTrie;

    // Priority queue: newest timestamp first
    priority_queue<pair<int, int>> recentContacts;

    int timestamp = 0;

public:
    void addContact(int id, string name, string phone) {
        if (contacts.find(id) != contacts.end()) {
            cout << "This ID already exists.\n";
            return;
        }

        Contact c = {id, name, phone};

        contacts[id] = c;
        nameTrie.insert(name, id);

        timestamp++;
        recentContacts.push({timestamp, id});

        cout << "Contact added successfully.\n";
    }

    void searchContact(int id) {
        auto it = contacts.find(id);

        if (it == contacts.end()) {
            cout << "Contact not found.\n";
            return;
        }

        cout << "\nContact Found:\n";
        cout << "ID: " << it->second.id << endl;
        cout << "Name: " << it->second.name << endl;
        cout << "Phone: " << it->second.phone << endl;
    }

    void autocomplete(string prefix) {
        vector<int> results = nameTrie.autocomplete(prefix);

        if (results.empty()) {
            cout << "No matching contacts found.\n";
            return;
        }

        cout << "\nMatching Contacts:\n";

        for (int id : results) {
            if (contacts.find(id) != contacts.end())
                cout << contacts[id].name
                     << " (ID: " << id << ")\n";
        }
    }

    void displayRecent() {
        if (recentContacts.empty()) {
            cout << "No contacts available.\n";
            return;
        }

        priority_queue<pair<int, int>> temp = recentContacts;

        cout << "\nRecently Added Contacts:\n";

        while (!temp.empty()) {
            int id = temp.top().second;
            temp.pop();

            cout << contacts[id].name
                 << " (ID: " << id << ")\n";
        }
    }

    void displayAll() {
        if (contacts.empty()) {
            cout << "No contacts available.\n";
            return;
        }

        cout << "\nAll Contacts:\n";

        for (const auto& entry : contacts) {
            cout << "ID: " << entry.second.id
                 << " | Name: " << entry.second.name
                 << " | Phone: " << entry.second.phone << endl;
        }
    }
};

int main() {
    ContactDirectory directory;
    int choice, id;
    string name, phone, prefix, input;

    do {
        cout << "\n===== CONTACT DIRECTORY =====\n";
        cout << "1. Add Contact\n";
        cout << "2. Search Contact by ID\n";
        cout << "3. Autocomplete by Name\n";
        cout << "4. Display Recently Added Contacts\n";
        cout << "5. Display All Contacts\n";
        cout << "0. Exit\n";

        cout << "Enter choice: ";
        getline(cin, input);

        try {
            choice = stoi(input);
        }
        catch (...) {
            cout << "Please enter a valid number.\n";
            continue;
        }

        switch (choice) {
            case 1:
                cout << "Enter ID: ";
                getline(cin, input);

                try {
                    id = stoi(input);
                }
                catch (...) {
                    cout << "Invalid ID.\n";
                    break;
                }

                cout << "Enter Name: ";
                getline(cin, name);

                cout << "Enter Phone: ";
                getline(cin, phone);

                if (name.empty() || phone.empty()) {
                    cout << "Name and phone cannot be empty.\n";
                    break;
                }

                directory.addContact(id, name, phone);
                break;

            case 2:
                cout << "Enter ID to search: ";
                getline(cin, input);

                try {
                    id = stoi(input);
                }
                catch (...) {
                    cout << "Invalid ID.\n";
                    break;
                }

                directory.searchContact(id);
                break;

            case 3:
                cout << "Enter name prefix: ";
                getline(cin, prefix);

                directory.autocomplete(prefix);
                break;

            case 4:
                directory.displayRecent();
                break;

            case 5:
                directory.displayAll();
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

