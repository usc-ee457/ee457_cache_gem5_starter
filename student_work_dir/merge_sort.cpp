#include <iostream>
#ifdef GEM5
#include <gem5/m5ops.h>
#endif
using namespace std;

// Uses merge sort to sort the data array
// Directly sorts in data array
// uses scratch array to merge before copying back to data array
void merge_sort(int* data, int* scratch, int size)
{
  // Base
  if(size < 2) { // mwr test
    return;
  }
  
  // Recursive step
  
  // Create calculate bounds/pointers and recurse
  int left_size = size / 2;
  
  merge_sort(data, scratch, left_size);
  merge_sort(data + left_size, scratch, size - left_size);
  
  // Merge step, at this point left half and right half are sorted
  int left_idx = 0;
  int right_idx = left_size;
  int curr_idx = 0;
  
  // Merge into scratch
  while(left_idx < left_size && (right_idx < size)) {
    if(data[left_idx] < data[right_idx]) {
      scratch[curr_idx++] = data[left_idx++];
    }
    else{
      scratch[curr_idx++] = data[right_idx++];
    }
  }
  
  // Append remaining list
  while(left_idx < left_size) {
    scratch[curr_idx++] = data[left_idx++];
  }
  
  while(right_idx < size) {
    scratch[curr_idx++] = data[right_idx++];
  }
  
  // Copy scratch over to data
  for(int i = 0; i < size; ++i) {
    data[i] = scratch[i];
  }
  
}

// Uses merge sort to sort the data array
void merge_sort_unoptimized(int* data, int size)
{
  // Base
  if(size <= 2) {
    if(size == 2 && data[1] < data[0]) {
      int temp = data[0];
      data[0] = data[1];
      data[1] = temp;
    }
    return;
  }
  
  // Recursive step
  
  // Create copies of data and recurse
  int left_size = size / 2;
  int right_size = size - left_size;
  int* left = new int[left_size];
  int* right = new int[right_size];
  
  for(int i = 0; i < left_size; ++i) {
    left[i] = data[i];
  }
  
  for(int i = left_size; i < size; ++i) {
    right[i - left_size] = data[i];
  }
  
  merge_sort_unoptimized(left, left_size);
  merge_sort_unoptimized(right, right_size);
  
  // Merge step
  int left_idx = 0;
  int right_idx = 0;
  int curr_idx = 0;
  
  while(left_idx < left_size && (right_idx < right_size)) {
    if(left[left_idx] < right[right_idx]) {
      data[curr_idx++] = left[left_idx++];
    }
    else{
      data[curr_idx++] = right[right_idx++];
    }
  }
  
  // Append remaining list
  while(left_idx < left_size) {
    data[curr_idx++] = left[left_idx++];
  }
  
  while(right_idx < right_size) {
    data[curr_idx++] = right[right_idx++];
  }
  
  
  // Clean up
  delete [] left;
  delete [] right;
  
}


int main(int argc, char* argv[])
{
  int n = -1;
  if(argc < 2) {
    cout << "Please enter the size of the data to be sorted." << endl;
    return 1;
  }
  
  n = stoi(argv[1]);
  
  // Initialize data
  int* data = new int[n];
  int* scratch = new int[n];
  
  for(int i = 0; i < n; ++i) {
    data[i] = n - i;
  }
  
  // Load huge amount of unrelated data into cache to clear it
  int* dummy = new int[2048];
  for(int i = 0; i < 2048; ++i) {
    dummy[i]++;
  }
  
#ifdef GEM5
  m5_reset_stats(0, 0);
#endif
  
  // Call merge sort
  // merge_sort_unoptimized(data, n);
  merge_sort(data, scratch, n);
  
#ifdef GEM5
  m5_dump_stats(0, 0); 
  m5_exit(0);
#endif
  
  
  if(argc > 2)
    {
      // Print out first and last 20 elements of sorted array
      for(int i = 0; i < 4; ++i) {
	cout << "data[" << i << "] = " << data[i] << endl;
      }
      
      for(int i = n - 4; i < n; ++i) {
	cout << "data[" << i << "] = " << data[i] << endl;
      }
    }
  
  delete [] dummy;
  delete [] data;
  delete [] scratch;
  
  return 0;
}
