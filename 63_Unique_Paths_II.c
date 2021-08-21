#include <stdio.h>

//int uniquePathsWithObstacles(int** obstacleGrid, int obstacleGridSize, int* obstacleGridColSize){
//  int    **Dp;
//  int    Index;
//  int    Col;
//  int    Row;
//  int    Result;
//
//  //
//  // handle m or n is 1 case.
//  //
//  if (obstacleGrid[0][0] == 1) {
//    return 0;
//  }
//  if (obstacleGridSize == 1 && *obstacleGridColSize == 1) {
//    return obstacleGrid[0][0] == 1 ? 0 : 1;
//  }
//  if (obstacleGridSize == 1) {
//    for (Index = 0; Index <  *obstacleGridColSize; Index++) {
//      if (obstacleGrid[0][Index] == 1) {
//        return 0;
//      }
//    }
//    return 1;
//  }
//  if (*obstacleGridColSize == 1) {
//    for (Index = 0; Index <  obstacleGridSize; Index++) {
//      if (obstacleGrid[Index][0] == 1) {
//        return 0;
//      }
//    }
//    return 1;
//  }
//  //
//  // Using Dp method (two dimensional array) to record the path.
//  //
//  Dp = (int **)calloc (obstacleGridSize,  sizeof (int *));
//  for (Index = 0; Index < obstacleGridSize; Index++) {
//    Dp[Index] = (int *)calloc (*obstacleGridColSize, sizeof (int));
//  }
//  Dp[0][0] = 1;
//  for (Index = 1; Index < *obstacleGridColSize; Index++) {
//    if (obstacleGrid[0][Index] == 0) {
//      Dp[0][Index] = Dp[0][Index - 1];
//    }
//  }
//  for (Index = 1; Index < obstacleGridSize; Index++) {
//    if (obstacleGrid[Index][0] == 0) {
//      Dp[Index][0] = Dp[Index - 1][0];
//    }
//  }
//
//  for (Row = 1; Row < obstacleGridSize; Row++) {
//    for (Col = 1; Col < *obstacleGridColSize; Col++) {
//      if (obstacleGrid[Row][Col] == 0) {
//        Dp[Row][Col] = Dp[Row - 1][Col] + Dp[Row][Col - 1];
//      }
//    }
//  }
//  Result = Dp[obstacleGridSize - 1][*obstacleGridColSize -1];
//  free (Dp);
//  return Result;
//}

int uniquePathsWithObstacles(int** obstacleGrid, int obstacleGridSize, int* obstacleGridColSize){
  int    **Dp;
  int    Index;
  int    Col;
  int    Row;
  int    Result;

  //
  // Using Dp method (two dimensional array) to record the path.
  //
  Dp = (int **)calloc (obstacleGridSize,  sizeof (int *));
  for (Index = 0; Index < obstacleGridSize; Index++) {
    Dp[Index] = (int *)calloc (*obstacleGridColSize, sizeof (int));
  }
  Dp[0][0] = (obstacleGrid[0][0] == 1) ? 0 : 1;
  for (Index = 1; Index < *obstacleGridColSize; Index++) {
    if (obstacleGrid[0][Index] == 0) {
      Dp[0][Index] = Dp[0][Index - 1];
    }
  }
  for (Index = 1; Index < obstacleGridSize; Index++) {
    if (obstacleGrid[Index][0] == 0) {
      Dp[Index][0] = Dp[Index - 1][0];
    }
  }
  for (Row = 1; Row < obstacleGridSize; Row++) {
    for (Col = 1; Col < *obstacleGridColSize; Col++) {
      if (obstacleGrid[Row][Col] == 0) {
        Dp[Row][Col] = Dp[Row - 1][Col] + Dp[Row][Col - 1];
      }
    }
  }
  Result = Dp[obstacleGridSize - 1][*obstacleGridColSize -1];
  for (Index = 0; Index < obstacleGridSize; Index++) {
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
  int  MatrixTemp[3][3] = {{0,0,0},{0,1,0},{0,0,0}};
  int  **Matrix;
  int  Index;
  int  obstacleGridColSize;
  int  Matrix2Temp[1][2] = {{0,0}};
  int  **Matrix2;
  Matrix = (int **)calloc (3,  sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Matrix[Index] = (int *)calloc (3, sizeof (int));
    memcpy (Matrix[Index], MatrixTemp[Index], 3 * sizeof (int));
  }
  obstacleGridColSize = 3;
  printf ("7 X 3 two dimensional array is %d\n", uniquePathsWithObstacles (Matrix, 3, &obstacleGridColSize));

  Matrix2 = (int **)calloc (1,  sizeof (int *));
  for (Index = 0; Index < 1; Index++) {
    Matrix2[Index] = (int *)calloc (2, sizeof (int));
    memcpy (Matrix2[Index], Matrix2Temp[Index], 2 * sizeof (int));
  }
  obstacleGridColSize = 2;
  printf ("7 X 3 two dimensional array is %d\n", uniquePathsWithObstacles (Matrix2, 1, &obstacleGridColSize));


}