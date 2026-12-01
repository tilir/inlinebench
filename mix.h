#pragma once

#include <bit>

[[gnu::always_inline]] inline unsigned mix(unsigned x) {
  switch (x & 7u) {
  case 0:
    return std::rotl(x * 0x1234567u, 3) ^ (x >> 7);
  case 1:
    return std::rotl(x + 0x87654321u, 7) + (x ^ 0xaabbccddu);
  case 2:
    return std::rotl(x ^ 0xdeadbeefu, 17) * 0x12345u;
  case 3:
    return (x * 0x9876543u) ^ std::rotl(x, 11);
  case 4:
    return std::rotl(x + 0x01234567u, 13) ^ (x * 33u);
  case 5:
    return (x ^ 0xfedcba98u) + std::rotl(x, 19);
  case 6:
    return std::rotl(x * 0x1234567u, 23) + (x >> 5);
  default:
    return std::rotl(x ^ 0xabcdef01u, 27) * 0xabcdeu;
  }
}

[[gnu::noinline]] unsigned call_mix(unsigned x);
