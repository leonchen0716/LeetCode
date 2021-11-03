#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

//
// Given an integer n, break it into the sum of k positive integers, where k >= 2, and maximize the product of those integers.
//
// Return the maximum product you can get.
//
// Runtime: 0 ms
// Memory Usage: 5.7 MB
//
int integerBreak(int n){
  int Result;
  //
  //   2  - 1 <-- 1*1
  //   3  - 2 <-- 2*1
  //   4  - 4 <-- 4*1
  //   5  - 6 <-- 3*2
  //   6  - 9 <-- 3*3
  //   7  - 12<-- 3*4
  //   8  - 18<-- 3*3*2
  //   9  - 27<-- 3*3*3
  //   10 - 36<-- 3*3*4
  //   11 - 54<-- 3*3*3*2
  //   12 - 81<-- 3*3*3*3
  //   ....
  //
  if (n <= 3) {
    return n - 1;
  }

  Result = 1;
  while (n > 4) {
    Result *= 3;
    n -= 3;
  }
  return Result * n;
}

void
main (
  void
  )
{
  //
  // Input: n = 2
  // Output: 1
  // Explanation: 2 = 1 + 1, 1 x 1 = 1.
  //
  // Input: n = 10
  // Output: 36
  // Explanation: 10 = 3 + 3 + 4, 3 x 3 x 4 = 36
  //

  printf ("the result is %d\n",  integerBreak (2));
  printf ("the result is %d\n",  integerBreak (10));
  printf ("the result is %d\n",  integerBreak (12));
  printf ("the result is %d\n",  integerBreak (3));
  printf ("the result is %d\n",  integerBreak (4));

}




