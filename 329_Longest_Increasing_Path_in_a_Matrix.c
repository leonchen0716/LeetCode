#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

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

int Dfs (int **Matrix, int Row, int Col, int RowSize, int ColSize, int **Cache) {
  int Directions [4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
  int Index;
  int MaxLen;
  int Len;
  int CurrentRow;
  int CurrentCol;

  if (Cache[Row][Col] != 0) {
    return Cache[Row][Col];
  }
  MaxLen = 1;

  for (Index = 0; Index < 4; Index++) {
    CurrentRow = Row + Directions[Index][0];
    CurrentCol = Col + Directions[Index][1];
    if (CurrentRow < 0 || CurrentRow >= RowSize ||
        CurrentCol < 0 || CurrentCol >= ColSize) {
      continue;
    }
    if (Matrix[Row][Col] >= Matrix[CurrentRow][CurrentCol]) {
      continue;
    }
    Len = 1 + Dfs (Matrix, CurrentRow, CurrentCol, RowSize, ColSize, Cache);
    if (MaxLen < Len) {
      MaxLen = Len;
    }
  }
  Cache[Row][Col] = MaxLen;
  return MaxLen;
}


//
// Given an m x n integers matrix, return the length of the longest increasing path in matrix.
//
// From each cell, you can either move in four directions: left, right, up, or down. You may not move
//   diagonally or move outside the boundary (i.e., wrap-around is not allowed).
//
// Input: matrix = [[9,9,4],[6,6,8],[2,1,1]]
// Output: 4
// Explanation: The longest increasing path is [1, 2, 6, 9].
//
// Input: matrix = [[3,4,5],[3,2,6],[2,2,1]]
// Output: 4
// Explanation: The longest increasing path is [3, 4, 5, 6]. Moving diagonally is not allowed.
//
// Input: matrix = [[1]]
// Output: 1
//
// Runtime: 40 ms
// Memory Usage: 8.2 MB
//
int longestIncreasingPath(int** matrix, int matrixSize, int* matrixColSize) {
  int  **Cache;
  int  Row;
  int  Col;
  int  MaxLen;
  int  Len;

  //
  // Using DFS (Deep First Search) to find maximum deepth and using
  // DP to record the result to improve performance.
  //
  Cache = (int **)calloc (matrixSize,  sizeof (int *));
  for (Row = 0; Row < matrixSize; Row++) {
    Cache[Row] = (int *)calloc (matrixColSize[0], sizeof (int));
  }
  MaxLen = 1;

  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixColSize[0]; Col++) {
      Len = Dfs (matrix, Row, Col, matrixSize, *matrixColSize, Cache);
      if (Len > MaxLen) {
        MaxLen = Len;
      }
    }
  }
  for (Row = 0; Row < matrixSize; Row++) {
    free (Cache[Row]);
  }
  free (Cache);
  return MaxLen;
}

int
main (
  void
  )
{
  int Matrix1Temp[3][3] = {{9,9,4}, {6,6,8}, {2,1,1}};
  int **Matrix1;
  int Matrix2Temp[3][3] = {{3,4,5},{3,2,6},{2,2,1}};
  int **Matrix2;
  int Matrix3Temp[1][1] = {{1}};
  int **Matrix3;
  int Index;
  int ColSize;

  Matrix1 = (int **)malloc (3 * sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Matrix1[Index] = (int *)malloc (3 * sizeof (int));
    memcpy (Matrix1[Index], Matrix1Temp[Index], sizeof (int) * 3);
  }
  PrintTwoDimensionalArray (Matrix1, 3, 3);
  ColSize = 3;
  printf ("The result is %d\n", longestIncreasingPath (Matrix1, 3, &ColSize));

  Matrix2 = (int **)malloc (3 * sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Matrix2[Index] = (int *)malloc (3 * sizeof (int));
    memcpy (Matrix2[Index], Matrix2Temp[Index], sizeof (int) * 3);
  }

  PrintTwoDimensionalArray (Matrix2, 3, 3);
  ColSize = 3;
  printf ("The result is %d\n", longestIncreasingPath (Matrix2, 3, &ColSize));
  Matrix3 = (int **)malloc (1 * sizeof (int *));
  for (Index = 0; Index < 1; Index++) {
    Matrix3[Index] = (int *)malloc (1 * sizeof (int));
    memcpy (Matrix3[Index], Matrix3Temp[Index], sizeof (int) * 1);
  }

  PrintTwoDimensionalArray (Matrix3, 1, 1);
  ColSize = 1;
  printf ("The result is %d\n", longestIncreasingPath (Matrix3, 1, &ColSize));
}








