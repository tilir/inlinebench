cmake_minimum_required(VERSION 3.18)
project(inline_bench LANGUAGES CXX)

if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

set(FOLLY_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../folly/install" CACHE PATH
    "Folly installation prefix")
list(PREPEND CMAKE_PREFIX_PATH "${FOLLY_PATH}")
find_package(folly CONFIG REQUIRED)
find_package(Ruby REQUIRED)
find_program(GNUPLOT_EXECUTABLE NAMES gnuplot REQUIRED)

add_executable(inline-bench benchmark.cpp work.cpp)
add_executable(inline-bench-no-unroll benchmark.cpp work.cpp)
add_executable(sum-mod-bench sum_mod_benchmark.cpp sum_mod.cpp)
add_executable(mix-bench mix_benchmark.cpp mix.cpp)

foreach(benchmark_target IN ITEMS inline-bench inline-bench-no-unroll sum-mod-bench mix-bench)
  target_compile_features(${benchmark_target} PRIVATE cxx_std_20)
  target_link_libraries(${benchmark_target} PRIVATE Folly::follybenchmark Folly::folly)
  set_target_properties(${benchmark_target} PROPERTIES INTERPROCEDURAL_OPTIMIZATION FALSE)
  target_compile_options(${benchmark_target} PRIVATE -fno-lto)
  target_link_options(${benchmark_target} PRIVATE -fno-lto)
endforeach()

# GCC can still completely unroll a loop with a known upper bound.
target_compile_options(inline-bench-no-unroll PRIVATE
  -fno-unroll-loops
  "$<$<CXX_COMPILER_ID:GNU>:--param=max-completely-peeled-insns=0>")

function(add_benchmark_plot plot_target benchmark_target output_dir)
  add_custom_target(${plot_target}
    COMMAND "${Ruby_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/run.rb"
            "$<TARGET_FILE:${benchmark_target}>" "${GNUPLOT_EXECUTABLE}"
            "${CMAKE_CURRENT_BINARY_DIR}/${output_dir}" ${ARGN}
    DEPENDS ${benchmark_target}
    USES_TERMINAL
    VERBATIM)
endfunction()

add_benchmark_plot(plot-inline-bench inline-bench results)
add_benchmark_plot(plot-inline-bench-nounroll inline-bench-no-unroll results-no-unroll)
add_benchmark_plot(plot-mix-bench mix-bench results-mix mix)
