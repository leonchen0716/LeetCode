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

#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))

//
//Given an integer n, return any array containing n unique integers such that they add up to 0.
//
// Constraints:
//
// 1 <= n <= 1000
//
// Runtime  0     ms   Beats  100.00%
// Memory   10.84 MB   Beats  96.36%
//
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* sumZero(int n, int* returnSize) {
#if 0
  int  *Res;
  int  Sum;

  Res = malloc (n * sizeof (int));
  *returnSize = n;
  Sum = 0;
  for (int i = 1; i < n; i++) {
    Sum += i;
    Res[i - 1] = i;
  }
  Res[n - 1] = -Sum;
  return Res;
#endif

  int  *Res;
  int  Cnt;;

  Res = malloc (n * sizeof (int));
  *returnSize = n;
  Cnt = n / 2;
  for (int i = 0; i < Cnt; i++) {
    Res[2 * i]     = i + 1;
    Res[2 * i + 1] = -(i + 1);
  }
  if ((n & 1) == 1) {
    Res[n - 1] = 0;
  }
  return Res;
}

bool IsZero (int  *Nums, int Size) {
  int  Sum;

  Sum = 0;
  for (int i = 0; i < Size; i++) {
    Sum += Nums[i];
  }
  return Sum == 0;
}

int
main (
  void
  )
{
  int          *Result;
  int          Size;

  //
  //Example 1:
  //
  //Input: n = 5
  //Output: [-7,-1,1,3,4]
  //Explanation: These arrays also are accepted [-5,-1,1,2,3] , [-3,-1,2,-2,4].
  //Example 2:
  //
  //Input: n = 3
  //Output: [-1,0,1]
  //Example 3:
  //
  //Input: n = 1
  //Output: [0]
  //
  printf ("\n\n");


  Result = sumZero (5, &Size);
  if (IsZero (Result, Size)) {
    printf ("The test reuslt is passed.\n");
  } else {
    printf ("The test reuslt is failed.\n");
  }

  Result = sumZero (3, &Size);
  if (IsZero (Result, Size)) {
    printf ("The test reuslt is passed.\n");
  } else {
    printf ("The test reuslt is failed.\n");
  }

  Result = sumZero (1, &Size);
  if (IsZero (Result, Size)) {
    printf ("The test reuslt is passed.\n");
  } else {
    printf ("The test reuslt is failed.\n");
  }

  return 0;
}