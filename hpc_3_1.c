#include <stdio.h>
#include <omp.h>

int main() {
    long num_steps = 1000000000;   // 1 billion steps for better accuracy
    double step, x, sum = 0.0;
    double start_time, end_time;

    step = 1.0 / (double) num_steps;
    
    // =========================
    // Sequential Computation
    // =========================
    start_time = omp_get_wtime(); // Start timing
    for (long i = 0; i < num_steps; i++) {
        x = (i + 0.5) * step;
        sum += 4.0 / (1.0 + x * x);
    }
    double pi_seq = step * sum;
    end_time = omp_get_wtime();
    printf("Sequential Pi  = %.15f\n", pi_seq);
    printf("Sequential Time = %f seconds\n\n", end_time - start_time);

    // =========================
    // Parallel Computation (OpenMP)
    // =========================
    sum = 0.0; // Reset sum
    start_time = omp_get_wtime(); // Start timing

    #pragma omp parallel for private(x) reduction(+:sum)
    for (long i = 0; i < num_steps; i++) {
        x = (i + 0.5) * step;
        sum += 4.0 / (1.0 + x * x);
    }

    double pi_par = step * sum;
    end_time = omp_get_wtime();
    printf("Parallel Pi    = %.15f\n", pi_par);
    printf("Parallel Time   = %f seconds\n", end_time - start_time);

    return 0;
}
