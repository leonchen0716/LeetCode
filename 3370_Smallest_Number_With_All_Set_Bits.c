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

PrintTwoDimensionalBool (bool ** matrix, int matrixSize, int matrixColSize) {

  int Row;
  int Col;

  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixColSize; Col++) {
       printf ("  %3d", matrix [Row][Col] ? 1 : 0);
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

void
PrintStrings (char **matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %s", matrix[Row]);
  }
  printf ("\n");
}

void
PrintlldArray (long long *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3lld", matrix[Row]);
  }
  printf ("\n");
}
//
//
// You are given a positive number n.
//
// Return the smallest number x greater than or equal to n, such that the binary representation of x contains only set bits
//
// Constraints:
//
// 1 <= n <= 1000
//
// Runtime  0    ms  Beats  100.00%
// Memory   8.30 MB  Beats  22.88%
//
int smallestNumber(int n) {
#if 0
  int Res;

  Res = 0;
  for (int i = 1; i < 32; i++) {
    if (1 << i > n) {
      Res = (1 << i) - 1;
      break;
    }
  }
  return Res;
#endif
  int   Res;

  for (Res = 1; Res <= n; Res <<= 1);
  return Res - 1;
}

int
main (
  void
  )
{
  int  Res;
  //
  // Example 1:
  //
  // Input: n = 5
  //
  // Output: 7
  //
  // Explanation:
  //
  // The binary representation of 7 is "111".
  //
  // Example 2:
  //
  // Input: n = 10
  //
  // Output: 15
  //
  // Explanation:
  //
  // The binary representation of 15 is "1111".
  //
  // Example 3:
  //
  // Input: n = 3
  //
  // Output: 3
  //
  // Explanation:
  //
  // The binary representation of 3 is "11".
  //
  printf ("\n\n");
  Res = smallestNumber (5);
  if (Res == 7) {
    printf ("The test reuslt is passed and the result is %d\n", Res);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 7, Res);
  }

  Res = smallestNumber (10);
  if (Res == 15) {
    printf ("The test reuslt is passed and the result is %d\n", Res);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 15, Res);
  }

  Res = smallestNumber (3);
  if (Res == 3) {
    printf ("The test reuslt is passed and the result is %d\n", Res);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 3, Res);
  }

  return 0;
}