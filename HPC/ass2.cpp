// HPC Assignment 2 — Parallel Bubble Sort & Merge Sort using OpenMP
// Measures Sequential vs Parallel performance with speedup

#include <iostream>
#include <cstdlib>
#include <omp.h>
using namespace std;

const int N = 1000;

// ── Utilities ─────────────────────────────────────────────────────────────────

void fillRandom(int* arr, int n) {
    for (int i = 0; i < n; i++) arr[i] = rand() % 10000;
}

void copyArr(int* dst, int* src, int n) {
    for (int i = 0; i < n; i++) dst[i] = src[i];
}


// ── Bubble Sort ───────────────────────────────────────────────────────────────

void seqBubble(int* arr, int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (arr[j] > arr[j + 1]) swap(arr[j], arr[j + 1]);
}

void parBubble(int* arr, int n) {
    for (int phase = 0; phase < n; phase++) {
        int start = phase % 2;
        #pragma omp parallel for
        for (int i = start; i < n - 1; i += 2)
            if (arr[i] > arr[i + 1]) swap(arr[i], arr[i + 1]);
    }
}

// ── Merge Sort ────────────────────────────────────────────────────────────────

void merge(int* arr, int l, int m, int r) {
    int temp[r - l + 1];
    int i = l, j = m + 1, k = 0;
    while (i <= m && j <= r)
        temp[k++] = (arr[i] <= arr[j]) ? arr[i++] : arr[j++];
    while (i <= m) temp[k++] = arr[i++];
    while (j <= r) temp[k++] = arr[j++];
    for (i = l, k = 0; i <= r; i++, k++) arr[i] = temp[k];
}

void seqMerge(int* arr, int l, int r) {
    if (l < r) {
        int m = (l + r) / 2;
        seqMerge(arr, l, m);
        seqMerge(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}

void parMerge(int* arr, int l, int r) {
    if (l < r) {
        int m = (l + r) / 2;
        #pragma omp parallel sections
        {
            #pragma omp section
            seqMerge(arr, l, m);
            #pragma omp section
            seqMerge(arr, m + 1, r);
        }
        merge(arr, l, m, r);
    }
}

// ── Main ─────────────────────────────────────────────────────────────────────

int main() {
    srand(42);

    int orig[N], a[N], b[N], c[N], d[N];
    fillRandom(orig, N);
    
    cout << "N = " << N << " | Threads = " << omp_get_max_threads() << "\n\n";

    double t1, seqT, parT;

    // Bubble Sort
    copyArr(a, orig, N);
    copyArr(b, orig, N);

    t1 = omp_get_wtime(); seqBubble(a, N); seqT = omp_get_wtime() - t1;
    t1 = omp_get_wtime(); parBubble(b, N); parT = omp_get_wtime() - t1;

    cout << "=== BUBBLE SORT ===\n";
    cout << "Sequential: " << seqT * 1000 << " ms\n";
    cout << "Parallel:   " << parT * 1000 << " ms\n";
    cout << "Speedup:    " << seqT / parT << "x\n\n";

    // Merge Sort
    copyArr(c, orig, N);
    copyArr(d, orig, N);

    t1 = omp_get_wtime(); seqMerge(c, 0, N - 1); seqT = omp_get_wtime() - t1;
    t1 = omp_get_wtime(); parMerge(d, 0, N - 1); parT = omp_get_wtime() - t1;

    cout << "=== MERGE SORT ===\n";
    cout << "Sequential: " << seqT * 1000 << " ms\n";
    cout << "Parallel:   " << parT * 1000 << " ms\n";
    cout << "Speedup:    " << seqT / parT << "x\n";

    return 0;
}