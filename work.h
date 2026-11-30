#pragma once

#include <atomic>

#include <folly/BenchmarkUtil.h>

using WorkArray = unsigned[10];

[[gnu::always_inline]] inline void inline_work(
    WorkArray& values, unsigned size, unsigned long& random) {
  if (size == 0) {
    // Emit no instructions, but keep the timed loop from disappearing.
    std::atomic_signal_fence(std::memory_order_seq_cst);
    return;
  }

  // Fisher–Yates with a local linear congruential generator.
  for (unsigned i = size; i > 1; --i) {
    random = random * 1664525UL + 1013904223UL;
    const unsigned j = (random >> 16) % i;
    const unsigned tmp = values[i - 1];
    values[i - 1] = values[j];
    values[j] = tmp;
  }
  folly::doNotOptimizeAway(values);
}

[[gnu::noinline]] void call_shuffle(
    WorkArray& values, unsigned size, unsigned long& random);
