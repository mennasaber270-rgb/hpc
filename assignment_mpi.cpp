#include <mpi.h>
#include "common.h"
 
int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
 
    if (N % size != 0) {
        if (rank == 0) std::cerr << "N must be divisible by the process count\n";
        MPI_Finalize();
        return 1;
    }
 
    // Only rank 0 holds the full arrays
    std::vector<int> A, B, C;
    if (rank == 0) {
        A.resize(N); B.resize(N); C.resize(N);
        initData(A, B);
    }
 
    const int m = N / size;
    std::vector<int> a(m), b(m), c(m);
    long long sum = 0, count = 0;
    int mx = 0;
    std::vector<double> times;
 
    for (int r = 0; r < RUNS; ++r) {
        MPI_Barrier(MPI_COMM_WORLD);
        double start = MPI_Wtime();
 
        MPI_Scatter(A.data(), m, MPI_INT, a.data(), m, MPI_INT, 0, MPI_COMM_WORLD);
        MPI_Scatter(B.data(), m, MPI_INT, b.data(), m, MPI_INT, 0, MPI_COMM_WORLD);
 
        long long localSum = 0, localCount = 0;
        int localMax = 0;
        for (int i = 0; i < m; ++i) c[i] = a[i] + b[i];
        for (int i = 0; i < m; ++i) {
            localSum += c[i];
            localMax = std::max(localMax, c[i]);
            if (c[i] >= 50) ++localCount;
        }
 
        MPI_Reduce(&localSum, &sum, 1, MPI_LONG_LONG, MPI_SUM, 0, MPI_COMM_WORLD);
        MPI_Reduce(&localCount, &count, 1, MPI_LONG_LONG, MPI_SUM, 0, MPI_COMM_WORLD);
        MPI_Reduce(&localMax, &mx, 1, MPI_INT, MPI_MAX, 0, MPI_COMM_WORLD);
        MPI_Gather(c.data(), m, MPI_INT, C.data(), m, MPI_INT, 0, MPI_COMM_WORLD);
 
        double elapsed = MPI_Wtime() - start, slowest;
        MPI_Reduce(&elapsed, &slowest, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);
        times.push_back(slowest);
    }
 
    if (rank == 0) {
        std::cout << "--- MPI (" << size << " processes) ---\n";
        printResults(sum, mx, count, median(times));
    }
    MPI_Finalize();
}
 

