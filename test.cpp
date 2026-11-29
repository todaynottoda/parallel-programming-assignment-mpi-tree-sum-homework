#include <mpi.h>
#include <stdio.h>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // 每个进程先计算自己的"局部和"
    // 这里为了演示，用 rank+1 作为局部数据；实际中可以是任意局部计算结果
    double local_sum = rank + 1.0;

    printf("Process %d: initial local_sum = %.1f\n", rank, local_sum);
    fflush(stdout);

    // 树形归约：step = 1, 2, 4, 8, ...
    for (int step = 1; step < size; step *= 2) {

        if (rank % (2 * step) == 0) {
            // 我是接收者：等待 rank+step 发来的局部和
            if (rank + step < size) {
                double received;
                MPI_Recv(&received, 1, MPI_DOUBLE, rank + step, 0,
                    MPI_COMM_WORLD, MPI_STATUS_IGNORE);
                local_sum += received;
                printf("Step %d: process %d received %.1f from process %d, new sum = %.1f\n",
                    step, rank, received, rank + step, local_sum);
                fflush(stdout);
            }
        }
        else if (rank % (2 * step) == step) {
            // 我是发送者：把自己的局部和发给 rank-step
            MPI_Send(&local_sum, 1, MPI_DOUBLE, rank - step, 0, MPI_COMM_WORLD);
            printf("Step %d: process %d sent %.1f to process %d\n",
                step, rank, local_sum, rank - step);
            fflush(stdout);
        }
    }

    if (rank == 0) {
        printf("\n=== Final total sum = %.1f ===\n", local_sum);
        fflush(stdout);
    }

    MPI_Finalize();
    return 0;
}