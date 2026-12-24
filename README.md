# 2D Heat Diffusion: Serial, OpenMP, MPI, Hybrid

Square plate, top edge 100, other edges 0. Har step: naya point = 4 padosiyon ka average.

    make
    ./heat_serial 512 1000
    OMP_NUM_THREADS=4 ./heat_omp 512 1000
    mpirun -np 4 ./heat_mpi 512 1000
    OMP_NUM_THREADS=2 mpirun --bind-to none -np 2 ./heat_hybrid 512 1000
    bash run.sh          # saare timings (cluster par: sbatch run.sh)
    python3 plot.py      # results/heatmap.png, results/speedup.png

Correctness: same N aur STEPS par sabka `sum` match hona chahiye.
