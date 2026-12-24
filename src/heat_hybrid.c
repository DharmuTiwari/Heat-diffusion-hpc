/* 2D heat diffusion - Hybrid MPI+OpenMP. Usage: mpirun -np P ./heat_hybrid N STEPS */
#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>
#include <omp.h>
#define ID(i,j) ((size_t)(i)*(N+2)+(j))

int main(int argc, char **argv) {
    int provided;   /* only the main thread calls MPI */
    MPI_Init_thread(&argc, &argv, MPI_THREAD_FUNNELED, &provided);
    int rank, p;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &p);
    int N = argc > 1 ? atoi(argv[1]) : 512, steps = argc > 2 ? atoi(argv[2]) : 1000;

    int rows = N / p + (rank < N % p);          /* rows owned by this rank */
    double *u = calloc((size_t)(rows+2)*(N+2), sizeof *u);
    double *v = calloc((size_t)(rows+2)*(N+2), sizeof *v);
    if (!u || !v || N < p) MPI_Abort(MPI_COMM_WORLD, 1);
    if (rank == 0)
        for (int j = 0; j < N+2; j++) u[ID(0,j)] = v[ID(0,j)] = 100.0;

    int up = rank > 0 ? rank - 1 : MPI_PROC_NULL;
    int down = rank < p - 1 ? rank + 1 : MPI_PROC_NULL;

    MPI_Barrier(MPI_COMM_WORLD);
    double start = MPI_Wtime();
    for (int s = 0; s < steps; s++) {
        /* ghost row exchange; Sendrecv avoids deadlock */
        MPI_Sendrecv(&u[ID(1,0)], N+2, MPI_DOUBLE, up, 0,
                     &u[ID(rows+1,0)], N+2, MPI_DOUBLE, down, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        MPI_Sendrecv(&u[ID(rows,0)], N+2, MPI_DOUBLE, down, 1,
                     &u[ID(0,0)], N+2, MPI_DOUBLE, up, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        #pragma omp parallel for schedule(static)
        for (int i = 1; i <= rows; i++)
            for (int j = 1; j <= N; j++)
                v[ID(i,j)] = 0.25 * (u[ID(i-1,j)] + u[ID(i+1,j)] + u[ID(i,j-1)] + u[ID(i,j+1)]);
        double *t = u; u = v; v = t;
    }
    double elapsed = MPI_Wtime() - start, maxt, sum = 0, total;
    #pragma omp parallel for reduction(+:sum)
    for (int i = 1; i <= rows; i++)
        for (int j = 1; j <= N; j++) sum += u[ID(i,j)];
    MPI_Reduce(&sum, &total, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);
    MPI_Reduce(&elapsed, &maxt, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);
    if (rank == 0)
        printf("hybrid procs=%d threads=%d N=%d steps=%d sum=%.6f time=%.4f\n", p, omp_get_max_threads(), N, steps, total, maxt);
    free(u); free(v);
    MPI_Finalize();
    return 0;
}
