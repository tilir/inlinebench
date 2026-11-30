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
target_compile_features(inline-bench PRIVATE cxx_std_20)
target_link_libraries(inline-bench PRIVATE Folly::follybenchmark Folly::folly)
set_target_properties(inline-bench PROPERTIES INTERPROCEDURAL_OPTIMIZATION FALSE)
target_compile_options(inline-bench PRIVATE -fno-lto)
target_link_options(inline-bench PRIVATE -fno-lto)

add_custom_target(plot
  COMMAND "${Ruby_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/run.rb"
          "$<TARGET_FILE:inline-bench>" "${GNUPLOT_EXECUTABLE}"
          "${CMAKE_CURRENT_BINARY_DIR}/results"
  DEPENDS inline-bench
  USES_TERMINAL
  VERBATIM)
