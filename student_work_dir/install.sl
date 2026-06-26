#!/bin/bash
#SBATCH --cpus-per-task=8
#SBATCH --mem-per-cpu=16GB
#SBATCH --time=02:00:00
#SBATCH --output=slurm_job.out
#SBATCH --error=slurm_job.err

echo "Start time"
date +%T

# Clean environment and load C++ compatible modules
module purge
module load apptainer

# Build gem5
cd ..
apptainer exec ~/ee457_gem5_ubuntu22.04 scons build/X86/gem5.opt -j 16 # -j specifies number of CPUs

# Build m5
cd util/m5
apptainer exec ~/ee457_gem5_ubuntu22.04 scons build/x86/out/m5 -j 8

echo "Completed build"

echo "End time"
date +%T

