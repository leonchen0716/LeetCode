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
int minimumArea(int** grid, int StartRow, int StartCol, int EndRow, int EndCol) {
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
  for (Row = StartRow; Row <= EndRow; Row++) {
    for (Col = StartCol; Col <= EndCol; Col++) {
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
//
// You are given a 2D binary array grid. You need to find 3 non-overlapping rectangles having non-zero
// areas with horizontal and vertical sides such that all the 1's in grid lie inside these rectangles.
//
// Return the minimum possible sum of the area of these rectangles.
//
// Note that the rectangles are allowed to touch.
//
// Constraints:
//
// 1 <= grid.length, grid[i].length <= 30
// grid[i][j] is either 0 or 1.
// The input is generated such that there are at least three 1's in grid.
//
// Runtime  81   ms  Beats  100.00%
// Memory   9.87 MB  Beats  100.00%
//
int minimumSum(int** grid, int gridSize, int* gridColSize) {
  int   One;
  int   Two;
  int   Three;
  int   MinRes;


  MinRes = INT_MAX;
  //
  //  -------------
  //  |   |   |   |
  //  |   |   |   |
  //  |   |   |   |
  //  |   |   |   |
  //  |   |   |   |
  //  -------------
  //
  for (int C1 = 0; C1 < gridColSize[0] - 2; C1++) {
    for (int C2 = C1 + 1; C2 < gridColSize[0] - 1; C2++) {
      One   = minimumArea (grid, 0, 0,      gridSize - 1, C1                );
      Two   = minimumArea (grid, 0, C1 + 1, gridSize - 1, C2                );
      Three = minimumArea (grid, 0, C2 + 1, gridSize - 1, gridColSize[0] - 1);
      if (MinRes > One + Two + Three) {
        MinRes = One + Two + Three;
      }
    }
  }

  //
  //  -------------
  //  |           |
  //  |-----------|
  //  |           |
  //  |-----------|
  //  |           |
  //  -------------
  //
  for (int R1 = 0; R1 < gridSize - 2; R1++) {
    for (int R2 = R1 + 1; R2 < gridSize - 1; R2++) {
      One   = minimumArea (grid, 0,      0, R1,            gridColSize[0] - 1);
      Two   = minimumArea (grid, R1 + 1, 0, R2,            gridColSize[0] - 1);
      Three = minimumArea (grid, R2 + 1, 0, gridSize - 1,  gridColSize[0] - 1);
      if (MinRes > One + Two + Three) {
        MinRes = One + Two + Three;
      }
    }
  }

  //
  //  -------------
  //  |           |
  //  |-----------|
  //  |     |     |
  //  |     |     |
  //  |     |     |
  //  -------------
  //
  for (int R1 = 0; R1 < gridSize - 1; R1++) {
    One   = minimumArea (grid, 0, 0, R1,  gridColSize[0] - 1);
    for (int C1 = 0; C1 < gridColSize[0] - 1; C1++) {
      Two   = minimumArea (grid, R1 + 1, 0,      gridSize - 1,  C1                );
      Three = minimumArea (grid, R1 + 1, C1 + 1, gridSize - 1,  gridColSize[0] - 1);
      if (MinRes > One + Two + Three) {
        MinRes = One + Two + Three;
      }
    }
  }
  //
  //  -------------
  //  |     |     |
  //  |     |     |
  //  |     |     |
  //  |-----------|
  //  |           |
  //  -------------
  //
  for (int R1 = 1; R1 < gridSize; R1++) {
    One   = minimumArea (grid, R1, 0, gridSize - 1,  gridColSize[0] - 1);
    for (int C1 = 0; C1 < gridColSize[0] - 1; C1++) {
      Two   = minimumArea (grid, 0, 0,      R1 - 1,  C1                );
      Three = minimumArea (grid, 0, C1 + 1, R1 - 1,  gridColSize[0] - 1);
      if (MinRes > One + Two + Three) {
        MinRes = One + Two + Three;
      }
    }
  }
  //
  //  -------------
  //  |   |       |
  //  |   |       |
  //  |   |-------|
  //  |   |       |
  //  |   |       |
  //  -------------
  //
  for (int C1 = 0; C1 < gridColSize[0] - 1; C1++) {
    One   = minimumArea (grid, 0, 0, gridSize - 1,  C1);
    for (int R1 = 0; R1 < gridSize - 1; R1++) {
      Two   = minimumArea (grid, 0,      C1 + 1, R1,            gridColSize[0] - 1);
      Three = minimumArea (grid, R1 + 1, C1 + 1, gridSize - 1,  gridColSize[0] - 1);
      if (MinRes > One + Two + Three) {
        MinRes = One + Two + Three;
      }
    }
  }

  //
  //  -------------
  //  |       |   |
  //  |       |   |
  //  |-------|   |
  //  |       |   |
  //  |       |   |
  //  -------------
  //
  for (int C1 = 1; C1 < gridColSize[0]; C1++) {
    One   = minimumArea (grid, 0, C1, gridSize - 1, gridColSize[0] - 1);
    for (int R1 = 0; R1 < gridSize - 1; R1++) {
      Two   = minimumArea (grid, 0,      0, R1,            C1 - 1);
      Three = minimumArea (grid, R1 + 1, 0, gridSize - 1,  C1 - 1);
      if (MinRes > One + Two + Three) {
        MinRes = One + Two + Three;
      }
    }
  }
  return MinRes;
}



int
main (
  void
  )
{
  int  Result;
  int  nums1[2][3] = {{1,0,1}, {1,1,1}};
  int  nums2[2][4] = {{1,0,1,0}, {0,1,0,1}};
  int  **nums;
  int  Row;
  int  Col;
  //
  // Example 1:
  //
  // Input: grid = [[1,0,1],[1,1,1]]
  //
  // Output: 5
  //
  // Explanation:
  //
  //
  //
  // The 1's at (0, 0) and (1, 0) are covered by a rectangle of area 2.
  // The 1's at (0, 2) and (1, 2) are covered by a rectangle of area 2.
  // The 1 at (1, 1) is covered by a rectangle of area 1.
  // Example 2:
  //
  // Input: grid = [[1,0,1,0],[0,1,0,1]]
  //
  // Output: 5
  //
  // Explanation:
  //
  //
  //
  // The 1's at (0, 0) and (0, 2) are covered by a rectangle of area 3.
  // The 1 at (1, 1) is covered by a rectangle of area 1.
  // The 1 at (1, 3) is covered by a rectangle of area 1.
  //
  printf ("\n\n");

  nums = malloc (2 * sizeof (int *));
  for (Row = 0; Row < 2; Row++) {
    nums[Row] = malloc (3 * sizeof (int));
    memcpy (nums[Row], nums1[Row], sizeof (int) * 3);
  }
  Col = 3;
  Result = minimumSum (nums, 2, &Col);
  if (Result == 5) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 5, Result);
  }


  nums = malloc (2 * sizeof (int *));
  for (Row = 0; Row < 2; Row++) {
    nums[Row] = malloc (4 * sizeof (int));
    memcpy (nums[Row], nums2[Row], sizeof (int) * 4);
  }
  Col = 4;
  Result = minimumSum (nums, 2, &Col);
  if (Result == 5) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 5, Result);
  }



  return 0;
}