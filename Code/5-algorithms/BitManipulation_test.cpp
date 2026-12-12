#include "academy_test.hpp"
#include <cstdint>
#include <random>
#include "BitManipulation.hpp"

static int slowCount(uint32_t n) { int c = 0; for (int i = 0; i < 32; ++i) c += (n >> i) & 1u; return c; }

TEST(get_set_clear_update) {
  CHECK(getBit(0b1010u, 1));
  CHECK(!getBit(0b1010u, 0));
  CHECK(getBit(0x80000000u, 31));
  CHECK(!getBit(0x7FFFFFFFu, 31));
  CHECK_EQ(setBit(0u, 4), 16u);
  CHECK_EQ(setBit(0xFFu, 4), 0xFFu);
  CHECK_EQ(setBit(0u, 31), 0x80000000u);
  CHECK_EQ(clearBit(0xFFu, 0), 0xFEu);
  CHECK_EQ(clearBit(0u, 7), 0u);
  CHECK_EQ(clearBit(0xFFFFFFFFu, 31), 0x7FFFFFFFu);
  CHECK_EQ(updateBit(0b1000u, 3, false), 0u);
  CHECK_EQ(updateBit(0b1000u, 3, true), 0b1000u);
  CHECK_EQ(updateBit(0u, 5, true), 32u);
  CHECK_EQ(updateBit(0xFFFFFFFFu, 0, false), 0xFFFFFFFEu);
}

TEST(count_bits) {
  CHECK_EQ(countBits(0u), 0);
  CHECK_EQ(countBits(1u), 1);
  CHECK_EQ(countBits(0xFFFFFFFFu), 32);
  CHECK_EQ(countBits(0x80000000u), 1);
  CHECK_EQ(countBits(0xAAAAAAAAu), 16);
  CHECK_EQ(countBits(0b1011u), 3);
  std::mt19937 rng(5);
  for (int i = 0; i < 2000; ++i) { uint32_t v = (uint32_t)rng(); CHECK_EQ(countBits(v), slowCount(v)); }
}

TEST(power_of_two) {
  CHECK(!isPowerOfTwo(0u));
  CHECK(isPowerOfTwo(1u));
  CHECK(isPowerOfTwo(2u));
  CHECK(isPowerOfTwo(1024u));
  CHECK(isPowerOfTwo(0x80000000u));
  CHECK(!isPowerOfTwo(3u));
  CHECK(!isPowerOfTwo(6u));
  CHECK(!isPowerOfTwo(0x80000001u));
  CHECK(!isPowerOfTwo(0xFFFFFFFFu));
  for (int i = 0; i < 32; ++i) CHECK(isPowerOfTwo(1u << i));
}

TEST(lowest_set_bit) {
  CHECK_EQ(lowestSetBit(12u), 4u);
  CHECK_EQ(lowestSetBit(0u), 0u);
  CHECK_EQ(lowestSetBit(1u), 1u);
  CHECK_EQ(lowestSetBit(0x80000000u), 0x80000000u);
  CHECK_EQ(lowestSetBit(0xFFFFFFF0u), 16u);
  CHECK_EQ(lowestSetBit(0b101000u), 8u);
}

TEST(insert_bits_ctci_example) {
  // N = 10000000000, M = 10011, i = 2, j = 6  ->  10001001100
  CHECK_EQ(insertBits(0b10000000000u, 0b10011u, 2, 6), 0b10001001100u);
  CHECK_EQ(insertBits(0xFFFFFFFFu, 0u, 8, 15), 0xFFFF00FFu);
  CHECK_EQ(insertBits(0u, 0b101u, 4, 6), 0b1010000u);
}

TEST(insert_bits_edges) {
  CHECK_EQ(insertBits(0xDEADBEEFu, 0x12345678u, 0, 31), 0x12345678u);   // the mask is the full 32 bits
  CHECK_EQ(insertBits(0u, 1u, 31, 31), 0x80000000u);
  CHECK_EQ(insertBits(0xFFFFFFFFu, 0u, 0, 0), 0xFFFFFFFEu);
  CHECK_EQ(insertBits(0xFFFFFFFFu, 0u, 24, 31), 0x00FFFFFFu);
  CHECK_EQ(insertBits(0xF0F0F0F0u, 0xAu, 4, 7), 0xF0F0F0A0u);
}

TEST(swap_odd_even) {
  CHECK_EQ(swapOddEven(0xAAAAAAAAu), 0x55555555u);
  CHECK_EQ(swapOddEven(0x55555555u), 0xAAAAAAAAu);
  CHECK_EQ(swapOddEven(0u), 0u);
  CHECK_EQ(swapOddEven(0xFFFFFFFFu), 0xFFFFFFFFu);
  CHECK_EQ(swapOddEven(0b1011u), 0b0111u);
  CHECK_EQ(swapOddEven(1u), 2u);
  CHECK_EQ(swapOddEven(0x80000000u), 0x40000000u);
}

TEST(longest_run_after_flip) {
  CHECK_EQ(longestOneRunAfterFlip(1775), 8);    // 11011101111
  CHECK_EQ(longestOneRunAfterFlip(0), 1);
  CHECK_EQ(longestOneRunAfterFlip(1), 2);
  CHECK_EQ(longestOneRunAfterFlip(0b1011), 4);
  CHECK_EQ(longestOneRunAfterFlip(0b10101), 3);
  CHECK_EQ(longestOneRunAfterFlip(0b1111), 5);
}

TEST(high_bit_and_zero_cases) {
  CHECK_EQ(longestOneRunAfterFlip(-1), 32);                     // all ones: nothing to flip
  CHECK_EQ(longestOneRunAfterFlip(0x7FFFFFFF), 32);             // flip the top bit
  CHECK_EQ(longestOneRunAfterFlip((int)0x80000000u), 2);
  CHECK_EQ(longestOneRunAfterFlip((int)0xFFFFFFFEu), 32);
}

ACADEMY_MAIN()
