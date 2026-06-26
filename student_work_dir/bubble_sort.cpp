#include <iostream>
#include <gem5/m5ops.h>

using namespace std;

int main(int argc, char* argv[])
{
  // Inialize n
  int n = -1;
  if(argc < 2) {
    cout << "Please enter the size of the data to be sorted." << endl;
    return 1;
  }
  
  n = stoi(argv[1]);
  
  // Initialize data
  int* data = new int[n];
  
  for(int i = 0; i < n; ++i) {
    data[i] = n - i;
  }
  
  // Load huge amount of unrelated data into cache to clear it
  int* dummy = new int[2048];
  for(int i = 0; i < 2048; ++i) {
    dummy[i]++;
  }
  
  m5_reset_stats(0, 0); 
  
  // Bubble sort the elements
  for(int i = n - 1; i > 0; --i) {
    // Bubble up max to the i-th index
    for(int j = 0; j < i; ++j) {
      if(data[j] > data[j + 1]) {
	int temp = data[j];
	data[j] = data[j + 1];
	data[j + 1] = temp;
      }
    }
  }
  
  m5_dump_stats(0, 0); 
  m5_exit(0);
  
  if(argc > 1)
    {
      // Print out first and last 20 elements of sorted array
      for(int i = 0; i < 20; ++i) {
	cout << "data[" << i << "] = " << data[i] << endl;
      }
      
      for(int i = n - 20; i < n; ++i) {
	cout << "data[" << i << "] = " << data[i] << endl;
      }
    }
  
  delete [] dummy;
  delete [] data;
  
  return 0;
}
