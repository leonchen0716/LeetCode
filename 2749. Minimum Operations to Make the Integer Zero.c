#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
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

int BitCount (long long Value) {
  int   Cnt;

  Cnt = 0;
  while (Value != 0) {
    if ((Value & 1) != 0) {
      Cnt++;
    }
    Value >>= 1;
  }
  return Cnt;
}

//
// You are given two integers num1 and num2.
//
// In one operation, you can choose integer i in the range [0, 60] and subtract 2i + num2 from num1.
//
// Return the integer denoting the minimum number of operations needed to make num1 equal to 0.
//
// If it is impossible to make num1 equal to 0, return -1.
//
// Constraints:
//
// 1 <= num1 <= 109
// -10^9 <= num2 <= 10^9
//
// Runtime  0     ms  Beats 100.00%
// Memory   8.14  MB  Beats 16.67%
//
int makeTheIntegerZero(int num1, int num2) {
  int          Steps;
  long long    Target;
  int          Bits;


  //
  // Refer to https://leetcode.com/problems/minimum-operations-to-make-the-integer-zero/solutions/3679094/linear-search-on-answer-ft-bit-count/?envType=daily-question&envId=2025-09-05
  //
  if (num2 > num1) {
    return -1;
  }
  if (num1 == 0) {
    return 0;
  }

  for (Steps = 1; Steps <= 60; Steps++) {
    Target = (long long)num1 - (long long)Steps * num2;
    if (Target > 0) {
      Bits = BitCount (Target);
      if (Bits <= Steps && Steps <= Target) {
        return Steps;
      }
    }
  }
  return -1;

}
#if 0
//
// The sample solution. very short.
//
int makeTheIntegerZero(int num1, int num2) {
    int k = 1;
    while (1) {
        long long x = (long long)num1 - (long long)num2 * k;
        if (x < k) {
            return -1;
        }
        if (k >= __builtin_popcountll(x)) {
            return k;
        }
        k++;
    }
}
#endif
int
main (
  void
  )
{
  int  Result;
  //
  // Example 1:
  //
  // Input: num1 = 3, num2 = -2
  // Output: 3
  // Explanation: We can make 3 equal to 0 with the following operations:
  // - We choose i = 2 and subtract 22 + (-2) from 3, 3 - (4 + (-2)) = 1.
  // - We choose i = 2 and subtract 22 + (-2) from 1, 1 - (4 + (-2)) = -1.
  // - We choose i = 0 and subtract 20 + (-2) from -1, (-1) - (1 + (-2)) = 0.
  // It can be proven, that 3 is the minimum number of operations that we need to perform.
  // Example 2:
  //
  // Input: num1 = 5, num2 = 7
  // Output: -1
  // Explanation: It can be proven, that it is impossible to make 5 equal to 0 with the given operation.
  //
  printf ("\n\n");

  Result = makeTheIntegerZero (3, -2);
  if (Result  == 3) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 3, Result);
  }


  Result = makeTheIntegerZero (5, 7);
  if (Result  == -1) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", -1, Result);
  }


  Result = makeTheIntegerZero (16, 10);
  if (Result  == -1) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", -1, Result);
  }

  return 0;
}