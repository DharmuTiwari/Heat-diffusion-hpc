/* 2D heat diffusion (5-point stencil) - serial. Usage: ./heat_serial N STEPS */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define ID(i,j) ((size_t)(i)*(N+2)+(j))

int main(int argc, char **argv) {
    int N = argc > 1 ? atoi(argv[1]) : 512, steps = argc > 2 ? atoi(argv[2]) : 1000;
    double *u = calloc((size_t)(N+2)*(N+2), sizeof *u);
    double *v = calloc((size_t)(N+2)*(N+2), sizeof *v);
    if (!u || !v) return 1;
    for (int j = 0; j < N+2; j++) u[ID(0,j)] = v[ID(0,j)] = 100.0;  /* top edge hot */

    struct timespec a, b;
    clock_gettime(CLOCK_MONOTONIC, &a);
    for (int s = 0; s < steps; s++) {
        for (int i = 1; i <= N; i++)
            for (int j = 1; j <= N; j++)
                v[ID(i,j)] = 0.25 * (u[ID(i-1,j)] + u[ID(i+1,j)] + u[ID(i,j-1)] + u[ID(i,j+1)]);
        double *t = u; u = v; v = t;
    }
    clock_gettime(CLOCK_MONOTONIC, &b);

    double sum = 0;
    for (int i = 1; i <= N; i++)
        for (int j = 1; j <= N; j++) sum += u[ID(i,j)];
    printf("serial N=%d steps=%d sum=%.6f time=%.4f\n", N, steps, sum,
           (b.tv_sec - a.tv_sec) + (b.tv_nsec - a.tv_nsec) / 1e9);

    FILE *f = fopen("results/heat.csv", "w");   /* for heatmap */
    if (f) {
        for (int i = 1; i <= N; i++)
            for (int j = 1; j <= N; j++) fprintf(f, "%.3f%c", u[ID(i,j)], j == N ? '\n' : ',');
        fclose(f);
    }
    free(u); free(v);
    return 0;
}
