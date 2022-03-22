#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <limits.h>
#include "uthash.h"

typedef struct {
  int Row;
  int Col;
} INFO;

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

//
// You are given an m x n binary matrix grid. An island is a group of 1's (representing land)
// connected 4-directionally (horizontal or vertical.) You may assume all four edges of the
// grid are surrounded by water.
//
// The area of an island is the number of cells with a value 1 in the island.
//
// Return the maximum area of an island in grid. If there is no island, return 0.
//
// Runtime: 16 ms
// Memory Usage: 8.2 MB
//
int maxAreaOfIsland(int** grid, int gridSize, int* gridColSize){
  int     Cols;
  int     Rows;
  int     CurRow;
  int     CurCol;
  int     Row;
  int     Col;
  INFO   *Queue;
  bool    **Record;
  int    Area;
  int    MaxArea;
  int    Start;
  int    End;
  int    Index;
  int    Directions[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};

  Rows = gridSize;
  Cols = *gridColSize;

  //
  // Using BFS
  //
  Record = malloc (Rows * sizeof (bool *));
  for (CurRow = 0; CurRow < Rows; CurRow++) {
    Record[CurRow] = calloc (Cols, sizeof (bool));
  }
  Queue = malloc (Rows * Cols * sizeof (INFO));

  MaxArea = 0;

  for (CurRow = 0; CurRow < Rows; CurRow++) {
    for (CurCol = 0; CurCol < Cols; CurCol++) {
      if (grid[CurRow][CurCol] == 1 && Record[CurRow][CurCol] == 0) {
        Start = 0;
        End = 0;
        Area = 0;
        Queue[End].Row = CurRow;
        Queue[End].Col = CurCol;
        Record[CurRow][CurCol] = true;
        End++;
        while (Start < End) {
          for (Index = 0; Index < 4; Index++) {
            Row = Queue[Start].Row + Directions[Index][0];
            Col = Queue[Start].Col + Directions[Index][1];
            if (Row < 0 || Row >= Rows || Col < 0 || Col >= Cols) {
              continue;
            }
            if (grid[Row][Col] == 0 || Record[Row][Col]) {
              continue;
            }
            Queue[End].Row = Row;
            Queue[End].Col = Col;
            Record[Row][Col] = true;
            End++;
          }
          Start++;
          Area++;
        }
        if (Area > MaxArea) {
          MaxArea = Area;
        }
      }
    }
  }
  free (Queue);
  for (CurRow = 0; CurRow < Rows; CurRow++) {
    Record[CurRow] = calloc (Cols, sizeof (int));
  }

  return MaxArea;
}
//
// Example 1:
//
// Input: grid = [[0,0,1,0,0,0,0,1,0,0,0,0,0],[0,0,0,0,0,0,0,1,1,1,0,0,0],[0,1,1,0,1,0,0,0,0,0,0,0,0],
//               [0,1,0,0,1,1,0,0,1,0,1,0,0],[0,1,0,0,1,1,0,0,1,1,1,0,0],[0,0,0,0,0,0,0,0,0,0,1,0,0],
//               [0,0,0,0,0,0,0,1,1,1,0,0,0],[0,0,0,0,0,0,0,1,1,0,0,0,0]]
// Output: 6
// Explanation: The answer is not 11, because the island must be connected 4-directionally.
// Example 2:
//
// Input: grid = [[0,0,0,0,0,0,0,0]]
// Output: 0
//
void
main (
  void
  )
{
  int Matrix1Temp[8][13] = {{0,0,1,0,0,0,0,1,0,0,0,0,0}, {0,0,0,0,0,0,0,1,1,1,0,0,0}, {0,1,1,0,1,0,0,0,0,0,0,0,0}, {0,1,0,0,1,1,0,0,1,0,1,0,0},
                            {0,1,0,0,1,1,0,0,1,1,1,0,0}, {0,0,0,0,0,0,0,0,0,0,1,0,0}, {0,0,0,0,0,0,0,1,1,1,0,0,0}, {0,0,0,0,0,0,0,1,1,0,0,0,0} };
  int **Matrix1;
  int Matrix2Temp[1][8] = {{0,0,0,0,0,0,0,0}};
  int **Matrix2;
  int Index;
  int Col;

  Matrix1 = (int **)malloc (8 * sizeof (int *));
  for (Index = 0; Index < 8; Index++) {
    Matrix1[Index] = (int *)malloc (13 * sizeof (int));
    memcpy (Matrix1[Index], Matrix1Temp[Index], sizeof (int) * 13);
  }
  Col = 13;
//  PrintTwoDimensionalArray (Matrix1, 8, 13);
  printf ("maxAreaOfIsland is %d\n", maxAreaOfIsland (Matrix1, 8, &Col));
  Matrix2 = (int **)malloc (1 * sizeof (int *));
  for (Index = 0; Index < 1; Index++) {
    Matrix2[Index] = (int *)malloc (8 * sizeof (int));
    memcpy (Matrix2[Index], Matrix2Temp[Index], sizeof (int) * 8);
  }

//  PrintTwoDimensionalArray (Matrix1, 1, 8);
  Col = 8;
  printf ("maxAreaOfIsland is %d\n", maxAreaOfIsland (Matrix2, 1, &Col));
}


