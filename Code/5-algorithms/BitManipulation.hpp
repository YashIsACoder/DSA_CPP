#pragma once

#include <cstdint>

bool getBit(uint32_t n, int i) { 
  return ((n >> i) & 1) != 0;
}

uint32_t setBit(uint32_t n, int i) { 
  return n | (1u << i);
}

uint32_t clearBit(uint32_t n, int i) { 
  return n & ~(1u << i);
}

uint32_t updateBit(uint32_t n, int i, bool value) { 
  uint32_t res{};
  res = clearBit(n, i);
  if (value) res = setBit(n, i);
  return res;
}

int countBits(uint32_t n) {
  if (n == 0) return 0;
  int c = 1;
  while (n &= (n - 1)) c++;
  return c;
}

bool isPowerOfTwo(uint32_t n) {
  return (n != 0) && ((n & (n - 1)) == 0);
}

uint32_t lowestSetBit(uint32_t n) {
  return n & -n;
}

// Helper: a mask of the k lowest bits (0 <= k <= 32). Shifting a 32-bit value by 32 is undefined, so k == 32 needs care.
uint32_t lowMask(int k) { 
  if (k >= 32) return 0xFFFFFFFFu;
  return (1u << k) - 1;
}  

uint32_t insertBits(uint32_t N, uint32_t M, int i, int j) { 
  int w = j - i + 1;

  uint32_t windowMask = lowMask(w) << i;

  return (N & ~windowMask) | ((M << i) & windowMask);
}

uint32_t swapOddEven(uint32_t n) { 
    uint32_t even_bits = n & 0xAAAAAAAAu; 
    uint32_t odd_bits  = n & 0x55555555u; 
    return (even_bits >> 1) | (odd_bits << 1);
} 

int longestOneRunAfterFlip(uint32_t n) { 
    if (~n == 0) return 32;

    int max_length = 1; 
    int prev_length = 0; 
    int curr_length = 0; 
    
    while (n != 0) { 
        if ((n & 1) == 0) { 
            prev_length = ((n >> 1) & 1) == 0 ? 0 : curr_length; 
            curr_length = 0; 
        } else { 
            curr_length++; 
        } 
        max_length = std::max(curr_length + prev_length + 1, max_length); 
        n = n >> 1; 
    } 
    return max_length; 
}
