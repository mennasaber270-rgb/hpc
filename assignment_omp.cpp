#include <omp.h>
#include "common.h"
 
int main() {
    std::vector<int> A(N), B(N), C(N);
    initData(A, B);
 
    std::cout << "--- OpenMP ---\n";
    #pragma omp parallel
    {
        #pragma omp critical
        std::cout << "Hello from thread " << omp_get_thread_num()
                  << " of " << omp_get_num_threads() << '\n';
    }
 
    long long sum = 0, count = 0;
    int mx = 0;
    std::vector<double> times;
 
    for (int r = 0; r < RUNS; ++r) {
        double start = omp_get_wtime();
        sum = 0; count = 0; mx = 0;
 
        #pragma omp parallel for
        for (int i = 0; i < N; ++i) C[i] = A[i] + B[i];
 
        #pragma omp parallel for reduction(+:sum, count) reduction(max:mx)
        for (int i = 0; i < N; ++i) {
            sum += C[i];
            mx = std::max(mx, C[i]);
            if (C[i] >= 50) ++count;
        }
        times.push_back(omp_get_wtime() - start);
    }
 
    printResults(sum, mx, count, median(times));
}
 

