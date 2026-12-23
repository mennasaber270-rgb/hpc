#!/bin/bash
cd "$(dirname "$0")"
set -e
g++ -O2 -fopenmp assignment_seq.cpp -o assignment_seq
g++ -O2 -fopenmp assignment_omp.cpp -o assignment_omp
mpic++ -O2 assignment_mpi.cpp -o assignment_mpi
./assignment_seq
for n in 1 2 4; do OMP_NUM_THREADS=$n ./assignment_omp; done
for n in 1 2 4; do mpirun --oversubscribe -np $n ./assignment_mpi; done
