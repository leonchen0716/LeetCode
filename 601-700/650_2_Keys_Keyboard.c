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
//There is only one character 'A' on the screen of a notepad. You can perform two operations on this notepad for each step:
//
//Copy All: You can copy all the characters present on the screen (a partial copy is not allowed).
//Paste: You can paste the characters which are copied last time.
//Given an integer n, return the minimum number of operations to get the character 'A' exactly n times on the screen.
//
int minSteps(int n){
  //  1: 0
  //  2: 2
  //  3: 3
  //  4: 4
  //  5: 5
  //  6: 5
  //  7: 7
  //  8: 6
  //  9: 6
  //  10: 7
  //  11: 11
  //  12: 7
  //  13: 13
  //  14: 9
  //  15: 8
  //  16: 8
  //  17: 17
  //  18  8
  //                              =============3============= + =============3=============
  //  ex: 9.                     (1) copy (2) paste (3) paste (4) copy (5) paste (6) paste
  //          ========2======== + =============3============= + =============3=============
  //  ex: 18  (1) copy (2) paste (3) copy (4) paste (5) paste (6) copy (7) paste (8) paste
  //
  //
  int Index;
  int Res;

  Res = 0;
  for (Index = 2; Index <= n; Index++) {
    while (n % Index == 0) {
      Res += Index;
      n /= Index;
    }
  }
  return Res;
}
//
// Example 1:
//
// Input: n = 3
// Output: 3
// Explanation: Intitally, we have one character 'A'.
// In step 1, we use Copy All operation.
// In step 2, we use Paste operation to get 'AA'.
// In step 3, we use Paste operation to get 'AAA'.
// Example 2:
//
// Input: n = 1
// Output: 0
//
void
main (
  void
  )
{
  printf ("minSteps is %d\n", minSteps (3));
  printf ("minSteps is %d\n", minSteps (1));
  printf ("minSteps is %d\n", minSteps (18));
}

