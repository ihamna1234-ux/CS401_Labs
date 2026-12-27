
#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <random>
#include <functional>
using namespace std;

// MAX HEAP
class MaxHeap {
private:
    vector<int> heap;

    void siftUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;

            if (heap[parent] >= heap[index])
                break;

            swap(heap[parent], heap[index]);
            index = parent;
        }
    }

    void siftDown(int index, int size) {
        while (true) {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int largest = index;

            if (left < size && heap[left] > heap[largest])
                largest = left;

            if (right < size && heap[right] > heap[largest])
                largest = right;

            if (largest == index)
                break;

            swap(heap[index], heap[largest]);
            index = largest;
        }
    }

public:
    void insert(int value) {
        heap.push_back(value);
        siftUp(heap.size() - 1);
    }

    int extractMax() {
        if (heap.empty())
            return -1;

        int result = heap[0];

        heap[0] = heap.back();
        heap.pop_back();

        if (!heap.empty())
            siftDown(0, heap.size());

        return result;
    }

    void display() {
        for (int value : heap)
            cout << value << " ";

        cout << endl;
    }

    bool empty() {
        return heap.empty();
    }
};

// BUILD MAX HEAP
void buildHeap(vector<int>& a) {
    int n = a.size();

    for (int i = n / 2 - 1; i >= 0; i--) {
        int current = i;

        while (true) {
            int left = 2 * current + 1;
            int right = 2 * current + 2;
            int largest = current;

            if (left < n && a[left] > a[largest])
                largest = left;

            if (right < n && a[right] > a[largest])
                largest = right;

            if (largest == current)
                break;

            swap(a[current], a[largest]);
            current = largest;
        }
    }
}

// HEAP SORT
void heapSort(vector<int>& a) {
    buildHeap(a);

    for (int i = a.size() - 1; i > 0; i--) {
        swap(a[0], a[i]);

        int current = 0;

        while (true) {
            int left = 2 * current + 1;
            int right = 2 * current + 2;
            int largest = current;

            if (left < i && a[left] > a[largest])
                largest = left;

            if (right < i && a[right] > a[largest])
                largest = right;

            if (largest == current)
                break;

            swap(a[current], a[largest]);
            current = largest;
        }
    }
}

// FIND TOP 10 LARGEST NUMBERS
vector<int> findTop10(const vector<int>& numbers) {
    priority_queue<int, vector<int>, greater<int>> minHeap;

    for (int value : numbers) {
        if (minHeap.size() < 10) {
            minHeap.push(value);
        }
        else if (value > minHeap.top()) {
            minHeap.pop();
            minHeap.push(value);
        }
    }

    vector<int> result;

    while (!minHeap.empty()) {
        result.push_back(minHeap.top());
        minHeap.pop();
    }

    reverse(result.begin(), result.end());
    return result;
}

// TASK SCHEDULING USING MIN PRIORITY QUEUE
void taskScheduling() {
    priority_queue<int, vector<int>, greater<int>> tasks;

    tasks.push(4);
    tasks.push(2);
    tasks.push(5);
    tasks.push(1);
    tasks.push(3);

    cout << "\nTasks executed by priority:\n";

    while (!tasks.empty()) {
        cout << "Task priority: " << tasks.top() << endl;
        tasks.pop();
    }
}

int main() {
    int choice;
    MaxHeap h;

    do {
        cout << "\n===== HEAPS AND HEAP SORT =====\n";
        cout << "1. Insert into Max Heap\n";
        cout << "2. Extract Maximum\n";
        cout << "3. Display Max Heap\n";
        cout << "4. Build Heap\n";
        cout << "5. Heap Sort\n";
        cout << "6. Find Top 10 Largest Numbers\n";
        cout << "7. Min Priority Queue Scheduling\n";
        cout << "0. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                int value;
                cout << "Enter value: ";
                cin >> value;
                h.insert(value);
                cout << "Value inserted.\n";
                break;
            }

            case 2:
                if (h.empty())
                    cout << "Heap is empty.\n";
                else
                    cout << "Maximum: " << h.extractMax() << endl;
                break;

            case 3:
                cout << "Max Heap: ";
                h.display();
                break;

            case 4: {
                vector<int> a = {4, 10, 3, 5, 1};
                buildHeap(a);

                cout << "Built Max Heap: ";
                for (int x : a) cout << x << " ";
                cout << endl;
                break;
            }

            case 5: {
                vector<int> a = {12, 11, 13, 5, 6, 7};
                heapSort(a);

                cout << "Sorted Array: ";
                for (int x : a) cout << x << " ";

                cout << "\nVerified: "
                     << (is_sorted(a.begin(), a.end()) ? "Yes" : "No")
                     << endl;
                break;
            }

            case 6: {
                vector<int> numbers(1000000);
                mt19937 gen(42);
                uniform_int_distribution<int> dist(1, 10000000);

                for (int& x : numbers)
                    x = dist(gen);

                vector<int> top = findTop10(numbers);

                cout << "Top 10 largest values:\n";
                for (int x : top) cout << x << " ";

                cout << "\nVerified using full sorting: ";

                vector<int> sorted = numbers;
                sort(sorted.begin(), sorted.end());

                cout << (top == vector<int>(sorted.end() - 10, sorted.end())
                         ? "Yes" : "No") << endl;
                break;
            }

            case 7:
                taskScheduling();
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

