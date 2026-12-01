#pragma once

#include <charconv>
#include <string_view>

template <typename T>
bool parseUnsigned(std::string_view value, T& result) {
  const char* end = value.data() + value.size();
  const auto [ptr, error] = std::from_chars(value.data(), end, result);
  return error == std::errc{} && ptr == end;
}
