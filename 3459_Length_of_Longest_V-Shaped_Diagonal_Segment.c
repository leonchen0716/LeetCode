#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

//PrintTwoDimensionalArray (int ** matrix, int matrixSize, int matrixColSize) {
//
//  int Row;
//  int Col;
//
//  printf ("\n");
//  for (Row = 0; Row < matrixSize; Row++) {
//    for (Col = 0; Col < matrixColSize; Col++) {
//       printf ("  %3d", matrix [Row][Col]);
//    }
//    printf ("\n");
//  }
//  printf ("\n");
//
//}
//
//void
//PrintArray (int *matrix, int Size) {
//
//  int Row;
//
//  printf ("\n");
//  for (Row = 0; Row < Size; Row++) {
//    printf ("  %3d", matrix[Row]);
//  }
//  printf ("\n");
//}

#define  UP_LEFT       0
#define  UP_RIGHT      1
#define  DOWN_RIGHT    2
#define  DOWN_LEFT     3

int mRecord[500][500][4][3][2] ;  // Row, Col, Direction, Cur (0,1 or 2,  1 -> 2 -> 0 -> 2 -> 0 ...), Times (remaining clockwise times)

int  Dfs (int** grid, int Row, int Col, int Direct, int Cur, int Times, int TotalRow, int ToTalCol) {
  int  Directions [4][2] = {{-1, 1}, {1, 1}, {1, -1}, {-1, -1}};
  int  Res;
  int  Res2;
  int  NewDirect;

  if (Row < 0 || Row >= TotalRow || Col < 0 || Col >= ToTalCol) {
    return 0;
  }
  if (grid[Row][Col] != Cur) {
    return 0;
  }
  if (mRecord[Row][Col][Direct][Cur][Times] != -1) {
    return mRecord[Row][Col][Direct][Cur][Times];
  }
  Res = Dfs (grid, Row + Directions[Direct][0], Col + Directions[Direct][1], Direct, Cur <= 1 ? 2 : 0, Times, TotalRow, ToTalCol) + 1;
  if (Times > 0) {
    NewDirect = (Direct + 1) % 4;
    Res2 = Dfs (grid, Row + Directions[NewDirect][0], Col + Directions[NewDirect][1], NewDirect, Cur <= 1 ? 2 : 0, 0, TotalRow, ToTalCol) + 1;
    if (Res2 > Res) {
      Res = Res2;
    }
  }

  mRecord[Row][Col][Direct][Cur][Times] = Res;
  return Res;
}
//
// You are given a 2D integer matrix grid of size n x m, where each element is either 0, 1, or 2.
//
// A V-shaped diagonal segment is defined as:
//
// The segment starts with 1.
// The subsequent elements follow this infinite sequence: 2, 0, 2, 0, ....
// The segment:
// Starts along a diagonal direction (top-left to bottom-right, bottom-right to top-left, top-right to bottom-left, or bottom-left to top-right).
// Continues the sequence in the same diagonal direction.
// Makes at most one clockwise 90-degree turn to another diagonal direction while maintaining the sequence.
//
//
// Return the length of the longest V-shaped diagonal segment. If no valid segment exists, return 0.
//
// Constraints:
//
// n == grid.length
// m == grid[i].length
// 1 <= n, m <= 500
// grid[i][j] is either 0, 1 or 2.
//
// Runtime  701   ms  Beats  66.67%
// Memory   53.40 MB  Beats  -%
 //
int lenOfVDiagonal(int** grid, int gridSize, int* gridColSize) {
  int   Res;
  int   Cur;

  Res = 0;

  for (int i = 0; i < gridSize; i++) {
    for (int j = 0; j < gridColSize[0]; j++) {
      for (int k = 0; k < 4; k++) {
        for (int l = 0; l < 3; l++) {
          for (int m = 0; m < 2; m++) {
            mRecord[i][j][k][l][m] = -1;
          }
        }
      }
    }
  }

  for (int i = 0; i < gridSize; i++) {
    for (int j = 0; j < gridColSize[0]; j++) {
      if (grid[i][j] != 1) {
        continue;
      }
      for (int k = 0; k < 4; k++) {
        Cur = Dfs (grid, i, j, k, 1, 1, gridSize, gridColSize[0]);
        if (Cur > Res) {
          Res = Cur;
        }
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
  int  nums1[5][5] = {{2,2,1,2,2}, {2,0,2,2,0}, {2,0,1,1,0}, {1,0,2,2,2}, {2,0,0,2,2}};
  int  nums2[5][5] = {{2,2,2,2,2}, {2,0,2,2,0}, {2,0,1,1,0}, {1,0,2,2,2}, {2,0,0,2,2}};
  int  nums3[5][5] = {{1,2,2,2,2}, {2,2,2,2,0}, {2,0,0,0,0}, {0,0,2,2,2}, {2,0,0,2,0}};
  int  nums4[1][1] = {{1}};
  int  **nums;
  int  Row;
  int  Col;
  //
  //Example 1:
  //
  //Input: grid = [[2,2,1,2,2],[2,0,2,2,0],[2,0,1,1,0],[1,0,2,2,2],[2,0,0,2,2]]
  //
  //Output: 5
  //
  //Explanation:
  //
  //
  //
  //The longest V-shaped diagonal segment has a length of 5 and follows these coordinates: (0,2)  (1,3)  (2,4), takes a 90-degree clockwise turn at (2,4), and continues as (3,3)  (4,2).
  //
  //Example 2:
  //
  //Input: grid = [[2,2,2,2,2],[2,0,2,2,0],[2,0,1,1,0],[1,0,2,2,2],[2,0,0,2,2]]
  //
  //Output: 4
  //
  //Explanation:
  //
  //
  //
  //The longest V-shaped diagonal segment has a length of 4 and follows these coordinates: (2,3)  (3,2), takes a 90-degree clockwise turn at (3,2), and continues as (2,1)  (1,0).
  //
  //Example 3:
  //
  //Input: grid = [[1,2,2,2,2],[2,2,2,2,0],[2,0,0,0,0],[0,0,2,2,2],[2,0,0,2,0]]
  //
  //Output: 5
  //
  //Explanation:
  //
  //
  //
  //The longest V-shaped diagonal segment has a length of 5 and follows these coordinates: (0,0) (1,1) (2,2)  (3,3)  (4,4).
  //
  //Example 4:
  //
  //Input: grid = [[1]]
  //
  //Output: 1
  //
  //Explanation:
  //
  //The longest V-shaped diagonal segment has a length of 1 and follows these coordinates: (0,0).
  //
  printf ("\n\n");

  nums = malloc (5 * sizeof (int *));
  for (Row = 0; Row < 5; Row++) {
    nums[Row] = malloc (5 * sizeof (int));
    memcpy (nums[Row], nums1[Row], sizeof (int) * 5);
  }
  Col = 5;
  Result = lenOfVDiagonal (nums, 5, &Col);
  if (Result == 5) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 5, Result);
  }


  nums = malloc (5 * sizeof (int *));
  for (Row = 0; Row < 5; Row++) {
    nums[Row] = malloc (5 * sizeof (int));
    memcpy (nums[Row], nums2[Row], sizeof (int) * 5);
  }
  Col = 5;
  Result = lenOfVDiagonal (nums, 5, &Col);
  if (Result == 4) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 4, Result);
  }

  nums = malloc (5 * sizeof (int *));
  for (Row = 0; Row < 5; Row++) {
    nums[Row] = malloc (5 * sizeof (int));
    memcpy (nums[Row], nums3[Row], sizeof (int) * 5);
  }
  Col = 5;
  Result = lenOfVDiagonal (nums, 5, &Col);
  if (Result == 5) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 5, Result);
  }

  nums = malloc (1 * sizeof (int *));
  for (Row = 0; Row < 1; Row++) {
    nums[Row] = malloc (1 * sizeof (int));
    memcpy (nums[Row], nums3[Row], sizeof (int) * 1);
  }
  Col = 1;
  Result = lenOfVDiagonal (nums, 1, &Col);
  if (Result == 1) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 1, Result);
  }

  return 0;
}