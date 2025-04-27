#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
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

#define MOD 1000000007
#define SWAP(a, b) {int    **Temp; Temp = a; a = b; b = Temp;}
#if 0
//
// Your task is to calculate the number of paths you can take from the top-left cell (0, 0) to the bottom-right cell
// (m - 1, n - 1) satisfying the following constraints:
//
// You can either move to the right or down. Formally, from the cell (i, j) you may move to the cell (i, j + 1)
// or to the cell (i + 1, j) if the target cell exists.
// The XOR of all the numbers on the path must be equal to k.
// Return the total number of such paths.
//
// Since the answer can be very large, return the result modulo 10^9 + 7.
//
// Constraints:
//
// 1 <= m == grid.length <= 300
// 1 <= n == grid[r].length <= 300
// 0 <= grid[r][c] < 16
// 0 <= k < 16
//
// Runtime  136    ms  Beats  50.00%
// Memory   64.65  MB  Beats  -%
//
int countPathsWithXorValue(int** grid, int gridSize, int* gridColSize, int k) {
  int    ***Record;
  int    Row;
  int    Col;
  int    Index;
  int    Current;

  Record = (int ***)malloc ((gridSize + 1) * sizeof (int **));
  for (Row = 0; Row < gridSize + 1; Row++) {
    Record[Row] = (int **)malloc ((*gridColSize + 1) *sizeof (int *));
  }
  for (Row = 0; Row < gridSize + 1; Row++) {
    for (Col = 0; Col < *gridColSize + 1; Col++) {
      Record[Row][Col] = malloc (16 * sizeof (int));
      for (Index = 0; Index < 16; Index++) {
        Record[Row][Col][Index] = 0;
      }
    }
  }

  Record[gridSize - 1][*gridColSize - 1][grid[gridSize - 1][*gridColSize - 1] ^ k] = 1;
  for (Row = gridSize - 1; Row >= 0; Row--) {
    for (Col = *gridColSize - 1; Col >= 0; Col--) {
      for (Index = 0; Index < 16; Index++) {
        Current = grid[Row][Col] ^ Index;
        Record[Row][Col][Index] += Record[Row][Col + 1][Current];
        Record[Row][Col][Index] += Record[Row + 1][Col][Current];
        Record[Row][Col][Index] %= MOD;
      }
    }
  }
  return  Record[0][0][0];
}
#endif
//
// Your task is to calculate the number of paths you can take from the top-left cell (0, 0) to the bottom-right cell
// (m - 1, n - 1) satisfying the following constraints:
//
// You can either move to the right or down. Formally, from the cell (i, j) you may move to the cell (i, j + 1)
// or to the cell (i + 1, j) if the target cell exists.
// The XOR of all the numbers on the path must be equal to k.
// Return the total number of such paths.
//
// Since the answer can be very large, return the result modulo 10^9 + 7.
//
// Constraints:
//
// 1 <= m == grid.length <= 300
// 1 <= n == grid[r].length <= 300
// 0 <= grid[r][c] < 16
// 0 <= k < 16
//
// Runtime  49    ms  Beats  100.00%
// Memory   16.40 MB  Beats  100.00%
//
//
int countPathsWithXorValue(int** grid, int gridSize, int* gridColSize, int k) {
  int    **Record;
  int    **Next;
  int    Row;
  int    Col;
  int    Index;
  int    Current;
  int    Value;

  //
  // Space improvement. Instead of using tree-dimension arrays.
  // change to use two-dimension array for this.
  //

  Record = (int **)malloc ((*gridColSize + 1) *sizeof (int *));
  Next   = (int **)malloc ((*gridColSize + 1) *sizeof (int *));
  for (Col = 0; Col < *gridColSize + 1; Col++) {
    Record[Col] = malloc (16 * sizeof (int));
    Next[Col]   = malloc (16 * sizeof (int));
    for (Index = 0; Index < 16; Index++) {
      Record[Col][Index] = 0;
      Next[Col][Index] = 0;
    }
  }


  Record[*gridColSize - 1][grid[gridSize - 1][*gridColSize - 1] ^ k] = 1;
  for (Row = gridSize - 1; Row >= 0; Row--) {
    for (Col = *gridColSize - 1; Col >= 0; Col--) {
      if (Row == gridSize - 1 && Col == *gridColSize - 1) {
        continue;
      }
      for (Index = 0; Index < 16; Index++) {
        Current = grid[Row][Col] ^ Index;
        Record[Col][Index] = (Record[Col + 1][Current] + Next[Col][Current]) % MOD;
      }
    }
    SWAP (Record, Next);
  }
  return  Next[0][0];
}

int
main (
  void
  )
{
  int  Result;
  int  Cols;
  int Index;
  int Logs1[3][3] = {{2, 1, 5},{7, 10, 0},{12, 6, 4}};
  int Logs2[3][4] = {{1, 3, 3, 3},{0, 3, 3, 2}, {3, 0, 1, 1}};
  int **Logs;

  //
  //  Example 1:
  //
  //  Input: grid = [[2, 1, 5], [7, 10, 0], [12, 6, 4]], k = 11
  //
  //  Output: 3
  //
  //  Explanation:
  //
  //  The 3 paths are:
  //
  //  (0, 0) -> (1, 0) -> (2, 0) -> (2, 1) -> (2, 2)
  //  (0, 0) -> (1, 0) -> (1, 1) -> (1, 2) -> (2, 2)
  //  (0, 0) -> (0, 1) -> (1, 1) -> (2, 1) -> (2, 2)
  //  Example 2:
  //
  //  Input: grid = [[1, 3, 3, 3], [0, 3, 3, 2], [3, 0, 1, 1]], k = 2
  //
  //  Output: 5
  //
  //  Explanation:
  //
  //  The 5 paths are:
  //
  //  (0, 0) -> (1, 0) -> (2, 0) -> (2, 1) -> (2, 2) -> (2, 3)
  //  (0, 0) -> (1, 0) -> (1, 1) -> (2, 1) -> (2, 2) -> (2, 3)
  //  (0, 0) -> (1, 0) -> (1, 1) -> (1, 2) -> (1, 3) -> (2, 3)
  //  (0, 0) -> (0, 1) -> (1, 1) -> (1, 2) -> (2, 2) -> (2, 3)
  //  (0, 0) -> (0, 1) -> (0, 2) -> (1, 2) -> (2, 2) -> (2, 3)
  //  Example 3:
  //
  //  Input: grid = [[1, 1, 1, 2], [3, 0, 3, 2], [3, 0, 2, 2]], k = 10
  //
  //  Output: 0
  //

  printf ("\n\n");

  Logs = malloc (3 * sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Logs[Index] = malloc (3 * sizeof (int));
    memcpy (Logs[Index], Logs1[Index], sizeof (int) * 3);
  }
  Cols = 3;
  Result = countPathsWithXorValue (Logs, 3, &Cols, 11);
  if (Result == 3) {
    printf ("countPathsWithXorValue is 3 and result is passed.\n");
  } else {
    printf ("countPathsWithXorValue is 3 but it shows %d. The result is failed.\n", Result);
  }

  Logs = malloc (3 * sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Logs[Index] = malloc (4 * sizeof (int));
    memcpy (Logs[Index], Logs2[Index], sizeof (int) * 4);
  }
  Cols = 4;
  Result = countPathsWithXorValue (Logs, 3, &Cols, 2);
  if (Result == 5) {
    printf ("countPathsWithXorValue is 5 and result is passed.\n");
  } else {
    printf ("countPathsWithXorValue is 5 but it shows %d. The result is failed.\n", Result);
  }


}