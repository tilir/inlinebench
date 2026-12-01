#pragma once

[[gnu::always_inline]] inline int sum_mod(const int* values, int n, int m) {
  int sum = 0;
  for (int i = 0; i < n; ++i) {
    sum += values[i] % m;
  }
  return sum;
}

[[gnu::noinline]] int call_sum_mod(const int* values, int n, int m);
