
#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <chrono>
#include <iomanip>
using namespace std;
using namespace chrono;

// MERGE SORT
void merge(vector<int>& arr, int left, int mid, int right) {
    vector<int> temp;

    int i = left;
    int j = mid + 1;

    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j])
            temp.push_back(arr[i++]);
        else
            temp.push_back(arr[j++]);
    }

    while (i <= mid)
        temp.push_back(arr[i++]);

    while (j <= right)
        temp.push_back(arr[j++]);

    for (int k = 0; k < temp.size(); k++)
        arr[left + k] = temp[k];
}

void mergeSort(vector<int>& arr, int left, int right) {
    if (left >= right)
        return;

    int mid = left + (right - left) / 2;

    mergeSort(arr, left, mid);
    mergeSort(arr, mid + 1, right);

    merge(arr, left, mid, right);
}

// QUICK SORT PIVOT TYPES
// 0 = First element
// 1 = Random element
// 2 = Median of three

int choosePivot(vector<int>& arr, int low, int high,
                int type, mt19937& rng) {

    if (type == 0)
        return low;

    if (type == 1) {
        uniform_int_distribution<int> dist(low, high);
        return dist(rng);
    }

    int mid = low + (high - low) / 2;

    if ((arr[low] <= arr[mid] && arr[mid] <= arr[high]) ||
        (arr[high] <= arr[mid] && arr[mid] <= arr[low]))
        return mid;

    if ((arr[mid] <= arr[low] && arr[low] <= arr[high]) ||
        (arr[high] <= arr[low] && arr[low] <= arr[mid]))
        return low;

    return high;
}

int partitionArray(vector<int>& arr, int low, int high,
                   int type, mt19937& rng) {

    int pivotIndex = choosePivot(arr, low, high, type, rng);

    swap(arr[pivotIndex], arr[high]);

    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }

    swap(arr[i + 1], arr[high]);

    return i + 1;
}

void quickSort(vector<int>& arr, int low, int high,
               int type, mt19937& rng) {

    if (low < high) {
        int p = partitionArray(arr, low, high, type, rng);

        quickSort(arr, low, p - 1, type, rng);
        quickSort(arr, p + 1, high, type, rng);
    }
}

// MEASURE EXECUTION TIME
double measureTime(vector<int> arr, int algorithm,
                   mt19937& rng) {

    auto start = steady_clock::now();

    if (algorithm == 0)
        mergeSort(arr, 0, arr.size() - 1);
    else
        quickSort(arr, 0, arr.size() - 1, algorithm - 1, rng);

    auto end = steady_clock::now();

    return duration<double, milli>(end - start).count();
}

int main() {

    mt19937 rng(42);

    cout << fixed << setprecision(3);

    vector<int> original(2000);

    for (int i = 0; i < original.size(); i++)
        original[i] = i + 1;

    vector<int> sorted = original;

    vector<int> randomData = original;
    shuffle(randomData.begin(), randomData.end(), rng);

    vector<int> nearlySorted = original;
    swap(nearlySorted[100], nearlySorted[101]);
    swap(nearlySorted[500], nearlySorted[501]);

    cout << "===== MERGE SORT =====\n";

    vector<int> test = randomData;

    mergeSort(test, 0, test.size() - 1);

    cout << "Sorted correctly: "
         << (is_sorted(test.begin(), test.end()) ? "Yes" : "No")
         << endl;

    cout << "\n===== QUICK SORT VERIFICATION =====\n";

    for (int type = 0; type < 3; type++) {
        test = randomData;

        quickSort(test, 0, test.size() - 1, type, rng);

        cout << "Pivot " << type + 1 << ": "
             << (is_sorted(test.begin(), test.end()) ? "Correct" : "Incorrect")
             << endl;
    }

    cout << "\n===== BENCHMARKS =====\n";

    vector<vector<int>> datasets = {
        randomData, sorted, nearlySorted
    };

    vector<string> dataNames = {
        "Random", "Sorted", "Nearly Sorted"
    };

    for (int d = 0; d < datasets.size(); d++) {

        cout << "\n" << dataNames[d] << " Data:\n";

        cout << "Merge Sort: "
             << measureTime(datasets[d], 0, rng) << " ms\n";

        cout << "First Pivot: "
             << measureTime(datasets[d], 1, rng) << " ms\n";

        cout << "Random Pivot: "
             << measureTime(datasets[d], 2, rng) << " ms\n";

        cout << "Median of Three: "
             << measureTime(datasets[d], 3, rng) << " ms\n";
    }

    cout << "\n===== RECURRENCE SOLUTIONS =====\n";

    cout << "1. T(n) = 2T(n/2) + n"
         << "  => O(n log n)\n";

    cout << "2. T(n) = T(n/2) + 1"
         << "  => O(log n)\n";

    cout << "3. T(n) = 2T(n/2) + n^2"
         << "  => O(n^2)\n";

    return 0;
}
