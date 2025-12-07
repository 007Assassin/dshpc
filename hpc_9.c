#include <mpi.h>
#include <stdio.h>

int main(int argc, char *argv[]) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int dims[2] = {0, 0};
    MPI_Dims_create(size, 2, dims);
    int periods[2] = {0, 0};
    MPI_Comm cart;
    MPI_Cart_create(MPI_COMM_WORLD, 2, dims, periods, 1, &cart);

    if (cart == MPI_COMM_NULL) {
        printf("[rank %d] Cartesian communicator not created\n", rank);
        MPI_Finalize();
        return 0;
    }

    int coords[2];
    MPI_Cart_coords(cart, rank, 2, coords);
    printf("[rank %d] coords = (%d, %d)\n", rank, coords[0], coords[1]);

    int up, down, left, right;
    MPI_Cart_shift(cart, 0, 1, &up, &down);
    MPI_Cart_shift(cart, 1, 1, &left, &right);

    printf("[rank %d] neighbors -> up:%d  down:%d  left:%d  right:%d\n",
           rank, up, down, left, right);

    MPI_Finalize();
    return 0;
}
