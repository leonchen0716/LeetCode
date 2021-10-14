#include <stdio.h>
#include <stdLib.h>


#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))

//
//
// Given a m x n grid filled with non-negative numbers, find a path from top left
// to bottom right, which minimizes the sum of all numbers along its path.
// Note: You can only move either down or right at any point in time.
//
// Ex:
// Input: grid = [[1,3,1],[1,5,1],[4,2,1]]
// Output: 7
// Explanation: Because the path 1 ¡÷ 3 ¡÷ 1 ¡÷ 1 ¡÷ 1 minimizes the sum.
int minPathSum(int** grid, int gridSize, int* gridColSize){
  int    **Dp;
  int    Index;
  int    Col;
  int    Row;
  int    Result;
  //
  // Using Dp method (two dimensional array) to record the path.
  //
  Dp = (int **)calloc (gridSize,  sizeof (int *));
  for (Index = 0; Index < gridSize; Index++) {
    Dp[Index] = (int *)calloc (*gridColSize, sizeof (int));
  }
  Dp[0][0] = grid[0][0];

  for (Index = 1; Index < gridSize; Index++) {
    Dp[Index][0] = grid[Index][0] + Dp[Index - 1][0];
//    printf ("Dp[%d][0] is %d\n", Index, Dp[Index][0]);
  }

  for (Index = 1; Index < *gridColSize; Index++) {
    Dp[0][Index] = grid[0][Index] + Dp[0][Index - 1];
//    printf ("Dp[%d][%d] is %d\n", 0, Index , Dp[0][Index]);
  }

  for (Row = 1; Row < gridSize; Row++) {
    for (Col = 1; Col < *gridColSize; Col++) {
      Dp[Row][Col] = grid[Row][Col] + MIN (Dp[Row][Col - 1], Dp[Row - 1][Col]);
//      printf ("Dp[%d][%d] is %d\n", Row, Col , Dp[Row][Col]);
    }
  }
  Result = Dp[gridSize - 1][*gridColSize - 1];
  for (Index = 0; Index < gridSize; Index++) {
    free (Dp[Index]);
  }
  free (Dp);
  return Result;
}


int
main (
  void
  )
{
  int  MatrixTemp[3][3] = {{1,3,1},{1,5,1},{4,2,1}};
  int  **Matrix;
  int  Index;
  int  obstacleGridColSize;
  int  Matrix2Temp[2][3] = {{1,2,3},{4,5,6}};
  int  **Matrix2;

  Matrix = (int **)calloc (3,  sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Matrix[Index] = (int *)calloc (3, sizeof (int));
    memcpy (Matrix[Index], MatrixTemp[Index], 3 * sizeof (int));
  }
  obstacleGridColSize = 3;
  printf ("7 X 3 two dimensional array is %d\n", minPathSum (Matrix, 3, &obstacleGridColSize));

  Matrix2 = (int **)calloc (2,  sizeof (int *));
  for (Index = 0; Index < 2; Index++) {
    Matrix2[Index] = (int *)calloc (3, sizeof (int));
    memcpy (Matrix2[Index], Matrix2Temp[Index], 3 * sizeof (int));
  }
  obstacleGridColSize = 3;
  printf ("7 X 3 two dimensional array is %d\n", minPathSum (Matrix2, 2, &obstacleGridColSize));


}