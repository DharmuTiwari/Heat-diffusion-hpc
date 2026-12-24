CFLAGS = -O2 -Wall

all: heat_serial heat_omp heat_mpi heat_hybrid

heat_serial: src/heat_serial.c
	gcc $(CFLAGS) $< -o $@
heat_omp: src/heat_omp.c
	gcc $(CFLAGS) -fopenmp $< -o $@
heat_mpi: src/heat_mpi.c
	mpicc $(CFLAGS) $< -o $@
heat_hybrid: src/heat_hybrid.c
	mpicc $(CFLAGS) -fopenmp $< -o $@

clean:
	rm -f heat_serial heat_omp heat_mpi heat_hybrid
