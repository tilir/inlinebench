#include "work.h"

#include <charconv>
#include <cstdio>
#include <string_view>

#include <folly/Benchmark.h>
#include <folly/init/Init.h>
namespace {
unsigned elements = 10;
unsigned long seed = 0x12345678UL;

template <typename T>
bool parseUnsigned(std::string_view value, T& result) {
  const char* end = value.data() + value.size();
  const auto [ptr, error] = std::from_chars(value.data(), end, result);
  return error == std::errc{} && ptr == end;
}
} // namespace

void measure_inline(unsigned iterations) {
  const unsigned size = elements;
  WorkArray values = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
  unsigned long random = seed;
  while (iterations-- > 0) {
    inline_work(values, size, random);
  }
}

void measure_noinline(unsigned iterations) {
  const unsigned size = elements;
  WorkArray values = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
  unsigned long random = seed;
  while (iterations-- > 0) {
    call_shuffle(values, size, random);
  }
}

BENCHMARK(inlined, iterations) {
  measure_inline(iterations);
}

BENCHMARK(out_of_line, iterations) {
  measure_noinline(iterations);
}

int main(int argc, char** argv) {
  for (int i = 1; i < argc; ++i) {
    const std::string_view argument(argv[i]);
    constexpr std::string_view sizeOption = "--elements=";
    constexpr std::string_view seedOption = "--seed=";
    if (argument == "--help") {
      std::puts("Usage: inline-bench [--elements=0|2..10] [--seed=UNSIGNED_DECIMAL]");
      return 0;
    }
    if (argument.starts_with(sizeOption) &&
        parseUnsigned(argument.substr(sizeOption.size()), elements) &&
        elements != 1 && elements <= 10) {
      continue;
    }
    if (argument.starts_with(seedOption) &&
        parseUnsigned(argument.substr(seedOption.size()), seed)) {
      continue;
    }
    std::fprintf(stderr, "Invalid argument: %s\n", argv[i]);
    return 2;
  }

  argc = 1;
  argv[1] = nullptr;
  const folly::Init init(&argc, &argv);
  for (const auto& result : folly::detail::runBenchmarksWithResults()) {
    std::printf("%s\t%.17g\n", result.name.c_str(), result.timeInNs);
  }
}
