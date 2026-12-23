#include <omp.h>
#include "common.h"
 
int main() {
    std::vector<int> A(N), B(N), C(N);
    initData(A, B);
 
    long long sum = 0, count = 0;
    int mx = 0;
    std::vector<double> times;
 
    for (int r = 0; r < RUNS; ++r) {
        double start = omp_get_wtime();
        sum = 0; count = 0; mx = 0;   // readings are non-negative
        for (int i = 0; i < N; ++i) C[i] = A[i] + B[i];
        for (int i = 0; i < N; ++i) {
            sum += C[i];
            mx = std::max(mx, C[i]);
            if (C[i] >= 50) ++count;
        }
        times.push_back(omp_get_wtime() - start);
    }
 
    std::cout << "--- Sequential ---\n";
    printResults(sum, mx, count, median(times));
}
 

