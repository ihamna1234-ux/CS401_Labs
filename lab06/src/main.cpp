
#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>
#include <iomanip>
using namespace std;

const int SIZE = 1009; // Prime table size

// SEPARATE CHAINING
class ChainingTable {
private:
    vector<pair<int, string>> table[SIZE];

public:
    int collisions = 0;

    int hashFunction(int id) {
        return id % SIZE;
    }

    void insert(int id, string name) {
        int index = hashFunction(id);

        if (!table[index].empty())
            collisions++;

        table[index].push_back({id, name});
    }

    string search(int id) {
        int index = hashFunction(id);

        for (auto item : table[index]) {
            if (item.first == id)
                return item.second;
        }

        return "Not Found";
    }

    void display() {
        for (int i = 0; i < SIZE; i++) {
            for (auto item : table[i]) {
                cout << item.first << " : "
                     << item.second << endl;
            }
        }
    }
};

// LINEAR PROBING WITH TOMBSTONES
class LinearProbing {
private:
    struct Entry {
        int id = -1;
        string name = "";
        int status = 0;
        // 0 = Empty
        // 1 = Occupied
        // 2 = Deleted
    };

    vector<Entry> table;

public:
    int collisions = 0;
    int probes = 0;

    LinearProbing(int size) {
        table.resize(size);
    }

    int hashFunction(int id) {
        return id % table.size();
    }

    void insert(int id, string name) {
        int index = hashFunction(id);
        int firstDeleted = -1;

        for (int i = 0; i < table.size(); i++) {
            int position = (index + i) % table.size();
            probes++;

            if (table[position].status == 1 &&
                table[position].id == id) {
                table[position].name = name;
                return;
            }

            if (table[position].status == 2 &&
                firstDeleted == -1) {
                firstDeleted = position;
            }

            if (table[position].status == 0) {
                if (firstDeleted != -1)
                    position = firstDeleted;

                table[position].id = id;
                table[position].name = name;
                table[position].status = 1;
                return;
            }

            collisions++;
        }

        if (firstDeleted != -1) {
            table[firstDeleted].id = id;
            table[firstDeleted].name = name;
            table[firstDeleted].status = 1;
        }
    }

    string search(int id) {
        int index = hashFunction(id);

        for (int i = 0; i < table.size(); i++) {
            int position = (index + i) % table.size();
            probes++;

            if (table[position].status == 0)
                return "Not Found";

            if (table[position].status == 1 &&
                table[position].id == id)
                return table[position].name;
        }

        return "Not Found";
    }

    void remove(int id) {
        int index = hashFunction(id);

        for (int i = 0; i < table.size(); i++) {
            int position = (index + i) % table.size();

            if (table[position].status == 0)
                return;

            if (table[position].status == 1 &&
                table[position].id == id) {
                table[position].status = 2;
                return;
            }
        }
    }
};

// WORD FREQUENCY
void wordFrequency() {
    unordered_map<string, int> words;

    string sentence =
        "data structures are useful and data structures are important "
        "hash tables make searching fast and data is valuable";

    string word = "";

    for (char c : sentence) {
        if (c == ' ') {
            if (!word.empty()) {
                words[word]++;
                word = "";
            }
        }
        else {
            word += c;
        }
    }

    if (!word.empty())
        words[word]++;

    vector<pair<string, int>> result(
        words.begin(), words.end()
    );

    sort(result.begin(), result.end(),
         [](auto a, auto b) {
             return a.second > b.second;
         });

    cout << "\nWord Frequencies:\n";

    for (auto item : result) {
        cout << item.first << " : "
             << item.second << endl;
    }

    cout << "\nTop 10 Words:\n";

    int limit = min(10, (int)result.size());

    for (int i = 0; i < limit; i++) {
        cout << result[i].first << " : "
             << result[i].second << endl;
    }
}

// LOAD FACTOR EXPERIMENT
void loadFactorExperiment() {

    double factors[] = {0.5, 0.7, 0.9};

    cout << "\n===== LOAD FACTOR EXPERIMENT =====\n";

    cout << fixed << setprecision(2);

    for (double factor : factors) {

        int count = SIZE * factor;

        LinearProbing lp(SIZE);

        for (int i = 0; i < count; i++) {
            int id = i * SIZE + (i % 100);
            lp.insert(id, "Student");
        }

        int insertionProbes = lp.probes;

        cout << "\nLoad Factor: " << factor << endl;
        cout << "Items: " << count << endl;
        cout << "Collisions: " << lp.collisions << endl;

        cout << "Average insertion probes: "
             << (double)insertionProbes / count << endl;
    }
}

int main() {

    cout << "===== SEPARATE CHAINING =====\n";

    ChainingTable chain;

    chain.insert(101, "Ali");
    chain.insert(202, "Ahmed");
    chain.insert(303, "Sara");
    chain.insert(104, "Ayesha");

    cout << "Student 202: "
         << chain.search(202) << endl;

    cout << "Collisions: "
         << chain.collisions << endl;

    cout << "\n===== LINEAR PROBING =====\n";

    LinearProbing lp(11);

    lp.insert(101, "Ali");
    lp.insert(112, "Sara");
    lp.insert(123, "Ahmed");

    cout << "Student 112: "
         << lp.search(112) << endl;

    lp.remove(112);

    cout << "After deletion: "
         << lp.search(112) << endl;

    cout << "\n===== WORD FREQUENCY =====\n";

    wordFrequency();

    loadFactorExperiment();

    return 0;
}
