#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "uthash.h"


int GetNumbers (int** grid, int Rows, int Cols, int Row, int Col) {
  int Directions [4][2] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};
  int Count;
  int Index;
  int NextR;
  int NextC;

  Count = 0;
  for (Index = 0; Index < 4; Index++) {
    NextR = Row + Directions[Index][0];
    NextC = Col + Directions[Index][1];
    if (NextR < 0 || NextR >= Rows || NextC < 0 || NextC >= Cols || grid[NextR][NextC] == 0) {
      Count++;
    }
  }
  return Count;
}

//
// You are given row x col grid representing a map where grid[i][j] = 1 represents land and grid[i][j] = 0
// represents water.
//
// Grid cells are connected horizontally/vertically (not diagonally). The grid is completely surrounded by
// water, and there is exactly one island (i.e., one or more connected land cells).
//
// The island doesn't have "lakes", meaning the water inside isn't connected to the water around the island.
// One cell is a square with side length 1. The grid is rectangular, width and height don't exceed 100. Determine
// the perimeter of the island.
//
int islandPerimeter(int** grid, int gridSize, int* gridColSize){
  int Row;
  int Col;
  int Count;

  Count = 0;
  for (Row = 0; Row < gridSize; Row++) {
    for (Col = 0; Col < gridColSize[0]; Col++) {
      if (grid[Row][Col] != 0) {
        Count += GetNumbers (grid, gridSize, gridColSize[0], Row, Col);
      }
    }
  }
  return Count;
}
//
// Input: grid = [[0,1,0,0],[1,1,1,0],[0,1,0,0],[1,1,0,0]]
// Output: 16
// Explanation: The perimeter is the 16 yellow stripes in the image above.
// Example 2:
//
// Input: grid = [[1]]
// Output: 4
// Example 3:
//
// Input: grid = [[1,0]]
// Output: 4
//
void
main (
  void
  )
{
  int Matrix1Temp[4][4] = {{0,1,0,0}, {1,1,1,0}, {0,1,0,0}, {1,1,0,0}};
  int **Matrix1;
  int Matrix2Temp[1][1] = {{1}};
  int **Matrix2;
  int Matrix3Temp[1][2] = {{1, 0}};
  int **Matrix3;
  int Index;
  int ColSize;

  Matrix1 = (int **)malloc (4 * sizeof (int *));
  for (Index = 0; Index < 4; Index++) {
    Matrix1[Index] = (int *)malloc (4 * sizeof (int));
    memcpy (Matrix1[Index], Matrix1Temp[Index], sizeof (int) * 4);
  }
  ColSize = 4;
  printf ("islandPerimeter is %d\n", islandPerimeter (Matrix1, 4, &ColSize));

  Matrix2 = (int **)malloc (1 * sizeof (int *));
  for (Index = 0; Index < 1; Index++) {
    Matrix2[Index] = (int *)malloc (1 * sizeof (int));
    memcpy (Matrix2[Index], Matrix2Temp[Index], sizeof (int) * 1);
  }
  ColSize = 1;
  printf ("islandPerimeter is %d\n", islandPerimeter (Matrix2, 1, &ColSize));

  Matrix3 = (int **)malloc (1 * sizeof (int *));
  for (Index = 0; Index < 1; Index++) {
    Matrix3[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Matrix3[Index], Matrix3Temp[Index], sizeof (int) * 2);
  }
  ColSize = 2;
  printf ("islandPerimeter is %d\n", islandPerimeter (Matrix3, 1, &ColSize));
}
