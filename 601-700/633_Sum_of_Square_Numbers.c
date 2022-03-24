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
// Given a non-negative integer c, decide whether there're
// two integers a and b such that a2 + b2 = c.
//
// Runtime: 0 ms
// Memory Usage: 5.7 MB
//
bool judgeSquareSum(int c){
  long long   Left;
  long long  Right;
  long long  Result;

  //
  // Using two pointer to improve performance.
  // need use long long to prevent from overflow.
  //
  Right = (int)sqrt (c);
  if (Right * Right == c) {
    return true;
  }
  Left = 1;
  while (Left <= Right) {
    Result = Left * Left + Right * Right;
    if (Result > c) {
      Right--;
    } else if (Result < c) {
      Left++;
    } else {
      printf ("Left is %d and Right is %d\n", Left, Right);
      return true;
    }
  }
  return false;

}
//
// Example 1:
//
// Input: c = 5
// Output: true
// Explanation: 1 * 1 + 2 * 2 = 5
// Example 2:
//
// Input: c = 3
// Output: false
//
void
main (
  void
  )
{
  printf ("judgeSquareSum is %d\n", judgeSquareSum (5));
  printf ("judgeSquareSum is %d\n", judgeSquareSum (3));
  printf ("judgeSquareSum is %d\n", judgeSquareSum (8));
}