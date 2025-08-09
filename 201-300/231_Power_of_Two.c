#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

//
// Given an integer n, return true if it is a power of two. Otherwise, return false.
//
// An integer n is a power of two, if there exists an integer x such that n == 2x.
//
// Constraints:
//
// -2^31 <= n <= 2^31 - 1
//
// Runtime 0    ms  Beats  100.00%
// Memory  7.70 MB  Beats  92.11%
//

bool isPowerOfTwo(int n) {
#if 1
  if (n <= 0) {
    return false;
  }

  while (n > 1) {
    if ((n & 1) == 1) {
      return false;
    }
    n >>= 1;
  }
  return true;
#endif
#if 0
  //
  // Check website and find a better solution.
  // Simplify the code to remove unnecessary loop.
  //
  if (n <= 0) {
    return false;
  }

  return !(n & (n -1));

#endif
}


int
main (
  void
  )
{

  bool          Result;

  //
  // Example 1:
  //
  // Input: n = 1
  // Output: true
  // Explanation: 20 = 1
  // Example 2:
  //
  // Input: n = 16
  // Output: true
  // Explanation: 24 = 16
  // Example 3:
  //
  // Input: n = 3
  // Output: false
  //
  printf ("\n\n");

  Result = isPowerOfTwo (1);
  if (Result) {
    printf ("isPowerOfTwo (1) is true and result is passed\n");
  } else {
    printf ("isPowerOfTwo (1) is true and but it shows false, the result is failed\n");
  }

  Result = isPowerOfTwo (16);
  if (Result) {
    printf ("isPowerOfTwo (16) is true and result is passed\n");
  } else {
    printf ("isPowerOfTwo (16) is true and but it shows false, the result is failed\n");
  }

  Result = isPowerOfTwo (3);
  if (!Result) {
    printf ("isPowerOfTwo (3) is false and result is passed\n");
  } else {
    printf ("isPowerOfTwo (3) is false and but it shows true, the result is failed\n");
  }
}