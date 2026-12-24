#!/bin/bash
#SBATCH --job-name=heat
#SBATCH --nodes=1
#SBATCH --ntasks=16
#SBATCH --cpus-per-task=1
#SBATCH --time=00:30:00
#SBATCH --output=results/job_%j.out
# Cluster par zaroorat ho to yahan --partition aur "module load ..." lines jodo (lab guide dekho)

cd "${SLURM_SUBMIT_DIR:-.}"
mkdir -p results
make || exit 1
N=2048; STEPS=500
MAX=${MAX:-${SLURM_NTASKS:-4}}     # max cores; laptop par kam ho to: MAX=2 bash run.sh
OUT=results/timings.txt
./heat_serial $N $STEPS | tee $OUT
for t in 1 2 4 8 16; do
    [ $t -le $MAX ] || continue
    OMP_NUM_THREADS=$t OMP_PROC_BIND=false ./heat_omp $N $STEPS | tee -a $OUT
    # --bind-to none: hybrid threads ek hi core par na atkein (OpenMPI)
    OMP_NUM_THREADS=1 mpirun -np $t ./heat_mpi $N $STEPS | tee -a $OUT
done
for p in 2 4 8; do
    [ $p -lt $MAX ] || continue
    OMP_NUM_THREADS=$((MAX/p)) mpirun --bind-to none -np $p ./heat_hybrid $N $STEPS | tee -a $OUT
done
