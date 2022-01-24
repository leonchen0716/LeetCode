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
// The Fibonacci numbers, commonly denoted F(n) form a sequence, called the Fibonacci sequence,
// such that each number is the sum of the two preceding ones, starting from 0 and 1. That is,
//
// Runtime: 4 ms
// Memory Usage: 5.4 MB
//
int fib(int n){
  int Index;
  int First;
  int Second;
  int Result;

  if (n <= 1) {
    return n;
  }
  First  = 0;
  Second = 1;
  for (Index = 2; Index <= n; Index++) {
    Result = First + Second;
    First  = Second;
    Second = Result;
  }
  return Result;
}

//
// Example 1:
//
// Input: n = 2
// Output: 1
// Explanation: F(2) = F(1) + F(0) = 1 + 0 = 1.
// Example 2:
//
// Input: n = 3
// Output: 2
// Explanation: F(3) = F(2) + F(1) = 1 + 1 = 2.
// Example 3:
//
// Input: n = 4
// Output: 3
// Explanation: F(4) = F(3) + F(2) = 2 + 1 = 3.
//
main (
  void
  )
{
  printf ("The Fib is %d\n", fib (0));
  printf ("The Fib is %d\n", fib (1));
  printf ("The Fib is %d\n", fib (2));
  printf ("The Fib is %d\n", fib (3));
  printf ("The Fib is %d\n", fib (4));
  printf ("The Fib is %d\n", fib (5));
  printf ("The Fib is %d\n", fib (6));
  printf ("The Fib is %d\n", fib (7));

}