#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
//
// Given a positive integer n, you can apply one of the following operations:
//
// If n is even, replace n with n / 2.
// If n is odd, replace n with either n + 1 or n - 1.
// Return the minimum number of operations needed for n to become 1.
//
// Runtime: 0 ms
// Memory Usage: 5.7 MB
//
int integerReplacement(int n){

  int Count;
  if (n == INT_MAX) {
    return 32;
  }
  Count = 0;
  while (n != 1) {
    if ((n & 1) == 0) {
      n /= 2;
    } else {
      if ((n & 2) != 0 && n != 3) {
        n += 1;
      } else {
        n -= 1;
      }
    }
    Count++;
  }
  return Count;
}
//
// Input: n = 8
// Output: 3
// Explanation: 8 -> 4 -> 2 -> 1
// Example 2:
//
// Input: n = 7
// Output: 4
// Explanation: 7 -> 8 -> 4 -> 2 -> 1
// or 7 -> 6 -> 3 -> 2 -> 1
// Example 3:
//
// Input: n = 4
//
//Output: 2
void
main (
  void
  )
{
  printf ("integerReplacement %d\n", integerReplacement (8));
  printf ("integerReplacement %d\n", integerReplacement (7));
  printf ("integerReplacement %d\n", integerReplacement (3));
  printf ("integerReplacement %d\n", integerReplacement (0x7FFFFFFF));
  printf ("integerReplacement %d\n", integerReplacement (0x7FFFFFFE));
}



