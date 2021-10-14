#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

void SetIslandToDisalbe (char** grid, int gridSize, int gridColSize, int Row, int Col) {
  if (Row < 0 || Row >= gridSize || Col < 0 || Col >= gridColSize) {
    return;
  }
  if (grid[Row][Col] == '0') {
    return;
  }
  grid[Row][Col] = '0';
  SetIslandToDisalbe (grid, gridSize, gridColSize, Row + 1, Col    );
  SetIslandToDisalbe (grid, gridSize, gridColSize, Row    , Col + 1);
  SetIslandToDisalbe (grid, gridSize, gridColSize, Row - 1, Col    );
  SetIslandToDisalbe (grid, gridSize, gridColSize, Row    , Col - 1);
}
//
// Given an m x n 2D binary grid grid which represents a map of '1's (land) and
// '0's (water), return the number of islands.
//
// An island is surrounded by water and is formed by connecting adjacent lands
// horizontally or vertically. You may assume all four edges of the grid are all
// surrounded by water.
//
// Input: grid = [
//   ["1","1","1","1","0"],
//   ["1","1","0","1","0"],
//   ["1","1","0","0","0"],
//   ["0","0","0","0","0"]
// ]
// Output: 1
//
// Input: grid = [
//   ["1","1","0","0","0"],
//   ["1","1","0","0","0"],
//   ["0","0","1","0","0"],
//   ["0","0","0","1","1"]
// ]
// Output: 3
//
// Runtime: 20 ms
// Memory Usage: 9.3 MB
//
int numIslands(char** grid, int gridSize, int* gridColSize){
  //
  // After find a 1 and add 1, Using BFS to fill all of 1 in the same island to 0.
  // The final result is the count of island.
  //
  int   Row;
  int   Col;
  int   Result;

  Result = 0;
  for (Row = 0; Row < gridSize; Row++) {
    for (Col = 0; Col < gridColSize[0]; Col++) {
      if (grid[Row][Col] == '1') {
        Result++;
        SetIslandToDisalbe (grid, gridSize, gridColSize[0], Row, Col);
      }
    }
  }
  return Result;
}


void
main (
  void
  )
{
  char Matrix1Temp[4][5] = {{'1','1','1','1','0'}, {'1','1','0','1','0'}, {'1','1','0','0','0'}, {'0','0','0','0','0'}};
  char **Matrix1;
  char Matrix2Temp[4][5] = {{'1','1','0','0','0'}, {'1','1','0','0','0'}, {'0','0','1','0','0'}, {'0','0','0','1','1'}};
  char **Matrix2;
  int  Index;
  int  *ColSize;

  Matrix1 = (char **)malloc (4 * sizeof (char *));
  ColSize = (int *)malloc (4 * sizeof (int));
  for (Index = 0; Index < 4; Index++) {
    Matrix1[Index] = (char *)malloc (5 * sizeof (char));
    ColSize[Index] = 5;
    memcpy (Matrix1[Index], Matrix1Temp[Index], sizeof (char) * 5);
  }

  printf ("The island count is %d\n", numIslands (Matrix1, 4, ColSize));

  Matrix2 = (char **)malloc (4 * sizeof (char *));
  ColSize = (int *)malloc (4 * sizeof (int));
  for (Index = 0; Index < 4; Index++) {
    Matrix2[Index] = (char *)malloc (5 * sizeof (char));
    ColSize[Index] = 5;
    memcpy (Matrix2[Index], Matrix2Temp[Index], sizeof (char) * 5);
  }

  printf ("The island count is %d\n", numIslands (Matrix2, 4, ColSize));
}