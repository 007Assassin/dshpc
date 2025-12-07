#include<mpi.h>
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

int main(int argc,char *argv[]){
    MPI_Init(&argc,&argv);
    int rank,size,mangoes,total;
    MPI_Comm_rank(MPI_COMM_WORLD,&rank);
    MPI_Comm_size(MPI_COMM_WORLD,&size);
    srand(time(NULL)+rank);
    mangoes=5+rand()%16;
    printf("Robot %d picked %d mangoes\n",rank,mangoes);
    MPI_Reduce(&mangoes,&total,1,MPI_INT,MPI_SUM,0,MPI_COMM_WORLD);
    if(rank==0)
     printf("total mangoes picked by %d robots are %d \n",size,total);
    MPI_Finalize();
    return 0; 
}