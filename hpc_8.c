#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {

    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank == 0)
        printf("MPI Collectives Demo with %d processes\n\n", size);

    // -------------------------
    // 1. BROADCAST
    // -------------------------
    int bval = (rank == 0) ? 123 : 0;
    MPI_Bcast(&bval, 1, MPI_INT, 0, MPI_COMM_WORLD);
    printf("[rank %d] Broadcast value = %d\n", rank, bval);

    // -------------------------
    // 2. SCATTER
    // -------------------------
    int sval, *sbuf = NULL;
    if (rank == 0) {
        sbuf = malloc(size * sizeof(int));
        for (int i = 0; i < size; i++)
            sbuf[i] = (i + 1) * 10;   // 10, 20, 30, 40, ...
    }

    MPI_Scatter(sbuf, 1, MPI_INT, &sval, 1, MPI_INT, 0, MPI_COMM_WORLD);
    printf("[rank %d] Scatter value = %d\n", rank, sval);

    if (sbuf) free(sbuf);

    // -------------------------
    // 3. GATHER
    // -------------------------
    int myval = rank * 10;
    int *gbuf = NULL;

    if (rank == 0)
        gbuf = malloc(size * sizeof(int));

    MPI_Gather(&myval, 1, MPI_INT, gbuf, 1, MPI_INT, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        printf("Gathered values: ");
        for (int i = 0; i < size; i++)
            printf("%d ", gbuf[i]);
        printf("\n");
        free(gbuf);
    }

    // -------------------------
    // 4. REDUCE (SUM)
    // -------------------------
    int val = rank + 1;   // 1,2,3,...
    int sum;

    MPI_Reduce(&val, &sum, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);

    if (rank == 0)
        printf("Reduce Sum of (rank+1) = %d\n", sum);

    // -------------------------
    // 5. ALLREDUCE (MAX)
    // -------------------------
    int lval = rank * 2;
    int gmax;

    MPI_Allreduce(&lval, &gmax, 1, MPI_INT, MPI_MAX, MPI_COMM_WORLD);

    printf("[rank %d] Allreduce Max = %d\n", rank, gmax);

    // -------------------------
    // 6. SCAN (PREFIX SUM)
    // -------------------------
    int scan;
    MPI_Scan(&rank, &scan, 1, MPI_INT, MPI_SUM, MPI_COMM_WORLD);

    printf("[rank %d] Prefix Sum = %d\n", rank, scan);

    // End MPI
    MPI_Finalize();
    return 0;
}
