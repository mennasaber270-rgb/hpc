#ifndef COMMON_H
#define COMMON_H
#include <algorithm>
#include <iostream>
#include <vector>
 
const int N = 10000000;   // divisible by 1, 2 and 4 (needed by MPI_Scatter)
const int RUNS = 5;       // the median time of RUNS runs is reported
 
// Same deterministic "sensor readings" (0..49) in all three programs
inline void initData(std::vector<int>& A, std::vector<int>& B) {
    for (int i = 0; i < N; ++i) {
        A[i] = (i * 7LL + 3) % 50;
        B[i] = (i * 13LL + i / 50 + 11) % 50;
    }
}
 
inline double median(std::vector<double> t) {
    std::sort(t.begin(), t.end());
    return t[t.size() / 2];
}
 
inline void printResults(long long sum, int mx, long long count, double t) {
    std::cout << "Sum         : " << sum   << '\n'
              << "Maximum     : " << mx    << '\n'
              << "Count >= 50 : " << count << '\n'
              << "Median time : " << t     << " s\n";
}
#endif
 

