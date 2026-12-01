#include "sum_mod.h"

#include <array>
#include <random>

#include <folly/Benchmark.h>
#include <folly/BenchmarkUtil.h>
#include <folly/init/Init.h>

namespace {
constexpr int elements = 64;
std::array<int, elements> values;
} // namespace

BENCHMARK(sum_mod_inlined, iterations) {
  while (iterations-- > 0) {
    // Keep the reduction inside the timed loop.
    folly::makeUnpredictable(values);
    folly::doNotOptimizeAway(sum_mod(values.data(), elements, 8));
  }
}

BENCHMARK(sum_mod_out_of_line, iterations) {
  while (iterations-- > 0) {
    folly::makeUnpredictable(values);
    folly::doNotOptimizeAway(call_sum_mod(values.data(), elements, 8));
  }
}

int main(int argc, char** argv) {
  const folly::Init init(&argc, &argv);
  std::mt19937 random(123);
  std::uniform_int_distribution<int> sample(-1024, 1024);
  for (int& value : values) {
    value = sample(random);
  }
  folly::runBenchmarks();
}
