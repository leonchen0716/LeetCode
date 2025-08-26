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
//
// You are given a 2D 0-indexed integer array dimensions.
//
// For all indices i, 0 <= i < dimensions.length, dimensions[i][0] represents the length and dimensions[i][1] represents the width of the rectangle i.
//
// Return the area of the rectangle having the longest diagonal. If there are multiple rectangles with the longest diagonal, return the area of the rectangle having the maximum area.
//
// Constraints:
//
// 1 <= dimensions.length <= 100
// dimensions[i].length == 2
// 1 <= dimensions[i][0], dimensions[i][1] <= 100
//
// Runtime  0 ms     Beats  100.00%
// Memory   10.84 MB Beats  0.00%
//
int areaOfMaxDiagonal(int** dimensions, int dimensionsSize, int* dimensionsColSize) {
  int  MaxSqaureSum;
  int  Res;

  MaxSqaureSum = 0;
  Res          = 0;
  for (int i = 0; i < dimensionsSize; i++) {
    if (MaxSqaureSum < dimensions[i][0] *  dimensions[i][0] + dimensions[i][1] *  dimensions[i][1]) {
      MaxSqaureSum = dimensions[i][0] *  dimensions[i][0] +   dimensions[i][1] *  dimensions[i][1];
      Res = dimensions[i][0] * dimensions[i][1];
    } else if (MaxSqaureSum == dimensions[i][0] *  dimensions[i][0] + dimensions[i][1] *  dimensions[i][1]) {
      if (Res < dimensions[i][0] * dimensions[i][1]) {
        Res = dimensions[i][0] * dimensions[i][1];
      }
    }
  }

  return Res;
}



int
main (
  void
  )
{
  int  Result;
  int  nums1[2][2] = {{9,3}, {8,6}};
  int  nums2[2][2] = {{3,4}, {4,3}};
  int  nums3[7][2] = {{6,5},{8,6},{2,10},{8,1},{9,2},{3,5},{3,5}};
  int  nums4[100][2] = {{4,7},{8,9},{5,3},{6,10},{2,9},{3,10},{2,2},{5,8},{5,10},{5,6},{8,9},{10,7},{8,9},{3,7},{2,6},{5,1},{7,4},{1,10},{1,7},{6,9},{3,3},{4,6},{8,2},{10,6},{7,9},{9,2},{1,2},{3,8},{10,2},{4,1},{9,7},{10,3},{6,9},{9,8},{7,7},{5,7},{5,4},{6,5},{1,8},{2,3},{7,10},{3,9},{5,7},{2,4},{5,6},{9,5},{8,8},{8,10},{6,8},{5,1},{10,8},{7,4},{2,1},{2,7},{10,3},{2,5},{7,6},{10,5},{10,9},{5,7},{10,6},{4,3},{10,4},{1,5},{8,9},{3,1},{2,5},{9,10},{6,6},{5,10},{10,2},{6,10},{1,1},{8,6},{1,7},{6,3},{9,3},{1,4},{1,1},{10,4},{7,9},{4,5},{2,8},{7,9},{7,3},{4,9},{2,8},{4,6},{9,1},{8,4},{2,4},{7,8},{3,5},{7,6},{8,6},{4,7},{25,60},{39,52},{16,63},{33,56}};
  int  **nums;
  int  Row;
  int  Col;
  //
  //Example 1:
  //
  //Input: dimensions = [[9,3],[8,6]]
  //Output: 48
  //Explanation:
  //For index = 0, length = 9 and width = 3. Diagonal length = sqrt(9 * 9 + 3 * 3) = sqrt(90) ≈ 9.487.
  //For index = 1, length = 8 and width = 6. Diagonal length = sqrt(8 * 8 + 6 * 6) = sqrt(100) = 10.
  //So, the rectangle at index 1 has a greater diagonal length therefore we return area = 8 * 6 = 48.
  //Example 2:
  //
  //Input: dimensions = [[3,4],[4,3]]
  //Output: 12
  //Explanation: Length of diagonal is the same for both which is 5, so maximum area = 12.
  //
  printf ("\n\n");

  nums = malloc (2 * sizeof (int *));
  for (Row = 0; Row < 2; Row++) {
    nums[Row] = malloc (2 * sizeof (int));
    memcpy (nums[Row], nums1[Row], sizeof (int) * 2);
  }
  Col = 2;
  Result = areaOfMaxDiagonal (nums, 2, &Col);
  if (Result == 48) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 48, Result);
  }


  nums = malloc (2 * sizeof (int *));
  for (Row = 0; Row < 2; Row++) {
    nums[Row] = malloc (2 * sizeof (int));
    memcpy (nums[Row], nums2[Row], sizeof (int) * 2);
  }
  Col = 2;
  Result = areaOfMaxDiagonal (nums, 2, &Col);
  if (Result == 12) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 12, Result);
  }

  nums = malloc (7 * sizeof (int *));
  for (Row = 0; Row < 7; Row++) {
    nums[Row] = malloc (2 * sizeof (int));
    memcpy (nums[Row], nums3[Row], sizeof (int) * 2);
  }
  Col = 2;
  Result = areaOfMaxDiagonal (nums, 7, &Col);
  if (Result == 20) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 20, Result);
  }

  nums = malloc (100 * sizeof (int *));
  for (Row = 0; Row < 100; Row++) {
    nums[Row] = malloc (2 * sizeof (int));
    memcpy (nums[Row], nums4[Row], sizeof (int) * 2);
  }
  Col = 2;
  Result = areaOfMaxDiagonal (nums, 100, &Col);
  if (Result == 2028) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 2028, Result);
  }

  return 0;
}