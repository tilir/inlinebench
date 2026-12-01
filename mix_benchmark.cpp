#include "benchmark_args.h"
#include "mix.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdio>
#include <random>
#include <string_view>
#include <utility>

#include <folly/Benchmark.h>
#include <folly/BenchmarkUtil.h>
#include <folly/init/Init.h>

namespace {
std::array<unsigned, 1024> initial_values;

template <auto Mix, std::size_t... I>
[[gnu::noinline]] void sweep(unsigned* values, std::index_sequence<I...>) {
  // Braced expansion avoids Clang's expression nesting limit at 1024 sites.
  [[maybe_unused]] const int evaluated[] = {(values[I] = Mix(values[I]), 0)...};
}

template <std::size_t Sites, auto Mix>
unsigned measure(unsigned iterations) {
  std::array<unsigned, Sites> values;
  BENCHMARK_SUSPEND {
    std::copy_n(initial_values.begin(), Sites, values.begin());
  }
  for (unsigned i = 0; i < iterations; ++i) {
    sweep<Mix>(values.data(), std::make_index_sequence<Sites>{});
    folly::doNotOptimizeAway(values);
  }
  return iterations;
}

template <std::size_t Sites>
void register_benchmarks() {
  folly::addBenchmark(__FILE__, "inlined", measure<Sites, mix>);
  folly::addBenchmark(__FILE__, "out_of_line", measure<Sites, call_mix>);
}
} // namespace

int main(int argc, char** argv) {
  unsigned sites = 16;
  unsigned long long seed = 123;
  for (int i = 1; i < argc; ++i) {
    const std::string_view argument(argv[i]);
    constexpr std::string_view sitesOption = "--sites=";
    constexpr std::string_view seedOption = "--seed=";
    if (argument == "--help") {
      std::puts("Usage: mix-bench [--sites=16|64|128|256|512|1024] [--seed=UNSIGNED_DECIMAL]");
      return 0;
    }
    if ((argument.starts_with(sitesOption) &&
         parseUnsigned(argument.substr(sitesOption.size()), sites)) ||
        (argument.starts_with(seedOption) &&
         parseUnsigned(argument.substr(seedOption.size()), seed))) {
      continue;
    }
    std::fprintf(stderr, "Invalid argument: %s\n", argv[i]);
    return 2;
  }

  argc = 1;
  argv[1] = nullptr;
  const folly::Init init(&argc, &argv);
  switch (sites) {
  case 16:
    register_benchmarks<16>();
    break;
  case 64:
    register_benchmarks<64>();
    break;
  case 128:
    register_benchmarks<128>();
    break;
  case 256:
    register_benchmarks<256>();
    break;
  case 512:
    register_benchmarks<512>();
    break;
  case 1024:
    register_benchmarks<1024>();
    break;
  default:
    std::fputs("--sites must be 16, 64, 128, 256, 512, or 1024\n", stderr);
    return 2;
  }

  std::mt19937_64 random(seed);
  for (unsigned& value : initial_values) {
    value = static_cast<unsigned>(random());
  }
  for (const auto& result : folly::detail::runBenchmarksWithResults()) {
    std::printf("%s\t%.17g\n", result.name.c_str(), result.timeInNs);
  }
}
