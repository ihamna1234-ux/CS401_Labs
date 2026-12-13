
#include <iostream>
#include <vector>
#include <queue>
#include <random>
#include <iomanip>
#include <functional>
#include <algorithm>
using namespace std;

// CIRCULAR QUEUE
class CircularQueue {
private:
    int arr[5];
    int front = 0;
    int rear = -1;
    int count = 0;

public:
    bool isEmpty() {
        return count == 0;
    }

    bool isFull() {
        return count == 5;
    }

    void enqueue(int value) {
        if (isFull()) {
            cout << "Queue is full!\n";
            return;
        }

        rear = (rear + 1) % 5;
        arr[rear] = value;
        count++;
    }

    void dequeue() {
        if (isEmpty()) {
            cout << "Queue is empty!\n";
            return;
        }

        cout << "Removed: " << arr[front] << endl;
        front = (front + 1) % 5;
        count--;
    }

    void display() {
        for (int i = 0; i < count; i++) {
            cout << arr[(front + i) % 5] << " ";
        }
        cout << endl;
    }
};

struct Truck {
    int id;
    int arrival;
    int priority;
};

// FIFO SIMULATION
double simulateFIFO(vector<Truck> trucks, int bays) {
    vector<int> available(bays, 0);
    double totalWaiting = 0;

    for (Truck t : trucks) {
        int bay = 0;

        for (int i = 1; i < bays; i++) {
            if (available[i] < available[bay])
                bay = i;
        }

        int start = max(t.arrival, available[bay]);

        totalWaiting += start - t.arrival;

        available[bay] = start + 5;
    }

    return totalWaiting / trucks.size();
}

// PRIORITY QUEUE SIMULATION
double simulatePriority(vector<Truck> trucks, int bays) {
    priority_queue<
        Truck, vector<Truck>,
        function<bool(Truck, Truck)>
    > pq([](Truck a, Truck b) {
        if (a.priority == b.priority)
            return a.arrival > b.arrival;

        return a.priority < b.priority;
    });

    for (Truck t : trucks)
        pq.push(t);

    vector<int> available(bays, 0);
    double totalWaiting = 0;

    while (!pq.empty()) {
        Truck t = pq.top();
        pq.pop();

        int bay = 0;

        for (int i = 1; i < bays; i++) {
            if (available[i] < available[bay])
                bay = i;
        }

        int start = max(t.arrival, available[bay]);

        totalWaiting += start - t.arrival;

        available[bay] = start + 5;
    }

    return totalWaiting / trucks.size();
}

int main() {

    cout << "===== CIRCULAR QUEUE =====\n";

    CircularQueue q;

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);

    q.display();
    q.dequeue();
    q.display();

    cout << "\n===== SILO SIMULATION =====\n";

    vector<Truck> trucks;
    mt19937 rng(42);
    uniform_int_distribution<int> arrivalDist(0, 3);
    uniform_int_distribution<int> priorityDist(1, 3);

    int arrival = 0;

    for (int i = 1; i <= 30; i++) {
        arrival += arrivalDist(rng);

        trucks.push_back({i, arrival, priorityDist(rng)});
    }

    cout << fixed << setprecision(2);

    cout << "\nAverage waiting times:\n";

    for (int bays = 1; bays <= 3; bays++) {
        cout << "\nUnloading Bays: " << bays << endl;

        cout << "FIFO: "
             << simulateFIFO(trucks, bays) << " minutes\n";

        cout << "Priority: "
             << simulatePriority(trucks, bays) << " minutes\n";
    }

    return 0;
}
