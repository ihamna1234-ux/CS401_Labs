
#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <random>
#include <fstream>
#include <numeric>
#include <iomanip>

using namespace std;
using namespace chrono;

// 1. Linear Search
int linearSearch(const vector<int>& arr, int key) {
    for (int i = 0; i < arr.size(); i++) {
        if (arr[i] == key) {
            return i;
        }
    }
    return -1;
}

// 2. Binary Search
int binarySearch(const vector<int>& arr, int key) {
    int low = 0;
    int high = arr.size() - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (arr[mid] == key) {
            return mid;
        }
        else if (arr[mid] < key) {
            low = mid + 1;
        }
        else {
            high = mid - 1;
        }
    }

    return -1;
}

// 3. Insertion Sort with comparison counting
long long insertionSort(vector<int>& arr) {
    long long comparisons = 0;

    for (int i = 1; i < arr.size(); i++) {
        int key = arr[i];
        int j = i - 1;

        while (j >= 0) {
            comparisons++;

            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                j--;
            }
            else {
                break;
            }
        }

        arr[j + 1] = key;
    }

    return comparisons;
}

// 4. Selection Sort
void selectionSort(vector<int>& arr) {
    int n = arr.size();

    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;

        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }

        swap(arr[i], arr[minIndex]);
    }
}

// 5. Generate random array
vector<int> generateRandomArray(int n, mt19937& rng) {
    vector<int> arr(n);

    uniform_int_distribution<int> dist(1, 100000);

    for (int i = 0; i < n; i++) {
        arr[i] = dist(rng);
    }

    return arr;
}

// 6. Benchmark searching
void benchmarkSearch(mt19937& rng, ofstream& file) {

    int n = 1000;
    int queries = 1000000;

    vector<int> arr(n);

    iota(arr.begin(), arr.end(), 1);

    vector<int> searchKeys(queries);

    uniform_int_distribution<int> dist(1, 2000);

    for (int i = 0; i < queries; i++) {
        searchKeys[i] = dist(rng);
    }

    long long checksum = 0;

    auto start = steady_clock::now();

    for (int key : searchKeys) {
        checksum += linearSearch(arr, key);
    }

    auto end = steady_clock::now();

    double linearTime = duration<double, milli>(end - start).count();

    cout << "\nLinear Search Time: "
         << linearTime << " ms" << endl;

    file << "Search,Linear Search," << n << ","
         << linearTime << ",\n";

    start = steady_clock::now();

    for (int key : searchKeys) {
        checksum += binarySearch(arr, key);
    }

    end = steady_clock::now();

    double binaryTime = duration<double, milli>(end - start).count();

    cout << "Binary Search Time: "
         << binaryTime << " ms" << endl;

    file << "Search,Binary Search," << n << ","
         << binaryTime << ",\n";

    cout << "Search checksum: " << checksum << endl;
}

// 7. Benchmark sorting
void benchmarkSorting(mt19937& rng, ofstream& file) {

    int sizes[] = {1000, 3000, 5000};

    cout << "\n--- Sorting Benchmarks ---\n";

    for (int n : sizes) {

        vector<int> original = generateRandomArray(n, rng);

        vector<int> arr1 = original;
        vector<int> arr2 = original;
        vector<int> arr3 = original;

        // Insertion Sort
        auto start = steady_clock::now();

        insertionSort(arr1);

        auto end = steady_clock::now();

        double insertionTime =
            duration<double, milli>(end - start).count();

        cout << "\nSize: " << n << endl;
        cout << "Insertion Sort: " << insertionTime << " ms" << endl;

        file << "Sort,Insertion Sort," << n << ","
             << insertionTime << ",\n";

        // Selection Sort
        start = steady_clock::now();

        selectionSort(arr2);

        end = steady_clock::now();

        double selectionTime =
            duration<double, milli>(end - start).count();

        cout << "Selection Sort: " << selectionTime << " ms" << endl;

        file << "Sort,Selection Sort," << n << ","
             << selectionTime << ",\n";

        // STL Sort
        start = steady_clock::now();

        sort(arr3.begin(), arr3.end());

        end = steady_clock::now();

        double stlTime =
            duration<double, milli>(end - start).count();

        cout << "STL Sort: " << stlTime << " ms" << endl;

        file << "Sort,STL Sort," << n << ","
             << stlTime << ",\n";
    }

    // Larger inputs for STL Sort
    int largeSizes[] = {10000, 50000, 100000};

    cout << "\n--- Large STL Sort Benchmarks ---\n";

    for (int n : largeSizes) {

        vector<int> arr = generateRandomArray(n, rng);

        auto start = steady_clock::now();

        sort(arr.begin(), arr.end());

        auto end = steady_clock::now();

        double stlTime =
            duration<double, milli>(end - start).count();

        cout << "STL Sort (" << n << " elements): "
             << stlTime << " ms" << endl;

        file << "Sort,STL Sort," << n << ","
             << stlTime << ",\n";
    }
}

// 8. Count Insertion Sort comparisons
void countComparisons(mt19937& rng, ofstream& file) {

    int n = 1000;

    vector<int> sorted(n);
    iota(sorted.begin(), sorted.end(), 1);

    vector<int> reversed = sorted;
    reverse(reversed.begin(), reversed.end());

    vector<int> random = generateRandomArray(n, rng);

    cout << "\n--- Insertion Sort Comparisons ---\n";

    long long sortedCount = insertionSort(sorted);
    long long reversedCount = insertionSort(reversed);
    long long randomCount = insertionSort(random);

    cout << "Sorted Array: " << sortedCount << endl;
    cout << "Reverse Array: " << reversedCount << endl;
    cout << "Random Array: " << randomCount << endl;

    file << "Comparisons,Sorted," << n << ",," << sortedCount << "\n";
    file << "Comparisons,Reverse," << n << ",," << reversedCount << "\n";
    file << "Comparisons,Random," << n << ",," << randomCount << "\n";
}

// MAIN FUNCTION
int main() {

    mt19937 rng(42);

    ofstream file("times.csv");

    if (!file.is_open()) {
        cout << "Could not create CSV file!" << endl;
        return 1;
    }

    file << "Category,Algorithm,Size,Time_ms,Comparisons\n";

    cout << fixed << setprecision(4);

    cout << "===== LAB 1: SEARCHING AND SORTING =====\n";

    benchmarkSearch(rng, file);

    benchmarkSorting(rng, file);

    countComparisons(rng, file);

    file.close();

    cout << "\nBenchmarking completed!" << endl;
    cout << "Results saved in times.csv" << endl;

    return 0;
}
