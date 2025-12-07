//matrix and vector multiplication 
#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

int main() {
    int n = 2000; // Matrix size (2000 x 2000)
    double **matrix, *vector, *result;
    int i, j;

    // Allocate memory for matrix
    matrix = (double **)malloc(n * sizeof(double *));
    for (i = 0; i < n; i++) {
        matrix[i] = (double *)malloc(n * sizeof(double));
    }

    // Allocate memory for vector and result
    vector = (double *)malloc(n * sizeof(double));
    result = (double *)malloc(n * sizeof(double));

    // Initialize matrix and vector with 1.0
    for (i = 0; i < n; i++) {
        vector[i] = 1.0;
        for (j = 0; j < n; j++) {
            matrix[i][j] = 1.0;
        }
    }

    // =====================
    // Sequential execution
    // =====================
    double start = omp_get_wtime();
    for (i = 0; i < n; i++) {
        double sum = 0.0;
        for (j = 0; j < n; j++) {
            sum += matrix[i][j] * vector[j];
        }
        result[i] = sum;
    }
    double end = omp_get_wtime();
    printf("Sequential Time: %f seconds\n", end - start);

    // =====================
    // Parallel execution
    // =====================
    start = omp_get_wtime();
    #pragma omp parallel for private(j) schedule(static)
    for (i = 0; i < n; i++) {
        double sum = 0.0;
        for (j = 0; j < n; j++) {
            sum += matrix[i][j] * vector[j];
        }
        result[i] = sum;
    }
    end = omp_get_wtime();
    printf("Parallel Time: %f seconds\n", end - start);

    // Free allocated memory
    for (i = 0; i < n; i++) {
        free(matrix[i]);
    }
    free(matrix);
    free(vector);
    free(result);

    return 0;
}
