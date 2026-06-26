
all: merge_sort bubble_sort

merge_sort: merge_sort.cpp
	g++ -DGEM5 -g merge_sort.cpp -o merge_sort -I../include/ -L ../util/m5/build/x86/out/ -lm5 -O2

bubble_sort: bubble_sort.cpp
	g++ -g bubble_sort.cpp -o bubble_sort -I../include/ -L ../util/m5/build/x86/out/ -lm5 -O2

.PHONY: clean
clean:
	rm -rf merge_sort bubble_sort

