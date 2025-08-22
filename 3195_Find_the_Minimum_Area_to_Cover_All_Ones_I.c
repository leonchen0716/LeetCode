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
// You are given a 2D binary array grid. Find a rectangle with horizontal and vertical sides with the smallest area, such that all the
// 1's in grid lie inside this rectangle.
//
// Return the minimum possible area of the rectangle.
//
// Constraints:
//
// 1 <= grid.length, grid[i].length <= 1000
// grid[i][j] is either 0 or 1.
// The input is generated such that there is at least one 1 in grid.
//
// Runtime 420    ms  Beats 77.78%
// Memory  55.56  MB  Beats 44.44%
//
int minimumArea(int** grid, int gridSize, int* gridColSize) {
  int  Row;
  int  Col;
  int  Left;
  int  Right;
  int  Up;
  int  Down;

  Left  = INT_MAX;
  Right = INT_MIN;
  Up    = INT_MAX;
  Down  = INT_MIN;
  for (Row = 0; Row < gridSize; Row++) {
    for (Col = 0; Col < gridColSize[0]; Col++) {
      if (grid[Row][Col] == 0) {
        continue;
      }
      if (Left > Col) {
        Left = Col;
      }
      if (Right < Col) {
        Right = Col;
      }
      if (Up > Row) {
        Up = Row;
      }
      if (Down < Row) {
        Down = Row;
      }
    }
  }
  if (Left == INT_MAX) {
    return 0;
  }

  return (Right - Left + 1) * (Down - Up + 1);
}



int
main (
  void
  )
{
  int  Result;
  int  nums1[2][3] = {{0,1,0}, {1,0,1}};
  int  nums2[2][2] = {{1,0}, {0,0}};
  int  **nums;
  int  Row;
  int  Col;
  //
  //Example 1:
  //
  //Input: grid = [[0,1,0],[1,0,1]]
  //
  //Output: 6
  //
  //Explanation:
  //
  //
  //
  //The smallest rectangle has a height of 2 and a width of 3, so it has an area of 2 * 3 = 6.
  //
  //Example 2:
  //
  //Input: grid = [[1,0],[0,0]]
  //
  //Output: 1
  //
  //Explanation:
  //
  //
  //
  //The smallest rectangle has both height and width 1, so its area is 1 * 1 = 1.
  //
  printf ("\n\n");

  nums = malloc (2 * sizeof (int *));
  for (Row = 0; Row < 2; Row++) {
    nums[Row] = malloc (3 * sizeof (int));
    memcpy (nums[Row], nums1[Row], sizeof (int) * 3);
  }
  Col = 3;
  Result = minimumArea (nums, 2, &Col);
  if (Result == 6) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 6, Result);
  }


  nums = malloc (2 * sizeof (int *));
  for (Row = 0; Row < 2; Row++) {
    nums[Row] = malloc (2 * sizeof (int));
    memcpy (nums[Row], nums2[Row], sizeof (int) * 2);
  }
  Col = 2;
  Result = minimumArea (nums, 2, &Col);
  if (Result == 1) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 1, Result);
  }



  return 0;
}