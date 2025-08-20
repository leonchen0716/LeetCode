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

#if 0
//
// Given a m * n matrix of ones and zeros, return how many square submatrices have all ones.
//
// Constraints:
//
// 1 <= arr.length <= 300
// 1 <= arr[0].length <= 300
// 0 <= arr[i][j] <= 1
//
// Runtime  3     ms  Beats  78.57%
// Memory   13.82 MB  Beats  64.29%
//
int countSquares(int** matrix, int matrixSize, int* matrixColSize) {
  int  Row;
  int  Col;
  int  Cnt;
  int  Size;
  bool Match;

  //
  // Using every item in 2-dimension array as up-left pointer to calcuate if this
  // item can contain how many squares and sum all of them.
  //
  Cnt = 0;
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixColSize[0]; Col++) {
      if (matrix[Row][Col] == 0) {
        continue;
      }
      Size = 1;
      while (Row + Size < matrixSize && Col + Size < matrixColSize[0]) {
        Match = true;
        for (int R = Row; R < Row + Size + 1; R++) {
          if (matrix[R][Col + Size] == 0) {
            Match = false;
            break;
          }
        }
        if (!Match) {
          break;
        }
        for (int C = Col; C < Col + Size; C++) {
          if (matrix[Row + Size][C] == 0) {
            Match = false;
            break;
          }
        }
        if (!Match) {
          break;
        }
        Size++;
      }
      Cnt += Size;
    }
  }

  return Cnt;
}
#endif
int MinValue (int a, int b, int c) {
  int Result;

  Result = a;
  if (Result > b) {
    Result = b;
  }
  if (Result > c) {
    Result = c;
  }
  return Result;
}
//
// Given a m * n matrix of ones and zeros, return how many square submatrices have all ones.
//
// Constraints:
//
// 1 <= arr.length <= 300
// 1 <= arr[0].length <= 300
// 0 <= arr[i][j] <= 1
//
// Runtime  0     ms  Beats  100.00%
// Memory   13.76 MB  Beats  100.00%
//
//
int countSquares(int** matrix, int matrixSize, int* matrixColSize) {
  int  Row;
  int  Col;
  int  Cnt;

  //
  // Refer to https://leetcode.com/problems/count-square-submatrices-with-all-ones/solutions/441306/java-c-python-dp-solution/?envType=daily-question&envId=2025-08-20
  // The DP solution is very smart.
  //
  // Instead of using up-left, using bottom-right corner is easier.
  //
  Cnt = 0;
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixColSize[0]; Col++) {
      if (Row > 0 && Col > 0 && matrix[Row][Col] > 0) {
        matrix[Row][Col] = 1 + MinValue (matrix[Row - 1][Col - 1], matrix[Row - 1][Col], matrix[Row][Col - 1]);
      }
      Cnt += matrix[Row][Col];
    }
  }
  return Cnt;
}


int
main (
  void
  )
{
  int  Result;
  int  nums1[3][4] = {{0,1,1,1}, {1,1,1,1}, {0,1,1,1}};
  int  nums2[3][3] = {{1,0,1}, {1,1,0}, {1,1,0}};
  int  **nums;
  int  Row;
  int  Col;
  //
  // Example 1:
  //
  // Input: matrix =
  // [
  //   [0,1,1,1],
  //   [1,1,1,1],
  //   [0,1,1,1]
  // ]
  // Output: 15
  // Explanation:
  // There are 10 squares of side 1.
  // There are 4 squares of side 2.
  // There is  1 square of side 3.
  // Total number of squares = 10 + 4 + 1 = 15.
  // Example 2:
  //
  // Input: matrix =
  // [
  //   [1,0,1],
  //   [1,1,0],
  //   [1,1,0]
  // ]
  // Output: 7
  // Explanation:
  // There are 6 squares of side 1.
  // There is 1 square of side 2.
  // Total number of squares = 6 + 1 = 7.
  //
  printf ("\n\n");

  nums = malloc (3 * sizeof (int *));
  for (Row = 0; Row < 3; Row++) {
    nums[Row] = malloc (4 * sizeof (int));
    memcpy (nums[Row], nums1[Row], sizeof (int) * 4);
  }
  Col = 4;
  Result = countSquares (nums, 3, &Col);
  if (Result == 15) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 15, Result);
  }


  nums = malloc (3 * sizeof (int *));
  for (Row = 0; Row < 3; Row++) {
    nums[Row] = malloc (3 * sizeof (int));
    memcpy (nums[Row], nums2[Row], sizeof (int) * 4);
  }
  Col = 3;
  Result = countSquares (nums, 3, &Col);
  if (Result == 7) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 7, Result);
  }



  return 0;
}