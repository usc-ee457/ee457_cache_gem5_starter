echo "" > results.txt # Clear out results.txt

# Extract stats for every input size
#for sort_type in "merge_sort"; do
for sort_type in "./merge_sort" "./bubble_sort"; do
    for n in 16 32 64 128 256 512 1024; do
        echo "Running $sort_type with argument $n" >> results.txt
        ../build/X86/gem5.opt cache_cpu.py "$sort_type" "$n"
        grep -m 1 "hostSeconds" m5out/stats.txt >> results.txt
        grep -m 1 "simSeconds" m5out/stats.txt >> results.txt
        grep -m 1 "system.cpu.commitStats0.numInsts" m5out/stats.txt >> results.txt
        grep -m 1 "system.cpu.dcache.overallMissRate::total" m5out/stats.txt >> results.txt
        grep -m 1 "system.cpu.dcache.overallAccesses::total" m5out/stats.txt >> results.txt
        echo "" >> results.txt
    done
done
