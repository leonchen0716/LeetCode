#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

PrintTwoDimensionalArray (int ** matrix, int matrixSize, int matrixColSize) {

  int Row;
  int Col;

  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixColSize; Col++) {
       printf ("  %3d", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");

}

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}


//
// You are given an integer n. We reorder the digits in any order (including the original order)
// such that the leading digit is not zero.
//
// Return true if and only if we can do this so that the resulting number is a power of two.
//
// Constraints:
//
// 1 <= n <= 10^9
//
// Runtime  0    ms  Beats  100.00%
// Memory   7.96 MB  Beats  66.67%
//
//
bool reorderedPowerOf2(int n) {
  int   Record[10];
  int   Current[10] = {0};
  int   Index;
  int   Num;
  int   Value;

  while (n != 0) {
    Current[n % 10]++;
    n /= 10;
  }
  for (Index = 0; Index < 31; Index++) {
    Value = 1 << Index;
    memset (Record, 0, 10 * sizeof (int));
    while (Value != 0) {
      Record[Value % 10]++;
      Value /= 10;
    }
    for (Num = 0; Num < 10; Num++) {
      if (Current[Num] != Record[Num]) {
        break;
      }
    }
    if (Num == 10) {
      return true;
    }
  }

  return false;

}


int
main (
  void
  )
{

  bool          Result;
  //
  //  Example 1:
  //
  //  Input: n = 1
  //  Output: true
  //  Example 2:
  //
  //  Input: n = 10
  //  Output: false
  //
  printf ("\n\n");

  Result = reorderedPowerOf2 (1);
  if (Result) {
    printf ("reorderedPowerOf2 (1) is true and result is passed\n");
  } else {
    printf ("reorderedPowerOf2 (1) is true and but it shows false, the result is failed\n");
  }

  Result = reorderedPowerOf2 (10);
  if (!Result) {
    printf ("reorderedPowerOf2 (10) is false and result is passed\n");
  } else {
    printf ("reorderedPowerOf2 (10) is false and but it shows true, the result is failed\n");
  }

}