#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"
//
// Given an integer n, return true if it is a power of four. Otherwise, return false.
//
// An integer n is a power of four, if there exists an integer x such that n == 4^x.
//
// Constraints:
//
// -2^31 <= n <= 2^31 - 1
//
// Runtime   0    ms  Beats  100.00%
// Memory    7.83 MB  Beats  27.53%
//
bool isPowerOfFour(int n) {
  if (n <= 0) {
    return false;
  }
  if (n == 1) {
    return true;
  }
  while (n > 1) {
    if (n % 4 != 0) {
      return false;
    }
    n /= 4;
  }
  return true;
}

int
main (
  void
  )
{
  bool Result;
  //
  // Example 1:
  //
  // Input: n = 16
  // Output: true
  // Example 2:
  //
  // Input: n = 5
  // Output: false
  // Example 3:
  //
  // Input: n = 1
  // Output: true
  //
  printf ("\n\n");


  Result = isPowerOfFour (16);
  if (Result) {
    printf ("The test reuslt is passed and the isPowerOfFour (16) is %s\n", Result ? "True" : "False");
  } else {
    printf ("The test reuslt is failed. The expected result is %s but the result is %s\n", "True", "False");
  }

  Result = isPowerOfFour (5);
  if (!Result) {
    printf ("The test reuslt is passed and the isPowerOfFour (5) is %s\n", Result ? "True" : "False");
  } else {
    printf ("The test reuslt is failed. The expected result is %s but the result is %s\n", "False", "True");
  }


  Result = isPowerOfFour (1);
  if (Result) {
    printf ("The test reuslt is passed and the isPowerOfFour (1) is %s\n", Result ? "True" : "False");
  } else {
    printf ("The test reuslt is failed. The expected result is %s but the result is %s\n", "True", "False");
  }


  return 0;
}