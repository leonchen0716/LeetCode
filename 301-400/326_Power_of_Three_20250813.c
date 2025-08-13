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
// Given an integer n, return true if it is a power of three. Otherwise, return false.
//
// An integer n is a power of three, if there exists an integer x such that n == 3x.
//
// Constraints:
//
// -2^31 <= n <= 2^31 - 1
//
bool isPowerOfThree(int n) {
  if (n <= 0) {
    return false;
  }
  if (n == 1) {
    return true;
  }
  while (n > 1) {
    if (n % 3 != 0) {
      return false;
    }
//    if (n == 3) {
//      return true;
//    }
    n /= 3;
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
  // Input: n = 27
  // Output: true
  // Explanation: 27 = 33
  // Example 2:
  //
  // Input: n = 0
  // Output: false
  // Explanation: There is no x where 3x = 0.
  // Example 3:
  //
  // Input: n = -1
  // Output: false
  // Explanation: There is no x where 3x = (-1).
  //
  printf ("\n\n");


  Result = isPowerOfThree (27);
  if (Result) {
    printf ("The test reuslt is passed and the isPowerOfThree (27) is %s\n", Result ? "True" : "False");
  } else {
    printf ("The test reuslt is failed. The expected result is %s but the result is %s\n", "True", "False");
  }

  Result = isPowerOfThree (0);
  if (!Result) {
    printf ("The test reuslt is passed and the isPowerOfThree (0) is %s\n", Result ? "True" : "False");
  } else {
    printf ("The test reuslt is failed. The expected result is %s but the result is %s\n", "False", "True");
  }

  Result = isPowerOfThree (-1);
  if (!Result) {
    printf ("The test reuslt is passed and the isPowerOfThree (-1) is %s\n", Result ? "True" : "False");
  } else {
    printf ("The test reuslt is failed. The expected result is %s but the result is %s\n", "False", "True");
  }

  Result = isPowerOfThree (54);
  if (!Result) {
    printf ("The test reuslt is passed and the isPowerOfThree (54) is %s\n", Result ? "True" : "False");
  } else {
    printf ("The test reuslt is failed. The expected result is %s but the result is %s\n", "False", "True");
  }

  Result = isPowerOfThree (81);
  if (Result) {
    printf ("The test reuslt is passed and the isPowerOfThree (81) is %s\n", Result ? "True" : "False");
  } else {
    printf ("The test reuslt is failed. The expected result is %s but the result is %s\n", "True", "False");
  }

  return 0;
}