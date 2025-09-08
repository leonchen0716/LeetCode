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

bool NonZero (int  Val) {

  while (Val >= 9) {
    if (Val % 10 == 0) {
      return false;
    }
    Val /= 10;
  }
  return true;
}
//
// No-Zero integer is a positive integer that does not contain any 0 in its decimal representation.
//
// Given an integer n, return a list of two integers [a, b] where:
//
// a and b are No-Zero integers.
// a + b = n
// The test cases are generated so that there is at least one valid solution. If there are many valid solutions, you can return any of them.
//
// Runtime  0    ms  Beats  100.00%
// Memory   8.16 MB  Beats  85.71%
//
//
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* getNoZeroIntegers(int n, int* returnSize) {
#if 0
  int  *Res;
  int  A;
  int  B;
  int  Base;

  Res = calloc (2, sizeof (int));
  *returnSize = 2;

  Base = 1;
  //
  // if n <= 18, just use n / 2 + n % 2 and n / 2.
  // if n >=19, it has two cases
  // 1. n % 10 >= 2, just use (n % 10) / 2 + n % 2 and (n % 10) / 2.
  // 2. n % 10 <= 2 (0 or 1), use (10 + n % 10) / 2 + n % 2 and (10 + n % 10) / 2.
  // And then we can find the right value.
  //
  while (n >= 19) {
    if (n % 10 <= 1) {
       A = (10 + n % 10) / 2 + n % 2;
       B = (10 + n % 10) / 2;
       n /= 10;
       n--;
    } else {
       A = (n % 10) / 2 + n % 2;
       B = (n % 10) / 2;
       n /= 10;
    }
    Res[0] += Base * (A % 10);
    Res[1] += Base * (B % 10);
    Base *= 10;
  }
  A = n / 2 + n % 2;
  B = n / 2;
  Res[0] += Base * (A % 10);
  Res[1] += Base * (B % 10);

  return Res;
#endif
  int *Res;

  Res = malloc (2 * sizeof (int));
  *returnSize = 2;
  for (int i = 1; i < n; i++) {
    if (NonZero (i) && NonZero (n - i)) {
      Res[0] = i;
      Res[1] = n - i;
      break;
    }
  }
  return Res;
}

bool IsNonZero (int  *Nums, int Size) {
  int  Val;


  for (int i = 0; i < Size; i++) {
    Val = Nums[i];
    while (Val >= 9) {
      if (Val % 10 == 0) {
        return false;
      }
      Val /= 10;
    }
  }
  return true;
}

int
main (
  void
  )
{
  int          *Result;
  int          Size;
  //
  // Example 1:
  //
  // Input: n = 2
  // Output: [1,1]
  // Explanation: Let a = 1 and b = 1.
  // Both a and b are no-zero integers, and a + b = 2 = n.
  // Example 2:
  //
  // Input: n = 11
  // Output: [2,9]
  // Explanation: Let a = 2 and b = 9.
  // Both a and b are no-zero integers, and a + b = 11 = n.
  // Note that there are other valid answers as [8, 3] that can be accepted.
  //
  printf ("\n\n");


  Result = getNoZeroIntegers (2, &Size);
  PrintArray (Result, Size);
  if (Result[0] + Result[1] == 2 && IsNonZero (Result, Size)) {
    printf ("The test reuslt is passed.\n");
  } else {
    printf ("The test reuslt is failed.\n");
  }

  Result = getNoZeroIntegers (11, &Size);
  PrintArray (Result, Size);
  if (Result[0] + Result[1] == 11 && IsNonZero (Result, Size)) {
    printf ("The test reuslt is passed.\n");
  } else {
    printf ("The test reuslt is failed.\n");
  }

  Result = getNoZeroIntegers (19, &Size);
  PrintArray (Result, Size);
  if (Result[0] + Result[1] == 19 && IsNonZero (Result, Size)) {
    printf ("The test reuslt is passed.\n");
  } else {
    printf ("The test reuslt is failed.\n");
  }

  Result = getNoZeroIntegers (214, &Size);
  PrintArray (Result, Size);
  if (Result[0] + Result[1] == 214 && IsNonZero (Result, Size)) {
    printf ("The test reuslt is passed.\n");
  } else {
    printf ("The test reuslt is failed.\n");
  }

  return 0;
}