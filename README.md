# AlgoBench: Empirical Analysis of Sorting Algorithms

A C++ benchmark that measures how insertion sort, merge sort, quick sort and `std::sort` actually scale, and compares the measured growth with theoretical time complexity. Python (pandas, Matplotlib) is used for the analysis.

## Question
Do measured runtimes match the textbook complexities (O(n²) for insertion sort, O(n log n) for the others), and how much does the input type matter?

## Method
- **Algorithms:** insertion sort, merge sort, quick sort (middle pivot), and `std::sort` as a reference.
- **Inputs:** random, already sorted and reverse sorted integer arrays, with n = 1,000, 2,000, 5,000, 10,000 and 20,000.
- **Timing:** each case is run 5 times and the best (minimum) time is kept, using `std::chrono`. Compiled with `g++ -O2 -std=c++17`. Every output is checked to be sorted.
- **Analysis:** for each algorithm and input type, I fit a line to log(runtime) against log(n). The slope is the estimated growth exponent: about 2 means quadratic growth, and about 1 means linear or n log n over this range.

## Results
Growth exponents (slope on the log-log plot):

| Algorithm | Random | Reversed | Sorted |
|-----------|--------|----------|--------|
| insertion | 1.72 | 1.97 | 0.98 |
| merge | 0.80 | 1.00 | 0.99 |
| quick | 0.99 | 1.12 | 1.11 |
| std::sort | 0.92 | 0.96 | 0.96 |

Plots:

![Runtime vs n](plots/runtime_vs_n.png)
![Log-log plot](plots/loglog.png)

## Findings
1. **Insertion sort is quadratic in the worst case.** On reversed input the exponent is 1.97, close to the theoretical 2. On random input it is 1.72, below 2, likely because fixed overheads dominate at small n.
2. **Insertion sort is near-linear on sorted input** (0.98), matching its O(n) best case.
3. **Merge sort, quick sort and `std::sort` scale much better.** Their exponents of about 0.8-1.1 are consistent with O(n log n), whose local slope over this range is only slightly above 1.
4. **The fastest algorithm depends on the input.** On sorted input, insertion sort is the fastest in absolute runtime (one pass, O(n)), and merge sort is the slowest. A likely cause is overhead from `std::inplace_merge` allocating a temporary buffer on every merge, but I have not tested this. On random and reversed input, insertion sort is the slowest by a wide margin.
5. **Small timings are noisy.** At sub-millisecond runtimes (for example n = 1,000-2,000) the curves are not smooth, so exponent estimates there are approximate.

## Limitations
- Exponents below 1 (for example merge sort on random input, 0.80) cannot be real. They reflect timer noise and fixed overhead at small n, so these estimates are approximate.
- Only 5 input sizes (up to 20,000), one machine, a single random seed, and the best of 5 runs. Larger n and more repetitions would give cleaner fits.
- Only integer arrays, and the quick sort pivot choice was not tested on adversarial inputs.

## Run it
    g++ -O2 -std=c++17 src/benchmark.cpp -o bench
    ./bench
    python3 -m venv venv
    source venv/bin/activate
    pip install -r requirements.txt
    python analysis/plot.py

## Tech
C++17, Python, pandas, NumPy, Matplotlib.
