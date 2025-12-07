#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <omp.h>

int main() {
    int n, i;
    printf("Number of terms : ");
    scanf("%d", &n);

    // Allocate memory for Fibonacci series
    int* a = (int*)malloc(n * sizeof(int));
    a[0] = 0;
    a[1] = 1;

    clock_t st, et;
    st = clock(); // Start timer

    omp_set_num_threads(2); // Use 2 threads

    #pragma omp parallel
    {
        // One thread computes Fibonacci numbers
        #pragma omp single
        {
            printf("Thread computing Fibonacci = %d\n", omp_get_thread_num());
            for (i = 2; i < n; i++) {
                a[i] = a[i - 2] + a[i - 1];
            }
        }

        // Another thread prints Fibonacci numbers
        #pragma omp single
        {
            printf("Thread displaying Fibonacci = %d\n", omp_get_thread_num());
            printf("Fibonacci numbers : ");
            for (i = 0; i < n; i++) {
                printf("%d ", a[i]);
            }
            printf("\n");
        }
    }

    et = clock(); // End timer
    printf("Time Taken : %lf ms\n", ((double)(et - st) * 1000 / CLOCKS_PER_SEC));

    free(a); // Free allocated memory
    return 0;
}
