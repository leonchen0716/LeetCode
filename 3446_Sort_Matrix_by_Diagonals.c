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

int cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}

int cmp2(const void *a, const void *b)
{
 return *(int *)b - *(int *)a;
}

//
// You are given an n x n square matrix of integers grid. Return the matrix such that:
//
// The diagonals in the bottom-left triangle (including the middle diagonal) are sorted in non-increasing order.
// The diagonals in the top-right triangle are sorted in non-decreasing order.
//
// Constraints:
//
// grid.length == grid[i].length == n
// 1 <= n <= 10
// -10^5 <= grid[i][j] <= 10^5
//
// Runtime  0     ms  Beats  100.00%
// Memory   17.71 MB  Beats  20.00%
//
/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
int** sortMatrix(int** grid, int gridSize, int* gridColSize, int* returnSize, int** returnColumnSizes) {
  int   **Res;
  int   *Temp;

  Res                = malloc (gridSize * sizeof (int *));
  *returnColumnSizes = malloc (gridSize * sizeof (int));
  for (int i = 0; i < gridSize; i++) {
    Res[i] = malloc (gridSize * sizeof (int));
    (*returnColumnSizes)[i] = gridSize;
  }  *returnSize = gridSize;

  Temp = malloc (gridSize * sizeof (int));

  for (int Row = 0; Row < gridSize; Row++) {
    for (int Col = 0; Col < gridSize - Row; Col++) {
      Temp[Col] = grid[Row + Col][Col];
    }
    qsort(Temp, gridSize - Row, sizeof(int), cmp2);
    for (int Col = 0; Col < gridSize - Row; Col++) {
     Res[Row + Col][Col] = Temp[Col];
    }
  }

  for (int Col = 1; Col < gridSize; Col++) {
    for (int Row = 0; Row < gridSize - Col; Row++) {
      Temp[Row] = grid[Row][Row + Col];
    }
    qsort(Temp, gridSize - Col, sizeof(int), cmp);
    for (int Row = 0; Row < gridSize - Col; Row++) {
      Res[Row][Row + Col] = Temp[Row];
    }
  }
  free (Temp);

  return Res;

}

bool CopmareData (int **Data, int **Res, int Row, int Col) {

  for (int i = 0; i < Row; i++) {
    for (int j = 0; j < Col; j++) {
      if (Data[i][j] != Res[i][j]) {
        return Data[i][j] - Res[i][j];
      }
    }
  }
  return 0;
}

int
main (
  void
  )
{
  int  nums1   [3][3] = {{1,7,3}, {9,8,2}, {4,5,6}};
  int  nums1Res[3][3] = {{8,2,3}, {9,6,7}, {4,5,1}};
  int  nums2   [2][2] = {{0,1}, {1,2}};
  int  nums2Res[2][2] = {{2,1}, {1,0}};
  int  nums3   [1][1] = {{1}};
  int  nums3Res[1][1] = {{1}};
  int  **nums;
  int  **numsRes;
  int  **Result;
  int  Row;
  int  Col;
  int  RetRow;
  int  *RetCols;
  //
  //Example 1:
  //
  //Input: grid = [[1,7,3],[9,8,2],[4,5,6]]
  //
  //Output: [[8,2,3],[9,6,7],[4,5,1]]
  //
  //Explanation:
  //
  //
  //
  //The diagonals with a black arrow (bottom-left triangle) should be sorted in non-increasing order:
  //
  //[1, 8, 6] becomes [8, 6, 1].
  //[9, 5] and [4] remain unchanged.
  //The diagonals with a blue arrow (top-right triangle) should be sorted in non-decreasing order:
  //
  //[7, 2] becomes [2, 7].
  //[3] remains unchanged.
  //Example 2:
  //
  //Input: grid = [[0,1],[1,2]]
  //
  //Output: [[2,1],[1,0]]
  //
  //Explanation:
  //
  //
  //
  //The diagonals with a black arrow must be non-increasing, so [0, 2] is changed to [2, 0]. The other diagonals are already in the correct order.
  //
  //Example 3:
  //
  //Input: grid = [[1]]
  //
  //Output: [[1]]
  //
  //Explanation:
  //
  //Diagonals with exactly one element are already in order, so no changes are needed.
  //
  printf ("\n\n");

  numsRes = malloc (3 * sizeof (int *));
  for (Row = 0; Row < 3; Row++) {
    numsRes[Row] = malloc (3 * sizeof (int));
    memcpy (numsRes[Row], nums1Res[Row], sizeof (int) * 3);
  }


  nums = malloc (3 * sizeof (int *));
  for (Row = 0; Row < 3; Row++) {
    nums[Row] = malloc (3 * sizeof (int));
    memcpy (nums[Row], nums1[Row], sizeof (int) * 3);
  }
  Col = 3;
  Result = sortMatrix (nums, 3, &Col, &RetRow, &RetCols);
  if (RetRow == 3 && RetCols[0] == 3 && CopmareData (numsRes, Result, 3, 3) == 0) {
    printf ("The test reuslt is passed and the result is ...\n");
    PrintTwoDimensionalArray (Result, 3, 3);
  } else {
    printf ("The test reuslt is failed. The expected result is...\n");
    PrintTwoDimensionalArray (numsRes, Row, Col);
    printf ("But the result is...\n");
    PrintTwoDimensionalArray (Result, RetRow, RetCols[0]);
  }


  numsRes = malloc (2 * sizeof (int *));
  for (Row = 0; Row < 2; Row++) {
    numsRes[Row] = malloc (2 * sizeof (int));
    memcpy (numsRes[Row], nums2Res[Row], sizeof (int) * 2);
  }


  nums = malloc (2 * sizeof (int *));
  for (Row = 0; Row < 2; Row++) {
    nums[Row] = malloc (2 * sizeof (int));
    memcpy (nums[Row], nums2[Row], sizeof (int) * 2);
  }
  Col = 2;
  Result = sortMatrix (nums, 2, &Col, &RetRow, &RetCols);
  if (RetRow == 2 && RetCols[0] == 2 && CopmareData (numsRes, Result, 2, 2) == 0) {
    printf ("The test reuslt is passed and the result is ...\n");
    PrintTwoDimensionalArray (Result, 2, 2);
  } else {
    printf ("The test reuslt is failed. The expected result is...\n");
    PrintTwoDimensionalArray (numsRes, Row, Col);
    printf ("But the result is...\n");
    PrintTwoDimensionalArray (Result, RetRow, RetCols[0]);
  }



  numsRes = malloc (1 * sizeof (int *));
  for (Row = 0; Row < 1; Row++) {
    numsRes[Row] = malloc (1 * sizeof (int));
    memcpy (numsRes[Row], nums3Res[Row], sizeof (int) * 1);
  }


  nums = malloc (1 * sizeof (int *));
  for (Row = 0; Row < 1; Row++) {
    nums[Row] = malloc (1 * sizeof (int));
    memcpy (nums[Row], nums3[Row], sizeof (int) * 1);
  }
  Col = 1;
  Result = sortMatrix (nums, 1, &Col, &RetRow, &RetCols);
  if (RetRow == 1 && RetCols[0] == 1 && CopmareData (numsRes, Result, 1, 1) == 0) {
    printf ("The test reuslt is passed and the result is ...\n");
    PrintTwoDimensionalArray (Result, 1, 1);
  } else {
    printf ("The test reuslt is failed. The expected result is...\n");
    PrintTwoDimensionalArray (numsRes, Row, Col);
    printf ("But the result is...\n");
    PrintTwoDimensionalArray (Result, RetRow, RetCols[0]);
  }

  return 0;
}