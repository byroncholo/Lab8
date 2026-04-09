#include <iostream>
#include <vector>
#include <fstream>
#include <chrono>
#include <random>
#include <algorithm>

using namespace std;
using namespace std::chrono;

// --------------------------------------------------
// Comparison Counting Sort
// --------------------------------------------------
vector<int> ComparisonCountingSort(const vector<int>& A) {
    int size = A.size();
    vector<int> count(size, 0);
    vector<int> S(size);

    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (A[i] < A[j]) {
                count[j]++;
            } else {
                count[i]++;
            }
        }
    }

    for (int i = 0; i < size; i++) {
        S[count[i]] = A[i];
    }

    return S;
}

// --------------------------------------------------
// Distribution Counting Sort
// --------------------------------------------------
vector<int> DistributionCountingSort(const vector<int>& A, int l, int u) {
    vector<int> D(u - l + 1, 0);

    for (int i = 0; i < (int)A.size(); i++) {
        D[A[i] - l]++;
    }

    for (int j = 1; j < (int)D.size(); j++) {
        D[j] += D[j - 1];
    }

    vector<int> S(A.size(), 0);

    for (int k = (int)A.size() - 1; k >= 0; k--) {
        int j = A[k] - l;
        S[D[j] - 1] = A[k];
        D[j]--;
    }

    return S;
}

// --------------------------------------------------
// Generate random array in [low, high]
// --------------------------------------------------
vector<int> generateRandomArray(int n, int low, int high, mt19937& rng) {
    uniform_int_distribution<int> dist(low, high);
    vector<int> A(n);

    for (int i = 0; i < n; i++) {
        A[i] = dist(rng);
    }

    return A;
}

// --------------------------------------------------
// Check if sorted
// --------------------------------------------------
bool isSorted(const vector<int>& A) {
    for (int i = 1; i < (int)A.size(); i++) {
        if (A[i - 1] > A[i]) return false;
    }
    return true;
}

// --------------------------------------------------
// Main experiment
// --------------------------------------------------
int main() {
    ofstream file("sorting_comparison.csv");
    if (!file.is_open()) {
        cerr << "Error: could not create CSV file.\n";
        return 1;
    }

    file << "InputSize,ComparisonCounting_us,DistributionCounting_us\n";

    random_device rd;
    mt19937 rng(rd());

    // fixed range for distribution counting sort
    int low = 0;
    int high = 999;

    // test sizes
    for (int n = 100; n <= 5000; n += 100) {
        long long totalComp = 0;
        long long totalDist = 0;

        int trials = 10;

        for (int t = 0; t < trials; t++) {
            vector<int> A = generateRandomArray(n, low, high, rng);

            // Comparison Counting Sort
            auto start1 = high_resolution_clock::now();
            vector<int> S1 = ComparisonCountingSort(A);
            auto end1 = high_resolution_clock::now();
            auto time1 = duration_cast<microseconds>(end1 - start1).count();
            totalComp += time1;

            // Distribution Counting Sort
            auto start2 = high_resolution_clock::now();
            vector<int> S2 = DistributionCountingSort(A, low, high);
            auto end2 = high_resolution_clock::now();
            auto time2 = duration_cast<microseconds>(end2 - start2).count();
            totalDist += time2;

            // safety check
            if (!isSorted(S1) || !isSorted(S2)) {
                cerr << "Sorting error at n = " << n << endl;
                return 1;
            }
        }

        long long avgComp = totalComp / trials;
        long long avgDist = totalDist / trials;

        file << n << "," << avgComp << "," << avgDist << "\n";
        cout << "n = " << n
             << " | Comparison = " << avgComp << " us"
             << " | Distribution = " << avgDist << " us" << endl;
    }

    file.close();
    cout << "\nResults saved in sorting_comparison.csv\n";

    return 0;
}