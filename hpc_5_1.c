#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <time.h>

// Function to generate random CGPAs
void generate_cgpa(float *arr, int n)
{
#pragma omp parallel for
    for (int i = 0; i < n; i++)
    {
        arr[i] = ((float)rand() / RAND_MAX) * 10.0; // Range 0.0 - 10.0
    }
} 

// Sequential approach
float find_max_sequential(float *arr, int n)
{
    float max = arr[0];
    for (int i = 1; i < n; i++)
    {
        if (arr[i] > max)
        {
            max = arr[i];
        }
    }
    return max;
}

// Parallel approach using critical
float find_max_parallel_critical(float *arr, int n)
{
    float max = arr[0];

#pragma omp parallel for
    for (int i = 0; i < n; i++)
    {
#pragma omp critical
        {
            if (arr[i] > max)
            {
                max = arr[i];
            }
        }
    }
    return max;
}

// Parallel approach using reduction
float find_max_parallel_reduction(float *arr, int n)
{
    float max = arr[0];

#pragma omp parallel for reduction(max : max)
    for (int i = 0; i < n; i++)
    {
        if (arr[i] > max)
        {
            max = arr[i];
        }
    }
    return max;
}

int main()
{
    int n;
    printf("Enter number of students: ");
    scanf("%d", &n);

    float *cgpa = (float *)malloc(n * sizeof(float));
    srand(time(NULL));

    // Generate random CGPA values
    double start = omp_get_wtime();
    generate_cgpa(cgpa, n);
    double end = omp_get_wtime();
    printf("Time taken to generate CGPAs (parallel): %f seconds\n", end - start);

    // Sequential max
    start = omp_get_wtime();
    float max_seq = find_max_sequential(cgpa, n);
    end = omp_get_wtime();
    printf("Sequential Max CGPA: %.2f (Time: %f seconds)\n", max_seq, end - start);

    // Parallel max (critical)
    start = omp_get_wtime();
    float max_critical = find_max_parallel_critical(cgpa, n);
    end = omp_get_wtime();
    printf("Parallel Max CGPA (critical): %.2f (Time: %f seconds)\n", max_critical, end - start);

    // Parallel max (reduction)
    start = omp_get_wtime();
    float max_reduction = find_max_parallel_reduction(cgpa, n);
    end = omp_get_wtime();
    printf("Parallel Max CGPA (reduction): %.2f (Time: %f seconds)\n", max_reduction, end - start);

    free(cgpa);
    return 0;
}