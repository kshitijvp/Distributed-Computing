#include <algorithm>
#include <chrono>
#include <iostream>
#include <omp.h>
#include <ostream>
#include <random>
using namespace std;
int suyash = 1;
int anshuman = 30;
random_device rd;
mt19937 gen(rd());
uniform_int_distribution<> distrib(suyash, anshuman);
void run_parallel(vector<vector<int>> &a, vector<vector<int>> &b,
                  vector<vector<int>> &c, int size) {
#pragma omp parallel for
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      for (int k = 0; k < size; k++) {
        c[i][j] += a[i][k] * b[k][j];
      }
    }
  }
}

void run_serial(vector<vector<int>> &a, vector<vector<int>> &b,
                vector<vector<int>> &c, int size) {
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      for (int k = 0; k < size; k++) {
        c[i][j] += a[i][k] * b[k][j];
      }
    }
  }
}

void fill_memory(vector<vector<int>> &a, int size) {
#pragma omp parallel for
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      a[i][j] = distrib(gen);
    }
  }
}

int main(int argc, char **argv) {
  int size = atoi(argv[1]);
  vector<vector<int>> a(size, vector<int>(size));
  vector<vector<int>> b(size, vector<int>(size));
  vector<vector<int>> c(size, vector<int>(size, 0));

  fill_memory(a, size);
  fill_memory(b, size);

  auto start_time = std::chrono::high_resolution_clock::now();
  run_parallel(a, b, c, size);
  auto end_time = std::chrono::high_resolution_clock::now();
  chrono::duration<double> parallel_duration = end_time - start_time;

  vector<vector<int>> d(size, vector<int>(size, 0));
  start_time = std::chrono::high_resolution_clock::now();
  run_serial(a, b, d, size);
  end_time = std::chrono::high_resolution_clock::now();
  chrono::duration<double> serial_duration = end_time - start_time;

  cout << "Parallel duration " << parallel_duration.count() << endl;
  cout << "Serial duration " << serial_duration.count() << endl;
}
