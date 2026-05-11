#include <iostream>
#include <climits>
#include <cstdlib>
#include <omp.h>
using namespace std;

const int N = 1000000;
int arr[N];

int main() {
    srand(42);
    for (int i = 0; i < N; i++) arr[i] = rand() % 1000 + 1;

    // Sequential
    double t1 = omp_get_wtime();
    long long seq_sum = 0;
    int seq_min = INT_MAX, seq_max = INT_MIN;
    for (int i = 0; i < N; i++) {
        seq_sum += arr[i];
        if (arr[i] < seq_min) seq_min = arr[i];
        if (arr[i] > seq_max) seq_max = arr[i];
    }
    double seq_time = omp_get_wtime() - t1;

    cout << "=== SEQUENTIAL ===\n";
    cout << "Min: " << seq_min << "  Max: " << seq_max
         << "  Sum: " << seq_sum << "  Avg: " << (double)seq_sum/N << "\n";
    cout << "Time: " << seq_time*1000 << " ms\n\n";

    // Parallel
    t1 = omp_get_wtime();
    long long par_sum = 0;
    int par_min = INT_MAX, par_max = INT_MIN;
    #pragma omp parallel for reduction(+:par_sum) reduction(min:par_min) reduction(max:par_max)
    for (int i = 0; i < N; i++) {
        par_sum += arr[i];
        par_min = min(par_min, arr[i]);
        par_max = max(par_max, arr[i]);
    }
    double par_time = omp_get_wtime() - t1;

    cout << "=== PARALLEL (OpenMP) ===\n";
    cout << "Threads: " << omp_get_max_threads() << "\n";
    cout << "Min: " << par_min << "  Max: " << par_max
         << "  Sum: " << par_sum << "  Avg: " << (double)par_sum/N << "\n";
    cout << "Time: " << par_time*1000 << " ms\n\n";

    cout << "Speedup: " << seq_time/par_time << "x\n";
    cout << "Match: " << (seq_sum==par_sum && seq_min==par_min && seq_max==par_max ? "YES":"NO") << "\n";
    return 0;
}
