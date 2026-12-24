/* 2D heat diffusion (5-point stencil) - OpenMP. Usage: ./heat_omp N STEPS */
#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#define ID(i,j) ((size_t)(i)*(N+2)+(j))

int main(int argc, char **argv) {
    int N = argc > 1 ? atoi(argv[1]) : 512, steps = argc > 2 ? atoi(argv[2]) : 1000;
    double *u = calloc((size_t)(N+2)*(N+2), sizeof *u);
    double *v = calloc((size_t)(N+2)*(N+2), sizeof *v);
    if (!u || !v) return 1;
    for (int j = 0; j < N+2; j++) u[ID(0,j)] = v[ID(0,j)] = 100.0;  /* top edge hot */

    double start = omp_get_wtime();
    for (int s = 0; s < steps; s++) {
        #pragma omp parallel for schedule(static)
        for (int i = 1; i <= N; i++)
            for (int j = 1; j <= N; j++)
                v[ID(i,j)] = 0.25 * (u[ID(i-1,j)] + u[ID(i+1,j)] + u[ID(i,j-1)] + u[ID(i,j+1)]);
        double *t = u; u = v; v = t;
    }
    double elapsed = omp_get_wtime() - start;

    double sum = 0;
    #pragma omp parallel for reduction(+:sum)
    for (int i = 1; i <= N; i++)
        for (int j = 1; j <= N; j++) sum += u[ID(i,j)];
    printf("omp threads=%d N=%d steps=%d sum=%.6f time=%.4f\n",
           omp_get_max_threads(), N, steps, sum, elapsed);

    free(u); free(v);
    return 0;
}
