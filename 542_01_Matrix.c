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

typedef struct {
  int  X;
  int  Y;
} INFO;
//
// Given an m x n binary matrix mat, return the distance of the nearest 0 for each cell.
//
// The distance between two adjacent cells is 1.
//
// Runtime: 258 ms
// Memory Usage: 26.2 MB
//
int** updateMatrix(int** mat, int matSize, int* matColSize, int* returnSize, int** returnColumnSizes){
  int    Index;
  INFO   *Queue;
  int    Head;
  int    Tail;
  int    Total;
  int    Current;
  int    Row;
  int    Col;
  int    Dir[4][2] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};
  int    X;
  int    Y;

  //
  // add all of 0 to queue and then using the queue value
  // to find the distance. Once all of the field is set, return
  // as early as possible.
  //
  // Seems have DP soluton, need study how to implement it.
  *returnSize = matSize;
  *returnColumnSizes = malloc (matSize * sizeof (int));
  for (Index = 0; Index < matSize; Index++) {
    (*returnColumnSizes)[Index] = matColSize[Index];
  }
  Total = matSize * matColSize[0];
  Queue = malloc (Total * sizeof (INFO));
  Head  = 0;
  Tail  = 0;
  Current = 0;

  for (Row = 0; Row < matSize; Row++) {
    for (Col = 0; Col < matColSize[0]; Col++) {
      if (mat[Row][Col] == 0) {
        Queue[Tail].X     = Row;
        Queue[Tail].Y     = Col;
        Tail++;
        Current++;
      } else {
        mat[Row][Col] = -1;
      }
    }
  }

  while (Current != Total) {
    Row = Queue[Head].X;
    Col = Queue[Head].Y;
    for (Index = 0; Index < 4; Index++) {
      X = Row + Dir[Index][0];
      Y = Col + Dir[Index][1];
      if (X < 0 || X >= matSize || Y < 0 || Y >= matColSize[0] || mat[X][Y] != -1) {
        continue;
      }
      mat[X][Y] = mat[Row][Col] + 1;
      Current++;
      Queue[Tail].X     = X;
      Queue[Tail].Y     = Y;
      Tail++;
    }
    Head++;
  }
  free (Queue);
  return mat;
}
#endif

#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))
//
// Given an m x n binary matrix mat, return the distance of the nearest 0 for each cell.
//
// The distance between two adjacent cells is 1.
//
// Runtime: 176 ms
// Memory Usage: 24.2 MB
//
int** updateMatrix(int** mat, int matSize, int* matColSize, int* returnSize, int** returnColumnSizes){
  int    Index;
  int    Row;
  int    Col;
  int    Left;
  int    Up;
  int    Down;
  int    Right;
  //
  // Seems have DP soluton, need study how to implement it.
  // Yse, DP solution is better.
  // Idea is scanning from top and left and then scanning from
  // bottom and right.
  //
  //
  *returnSize = matSize;
  *returnColumnSizes = malloc (matSize * sizeof (int));
  for (Index = 0; Index < matSize; Index++) {
    (*returnColumnSizes)[Index] = matColSize[Index];
  }
  for (Row = 0; Row < matSize; Row++) {
    for (Col = 0; Col < matColSize[0]; Col++) {
      if (mat[Row][Col] != 0) {
        Left = Row - 1;
        Up   = Col - 1;
        mat[Row][Col] = matSize * matColSize[0];

        if (Left >= 0) {
          if (mat[Row][Col] > mat[Left][Col] + 1) {
            mat[Row][Col] = mat[Left][Col] + 1;
          }
        }
        if (Up >= 0) {
          if (mat[Row][Col] > mat[Row][Up] + 1) {
            mat[Row][Col] = mat[Row][Up] + 1;
          }
        }
      }
    }
  }
  for (Row = matSize - 1; Row >= 0; Row--) {
    for (Col = matColSize[0] - 1; Col >= 0; Col--) {
      if (mat[Row][Col] != 0) {
        Right  = Row + 1;
        Down   = Col + 1;
        if (Right < matSize) {
          if (mat[Row][Col] > mat[Right][Col] + 1) {
            mat[Row][Col] = mat[Right][Col] + 1;
          }
        }
        if (Down < matColSize[0]) {
          if (mat[Row][Col] > mat[Row][Down] + 1) {
            mat[Row][Col] = mat[Row][Down] + 1;
          };
        }
      }
    }
  }
  return mat;
}
//
// Example 1:
//
//
// Input: mat = [[0,0,0],[0,1,0],[0,0,0]]
// Output: [[0,0,0],[0,1,0],[0,0,0]]
// Example 2:
//
//
// Input: mat = [[0,0,0],[0,1,0],[1,1,1]]
// Output: [[0,0,0],[0,1,0],[1,2,1]]
//
void
main (
  void
  )
{
  int Matrix1Temp[3][3] = {{0,0,0}, {0,1,0}, {0,0,0}};
  int **Matrix1;
  int Matrix2Temp[3][3] = {{0,0,0}, {0,1,0}, {1,1,1}};
  int **Matrix2;
  int Index;
  int ColSize[3] = {3, 3, 3};
  int RetSize;
  int *RetColSize;
  int **RetBuffer;

  Matrix1 = (int **)malloc (3 * sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Matrix1[Index] = (int *)malloc (3 * sizeof (int));
    memcpy (Matrix1[Index], Matrix1Temp[Index], sizeof (int) * 3);
  }

  RetBuffer = updateMatrix (Matrix1, 3, ColSize, &RetSize, &RetColSize);
  PrintTwoDimensionalArray (RetBuffer, RetSize, RetColSize[0]);

  Matrix2 = (int **)malloc (3 * sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Matrix2[Index] = (int *)malloc (3 * sizeof (int));
    memcpy (Matrix2[Index], Matrix2Temp[Index], sizeof (int) * 3);
  }

  RetBuffer = updateMatrix (Matrix2, 3, ColSize, &RetSize, &RetColSize);
  PrintTwoDimensionalArray (RetBuffer, RetSize, RetColSize[0]);
}



