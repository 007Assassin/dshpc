#include <stdio.h>
#include <omp.h>

int main() {
    // Item prices in each section
    int clothing[]   = {500, 1000, 750};       // Rs
    int gaming[]     = {1500, 2000};           // Rs
    int grocery[]    = {100, 250, 300, 150};   // Rs
    int stationary[] = {50, 80, 40};           // Rs

    int n1 = 3, n2 = 2, n3 = 4, n4 = 3;
    int total_seq = 0, total_par = 0;

    double start, end, seq_time, par_time;

    // =====================
    // Sequential billing
    // =====================
    start = omp_get_wtime();
    for (int i = 0; i < n1; i++) total_seq += clothing[i];
    for (int i = 0; i < n2; i++) total_seq += gaming[i];
    for (int i = 0; i < n3; i++) total_seq += grocery[i];
    for (int i = 0; i < n4; i++) total_seq += stationary[i];
    end = omp_get_wtime();
    seq_time = end - start;

    // =====================
    // Parallel billing
    // =====================
    start = omp_get_wtime();
    #pragma omp parallel sections reduction(+:total_par)
    {
        #pragma omp section
        for (int i = 0; i < n1; i++) total_par += clothing[i];

        #pragma omp section
        for (int i = 0; i < n2; i++) total_par += gaming[i];

        #pragma omp section
        for (int i = 0; i < n3; i++) total_par += grocery[i];

        #pragma omp section
        for (int i = 0; i < n4; i++) total_par += stationary[i];
    }
    end = omp_get_wtime();
    par_time = end - start;

    // =====================
    // Results
    // =====================
    printf("Sequential Total: %d, Time: %.6f sec\n", total_seq, seq_time);
    printf("Parallel Total:   %d, Time: %.6f sec\n", total_par, par_time);
    printf("Speedup: %.2f\n", seq_time / par_time);

    return 0;
}
