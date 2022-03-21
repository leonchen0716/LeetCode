#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <limits.h>
#include "uthash.h"

//
// Given a positive integer, check whether it has alternating bits: namely,
// if two adjacent bits will always have different values.
//
// Runtime: 2 ms
// Memory Usage: 5.4 MB
//
bool hasAlternatingBits(int n){
  int  Cur;

  Cur = (n & 1);
  n >>= 1;
  while (n != 0) {
    if (Cur == (n & 1)) {
      return false;
    }
    Cur = (n & 1);
    n >>= 1;
  }
  return true;
}
//
// Example 1:
//
// Input: n = 5
// Output: true
// Explanation: The binary representation of 5 is: 101
// Example 2:
//
// Input: n = 7
// Output: false
// Explanation: The binary representation of 7 is: 111.
// Example 3:
//
// Input: n = 11
// Output: false
// Explanation: The binary representation of 11 is: 1011.
//
void
main (
  void
  )
{
  printf ("hasAlternatingBits is %s\n", hasAlternatingBits (5) ? "True" : "False");
  printf ("hasAlternatingBits is %s\n", hasAlternatingBits (7) ? "True" : "False");
  printf ("hasAlternatingBits is %s\n", hasAlternatingBits (7) ? "True" : "False");
}


