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

#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))

//
// Given a triangle array, return the minimum path sum from top to bottom.
//
// For each step, you may move to an adjacent number of the row below. More formally, if you are on
// index i on the current row, you may move to either index i or index i + 1 on the next row.
//
// Constraints:
//
// 1 <= triangle.length <= 200
// triangle[0].length == 1
// triangle[i].length == triangle[i - 1].length + 1
// -10^4 <= triangle[i][j] <= 10^4
//
// Runtime  0    ms  Beats  100.00%
// Memory   9.31 MB  Beats  43.33%
//
int minimumTotal(int** triangle, int triangleSize, int* triangleColSize) {
  int  *Record;
  int   Res;

  Record = malloc (triangleColSize[triangleSize - 1] * sizeof (int));
  memcpy (Record, triangle[triangleSize - 1], triangleColSize[triangleSize - 1] * sizeof (int));
  for (int i = triangleSize - 2; i >= 0; i--) {
    for (int j = 0; j < triangleColSize[i]; j++) {
      Record[j] = triangle[i][j] + MIN (Record[j], Record[j + 1]);
    }
  }
  Res = Record[0];
  free (Record);
  return Res;
}

int
main (
  void
  )
{
  int  Result;
  int  Nums1[4][4] = {{2}, {3,4}, {6,5,7}, {4,1,8,3}};
  int  Nums2[1][1] = {{-10}};
  int  Cols[4]= {1, 2, 3, 4};
  int  **Nums;
  //
  //Example 1:
  //
  //Input: triangle = [[2],[3,4],[6,5,7],[4,1,8,3]]
  //Output: 11
  //Explanation: The triangle looks like:
  //   2
  //  3 4
  // 6 5 7
  //4 1 8 3
  //The minimum path sum from top to bottom is 2 + 3 + 5 + 1 = 11 (underlined above).
  //Example 2:
  //
  //Input: triangle = [[-10]]
  //Output: -10
  //
  printf ("\n\n");
  Nums = malloc (4 * sizeof (int *));
  for (int i = 0; i < 4; i++) {
    Nums[i] = malloc ((i + 1) * sizeof (int));
    memcpy (Nums[i], Nums1[i], sizeof (int) * (i + 1));
  }

  Result = minimumTotal (Nums, 4, Cols);
  if (Result == 11) {
    printf ("The test reuslt is passed and the value is %d\n", Result);
  } else {
    printf ("The test reuslt is failed, The expected result is %d but the value is %d\n", 11, Result);
  }

  Nums = malloc (1 * sizeof (int *));
  for (int i = 0; i < 1; i++) {
    Nums[i] = malloc ((i + 1) * sizeof (int));
    memcpy (Nums[i], Nums2[i], sizeof (int) * (i + 1));
  }

  Result = minimumTotal (Nums, 1, Cols);
  if (Result == -10) {
    printf ("The test reuslt is passed and the value is %d\n", Result);
  } else {
    printf ("The test reuslt is failed, The expected result is %d but the value is %d\n", -10, Result);
  }


  return 0;
}