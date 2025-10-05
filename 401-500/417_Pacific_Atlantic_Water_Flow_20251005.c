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

void Dfs (int **h, bool **R, int Row, int Col, int x, int y) {
  int D[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
  int NewX;
  int NewY;

  R[x][y] = true;
  for (int i = 0; i < 4; i++) {
    NewX = x + D[i][0];
    NewY = y + D[i][1];
    if (NewX < 0 || NewX >= Row || NewY < 0 || NewY >= Col ||
        R[NewX][NewY] || h[x][y] > h[NewX][NewY]) {
      continue;
    }
    Dfs (h, R, Row, Col, NewX, NewY);
  }

}

void Dfshelp (int **h, bool **R, int Row, int Col, int x, int y) {
  if (R[x][y]) {
    return;
  }
  Dfs (h, R, Row, Col, x, y);
}

//
// There is an m x n rectangular island that borders both the Pacific Ocean and Atlantic Ocean. The Pacific Ocean
// touches the island's left and top edges, and the Atlantic Ocean touches the island's right and bottom edges.
//
// The island is partitioned into a grid of square cells. You are given an m x n integer matrix heights where heights[r][c]
// represents the height above sea level of the cell at coordinate (r, c).
//
// The island receives a lot of rain, and the rain water can flow to neighboring cells directly north, south, east, and west if
// the neighboring cell's height is less than or equal to the current cell's height. Water can flow from any cell adjacent to
// an ocean into the ocean.
//
// Return a 2D list of grid coordinates result where result[i] = [ri, ci] denotes that rain water can flow from cell (ri, ci) to
// both the Pacific and Atlantic oceans.
//
// Constraints:
//
// m == heights.length
// n == heights[r].length
// 1 <= m, n <= 200
// 0 <= heights[r][c] <= 10^5
//
// Runtime  0     ms  Beats 100.00%
// Memory   17.37 MB  Beats  56.00%
//
/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
int** pacificAtlantic(int** heights, int heightsSize, int* heightsColSize, int* returnSize, int** returnColumnSizes) {
  bool  **Pacific;
  bool  **Atlantic;
  int   Col;
  int   Row;
  int   **Buffer;
  int   Size;


  Col = heightsColSize[0];
  Row = heightsSize;
  Pacific  = malloc (Row * sizeof (bool *));
  Atlantic = malloc (Row * sizeof (bool *));
  for (int i = 0; i < Row; i++) {
    Pacific[i]  = calloc (Col, sizeof (bool));
    Atlantic[i] = calloc (Col, sizeof (bool));
  }
  for (int i = 0; i < Col; i ++) {
    Dfshelp (heights, Pacific,  Row, Col, 0,       i);
    Dfshelp (heights, Atlantic, Row, Col, Row - 1, i);
  }
  for (int i = 0; i < Row; i++) {
    Dfshelp (heights, Pacific,  Row, Col, i, 0);
    Dfshelp (heights, Atlantic, Row, Col, i, Col - 1);
  }
  Buffer = malloc (Row * Col * sizeof (int *));
  *returnColumnSizes = malloc (Row * Col * sizeof (int));
  Size = 0;
  for (int i = 0; i < Row; i++) {
    for (int j = 0; j < Col; j++) {
      if (Pacific[i][j] && Atlantic[i][j]) {
        Buffer[Size] = malloc (2 * sizeof (int));
        Buffer[Size][0] = i;
        Buffer[Size][1] = j;
        (*returnColumnSizes)[Size] = 2;
        Size++;
      }
    }
  }
  for (int i = 0; i < Row; i++) {
    free (Pacific[i]);
    free (Atlantic[i]);
  }
    free (Pacific);
    free (Atlantic);
  *returnSize = Size;
  return Buffer;

}

bool IsMatch (int** heights1, int** heights2, int Row, int Col) {

  for (int i = 0; i < Row; i++) {
    for (int j = 0; j < Col; j++) {
      if (heights1[i][j] != heights2[i][j]) {
        return false;
      }
    }
  }
  return true;
}


int
main (
  void
  )
{
  int    nums1[5][5] = {{1,2,2,3,5}, {3,2,3,4,4}, {2,4,5,3,1}, {6,7,1,4,5}, {5,1,1,2,4}};
  int    nums2[1][1] = {{1}};
  int    Res1[7][2] = {{0,4}, {1,3}, {1,4}, {2,2}, {3,0}, {3,1}, {4,0}};
  int    Res2[1][2] = {{0, 0}};
  int    **Res;
  int    **nums;
  int    Row;
  int    Col;
  int    RetSize;
  int    *RetColSize;
  int    **RetBuffer;
  //
  // Example 1:
  //
  //
  // Input: heights = [[1,2,2,3,5],[3,2,3,4,4],[2,4,5,3,1],[6,7,1,4,5],[5,1,1,2,4]]
  // Output: [[0,4],[1,3],[1,4],[2,2],[3,0],[3,1],[4,0]]
  // Explanation: The following cells can flow to the Pacific and Atlantic oceans, as shown below:
  // [0,4]: [0,4] -> Pacific Ocean
  //        [0,4] -> Atlantic Ocean
  // [1,3]: [1,3] -> [0,3] -> Pacific Ocean
  //        [1,3] -> [1,4] -> Atlantic Ocean
  // [1,4]: [1,4] -> [1,3] -> [0,3] -> Pacific Ocean
  //        [1,4] -> Atlantic Ocean
  // [2,2]: [2,2] -> [1,2] -> [0,2] -> Pacific Ocean
  //        [2,2] -> [2,3] -> [2,4] -> Atlantic Ocean
  // [3,0]: [3,0] -> Pacific Ocean
  //        [3,0] -> [4,0] -> Atlantic Ocean
  // [3,1]: [3,1] -> [3,0] -> Pacific Ocean
  //        [3,1] -> [4,1] -> Atlantic Ocean
  // [4,0]: [4,0] -> Pacific Ocean
  //        [4,0] -> Atlantic Ocean
  // Note that there are other possible paths for these cells to flow to the Pacific and Atlantic oceans.
  // Example 2:
  //
  // Input: heights = [[1]]
  // Output: [[0,0]]
  // Explanation: The water can flow from the only cell to the Pacific and Atlantic oceans.
  //
  printf ("\n\n");

  Row = 5;
  Col = 5;
  nums = malloc (Row * sizeof (int *));
  for (int i = 0; i < Row; i++) {
    nums[i] = malloc (Col * sizeof (int));
    memcpy (nums[i], nums1[i], Col * sizeof (int));
  }
//  PrintTwoDimensionalArray (nums, 5, 5);
  Res = malloc (7 * sizeof (int *));
  for (int i = 0; i < 7; i++) {
    Res[i] = malloc (2 * sizeof (int));
    memcpy (Res[i], Res1[i], 2 * sizeof (int));
  }

  RetBuffer = pacificAtlantic (nums, Row, &Col, &RetSize, &RetColSize);
//  PrintTwoDimensionalArray (RetBuffer, RetSize, RetColSize[0]);
  if (RetSize == 7 && RetColSize[0] == 2 && IsMatch (RetBuffer, Res, RetSize, RetColSize[0])) {
    printf ("The test reuslt is passed and the result is..\n");
    PrintTwoDimensionalArray (Res, RetSize, RetColSize[0]);
  } else {
    printf ("The test reuslt is failed. The expected result ..\n");
    PrintTwoDimensionalArray (Res, 7, 2);
    printf ("But the result is ..\n");
    PrintTwoDimensionalArray (RetBuffer, RetSize, RetColSize[0]);
  }

  return 0;
}