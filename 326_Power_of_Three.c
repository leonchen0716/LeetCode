#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
//
//Given an integer n, return true if it is a power of three. Otherwise, return false.//
//An integer n is a power of three, if there exists an integer x such that n == 3x.
//
// Input: n = 27
// Output: true
//
// Input: n = 0
// Output: false
//
// Input: n = 9
// Output: true
//
// Input: n = 45
// Output: false
//
// No loop solution.
// Runtime: 81 ms
// Memory Usage: 6.4 MB
//
// loop solution.
// Runtime: 25 ms
// Memory Usage: 6.1 MB
//

bool isPowerOfThree(int n){

#if 0
  int const Max3PowerInt = 1162261467; // 3^19, 3^20 = 3486784401 > MaxInt32

  if (n <= 0 || n > Max3PowerInt) {
    return false;
  }
  return Max3PowerInt % n == 0;
#endif

  int Value;
  int Index;

  if (n <= 0) {
    return false;
  }
  if (n == 1) {
    return true;
  }
  Value = 1;
  for (Index = 0; Index < 19; Index++) {
    Value *= 3;
    if (Value == n) {
      return true;
    }
    if (Value > n) {
      break;
    }
  }
  return false;
}

int
main (
  void
  )
{

  printf ("Is it true ? %d\n", isPowerOfThree(27));
  printf ("Is it true ? %d\n", isPowerOfThree(0));
  printf ("Is it true ? %d\n", isPowerOfThree(9));
  printf ("Is it true ? %d\n", isPowerOfThree(45));
  printf ("Is it true ? %d\n", isPowerOfThree(1));
  printf ("Is it true ? %d\n", isPowerOfThree(1162261467));
  printf ("Is it true ? %d\n", isPowerOfThree(1162261468));
}








