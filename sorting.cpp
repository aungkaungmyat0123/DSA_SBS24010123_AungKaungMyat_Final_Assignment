#include "sorting.h"
#include <iostream>
#include <chrono>
#include <iomanip>
using namespace std;
using namespace std::chrono;

// ── Utility ───────────────────────────────────────────────────

void printArray(const vector<float>& arr, const string& label) {
    cout << "  " << left << setw(14) << label << ": [ ";
    for (float v : arr) cout << setw(5) << v;
    cout << "]\n";
}

// ── Bubble Sort ───────────────────────────────────────────────

void bubbleSortVerbose(vector<float> arr) {
    int n = arr.size(), totalSwaps = 0, totalComps = 0;

    cout << "\n  Bubble Sort — pass trace:\n";
    printArray(arr, "Initial");

    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; j++) {
            totalComps++;
            if (arr[j] < arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swapped = true;
                totalSwaps++;
            }
        }
        cout << "  Pass " << i + 1 << ": [ ";
        for (float v : arr) cout << setw(5) << v;
        cout << "]\n";
        if (!swapped) { cout << "  Early exit — already sorted.\n"; break; }
    }

    printArray(arr, "Result");
    cout << "  Comparisons: " << totalComps << "  |  Swaps: " << totalSwaps << "\n";
}

vector<float> bubbleSort(vector<float> arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; j++)
            if (arr[j] < arr[j + 1]) { swap(arr[j], arr[j + 1]); swapped = true; }
        if (!swapped) break;
    }
    return arr;
}

// ── QuickSort ─────────────────────────────────────────────────

int quickComps = 0;

static int partition(vector<float>& arr, int low, int high) {
    float pivot = arr[high];
    int i = low - 1;

    cout << "  Pivot=" << pivot << "  subarray[" << low << ".." << high << "]: [ ";
    for (int k = low; k <= high; k++) cout << arr[k] << " ";
    cout << "]\n";

    for (int j = low; j < high; j++) {
        quickComps++;
        if (arr[j] >= pivot) swap(arr[++i], arr[j]);
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

static void quickSortInternal(vector<float>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSortInternal(arr, low, pi - 1);
        quickSortInternal(arr, pi + 1, high);
    }
}

void quickSortVerbose(vector<float> arr) {
    quickComps = 0;
    cout << "\n  QuickSort — partition trace:\n";
    printArray(arr, "Initial");
    cout << "\n";
    quickSortInternal(arr, 0, arr.size() - 1);
    cout << "\n";
    printArray(arr, "Result");
    cout << "  Comparisons: " << quickComps << "\n";
}

void quickSortSilent(vector<float>& arr, int low, int high) {
    if (low < high) {
        float pivot = arr[high];
        int i = low - 1;
        for (int j = low; j < high; j++)
            if (arr[j] >= pivot) swap(arr[++i], arr[j]);
        swap(arr[i + 1], arr[high]);
        int pi = i + 1;
        quickSortSilent(arr, low, pi - 1);
        quickSortSilent(arr, pi + 1, high);
    }
}

// ── Performance Comparison ────────────────────────────────────

void comparePerformance(const vector<float>& sample) {
    const int RUNS = 10000;

    auto t1 = high_resolution_clock::now();
    for (int r = 0; r < RUNS; r++) { auto arr = sample; bubbleSort(arr); }
    auto t2 = high_resolution_clock::now();
    double bubbleAvg = duration_cast<nanoseconds>(t2 - t1).count() / (double)RUNS;

    auto t3 = high_resolution_clock::now();
    for (int r = 0; r < RUNS; r++) { auto arr = sample; quickSortSilent(arr, 0, arr.size() - 1); }
    auto t4 = high_resolution_clock::now();
    double quickAvg = duration_cast<nanoseconds>(t4 - t3).count() / (double)RUNS;

    cout << fixed << setprecision(1);
    cout << "\nSample size (n)  : " << sample.size() << " cargo weights\n";
    cout << "Runs averaged    : " << RUNS << "\n\n";

    // Align numbers for nice column output
    cout << "Bubble Sort avg  : " << setw(7) << bubbleAvg << " ns\n";
    cout << "QuickSort avg    : " << setw(7) << quickAvg  << " ns\n";
    cout << "QuickSort is ~" << max(1, (int)(bubbleAvg / quickAvg + 0.5)) << "x faster for n=" << sample.size() << "\n";

    cout << "\n  Big O Summary:\n";
    cout << "    Algorithm     Best         Average      Worst        Space\n";
    cout << "    Bubble Sort   O(n)         O(n^2)       O(n^2)       O(1)\n";
    cout << "    QuickSort     O(n log n)   O(n log n)   O(n^2)       O(log n)\n";

    cout << "\n  At scale (n=12,000):\n";
    cout << "    Bubble Sort : ~144,000,000 comparisons\n";
    cout << "    QuickSort   : ~166,000 comparisons\n";
    cout << "    QuickSort is the better choice for production.\n";
}