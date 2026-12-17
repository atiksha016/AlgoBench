#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>
#include <random>
#include <string>
#include <vector>
using namespace std;
using Clock = chrono::high_resolution_clock;

void insertionSort(vector<int>& a) {
    for (size_t i = 1; i < a.size(); i++) {
        int key = a[i];
        long j = (long)i - 1;
        while (j >= 0 && a[j] > key) { a[j + 1] = a[j]; j--; }
        a[j + 1] = key;
    }
}

void mergeSort(vector<int>& a, int l, int r) {
    if (l >= r) return;
    int m = l + (r - l) / 2;
    mergeSort(a, l, m);
    mergeSort(a, m + 1, r);
    inplace_merge(a.begin() + l, a.begin() + m + 1, a.begin() + r + 1);
}

void quickSort(vector<int>& a, int l, int r) {
    if (l >= r) return;
    int p = a[l + (r - l) / 2], i = l, j = r;
    while (i <= j) {
        while (a[i] < p) i++;
        while (a[j] > p) j--;
        if (i <= j) swap(a[i++], a[j--]);
    }
    quickSort(a, l, j);
    quickSort(a, i, r);
}

template <class F>
double timeIt(vector<int> data, F sorter) {
    auto s = Clock::now();
    sorter(data);
    auto e = Clock::now();
    if (!is_sorted(data.begin(), data.end())) { cerr << "Sort failed\n"; exit(1); }
    return chrono::duration<double, milli>(e - s).count();
}

int main() {
    mt19937 rng(42);
    ofstream out("results/runtimes.csv");
    out << "algorithm,input_type,n,ms\n";
    const char* names[] = {"insertion", "merge", "quick", "std::sort"};
    for (int n : {1000, 2000, 5000, 10000, 20000}) {
        for (string type : {"random", "sorted", "reversed"}) {
            vector<int> v(n);
            for (auto& x : v) x = rng() % 100000;
            if (type == "sorted") sort(v.begin(), v.end());
            if (type == "reversed") sort(v.rbegin(), v.rend());
            double best[4] = {1e18, 1e18, 1e18, 1e18};
            for (int rep = 0; rep < 5; rep++) {
                best[0] = min(best[0], timeIt(v, [](vector<int>& a) { insertionSort(a); }));
                best[1] = min(best[1], timeIt(v, [](vector<int>& a) { mergeSort(a, 0, (int)a.size() - 1); }));
                best[2] = min(best[2], timeIt(v, [](vector<int>& a) { quickSort(a, 0, (int)a.size() - 1); }));
                best[3] = min(best[3], timeIt(v, [](vector<int>& a) { sort(a.begin(), a.end()); }));
            }
            for (int k = 0; k < 4; k++)
                out << names[k] << "," << type << "," << n << "," << best[k] << "\n";
            cout << "done n=" << n << " " << type << endl;
        }
    }
    cout << "Saved results/runtimes.csv" << endl;
}
