#include <mpi.h>
#include <stdio.h>

int main(int argc, char *argv[]) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (size < 2) {
        if (rank == 0) printf("Run with at least 2 processes.\n");
        MPI_Finalize();
        return 0;
    }

    if (rank == 0) {
        int msg = 100;
        printf("[Blocking] Rank 0 sending %d to rank 1\n", msg);
        MPI_Send(&msg, 1, MPI_INT, 1, 0, MPI_COMM_WORLD);
        printf("[Blocking] Rank 0 done sending\n");
    } 
    else if (rank == 1) {
        int recv_msg;
        MPI_Recv(&recv_msg, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        printf("[Blocking] Rank 1 received %d from rank 0\n", recv_msg);
    }

    MPI_Barrier(MPI_COMM_WORLD);

    if (rank == 0) {
        int msg = 200;
        MPI_Request req;
        printf("[Nonblocking] Rank 0 sending %d to rank 1\n", msg);
        MPI_Isend(&msg, 1, MPI_INT, 1, 1, MPI_COMM_WORLD, &req);

        printf("[Nonblocking] Rank 0 doing other work...\n.....\n");
        MPI_Wait(&req, MPI_STATUS_IGNORE);
        printf("[Nonblocking] Rank 0 send completed\n");
    } 
    else if (rank == 1) {
        int recv_msg;
        MPI_Request req;
        MPI_Irecv(&recv_msg, 1, MPI_INT, 0, 1, MPI_COMM_WORLD, &req);

        printf("[Nonblocking] Rank 1 doing other work...\n*****\n");
        MPI_Wait(&req, MPI_STATUS_IGNORE);
        printf("[Nonblocking] Rank 1 received %d from rank 0\n", recv_msg);
    }

    MPI_Finalize();
    return 0;
}
