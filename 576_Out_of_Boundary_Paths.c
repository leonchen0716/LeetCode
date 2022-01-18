#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#if 0
#define  MOD 1000000007

int Dfs (int m, int n, int RemainingMove, int Row, int Col, int ***Dp) {
  int  TempValue;

  if (Row < 0 || Row >= m || Col < 0 || Col >= n) {
    return 1;
  }
  if (RemainingMove == 0) {
    return 0;
  }
  if (Dp[Row][Col][RemainingMove] != -1) {
    return Dp[Row][Col][RemainingMove];
  }

  TempValue = 0;
  TempValue = (TempValue + Dfs (m, n, RemainingMove - 1, Row + 1, Col,     Dp)) % MOD;
  TempValue = (TempValue + Dfs (m, n, RemainingMove - 1, Row    , Col + 1, Dp)) % MOD;
  TempValue = (TempValue + Dfs (m, n, RemainingMove - 1, Row - 1, Col,     Dp)) % MOD;
  TempValue = (TempValue + Dfs (m, n, RemainingMove - 1, Row    , Col - 1, Dp)) % MOD;
  Dp[Row][Col][RemainingMove] = TempValue;
  return TempValue;
}
//
// There is an m x n grid with a ball. The ball is initially at the position [startRow, startColumn].
// You are allowed to move the ball to one of the four adjacent cells in the grid (possibly out of
// the grid crossing the grid boundary). You can apply at most maxMove moves to the ball.
//
// Given the five integers m, n, maxMove, startRow, startColumn, return the number of paths to move
// the ball out of the grid boundary. Since the answer can be very large, return it modulo 109 + 7.
//
// Runtime: 0 ms
// Memory Usage: 8.4 MB
//
int findPaths(int m, int n, int maxMove, int startRow, int startColumn){
  int  ***Dp;
  int  Row;
  int  Col;
  int  Move;
  int  Result;

  //
  // Top down version solution: DFS + memorization. (Top-Down)
  //
  Dp = malloc (m * sizeof (int **));
  for (Row = 0; Row < m; Row++) {
    Dp[Row] = malloc (n * sizeof (int *));
  }
  for (Row = 0; Row < m; Row++) {
    for (Col = 0; Col < n; Col++) {
      Dp[Row][Col] = malloc ((maxMove + 1) * sizeof (int));
      for (Move = 0; Move <= maxMove; Move++) {
        Dp[Row][Col][Move] = -1;
      }
    }
  }
  Result = Dfs (m, n, maxMove, startRow, startColumn, Dp);

  for (Row = 0; Row < m; Row++) {
    for (Col = 0; Col < n; Col++) {
      free (Dp[Row][Col]);
    }
  }
  for (Row = 0; Row < m; Row++) {
    free (Dp[Row]);
  }
  free (Dp);
  return Result;
}
#endif

#define  MOD 1000000007



void ZeroMem ( int **Dp, int Rows, int Cols) {
  int  Row;
  int  Col;

  for (Row = 0; Row < Rows; Row++) {
    for (Col = 0; Col < Cols; Col++) {
      Dp[Row][Col] = 0;
    }
  }
}
//
// There is an m x n grid with a ball. The ball is initially at the position [startRow, startColumn].
// You are allowed to move the ball to one of the four adjacent cells in the grid (possibly out of
// the grid crossing the grid boundary). You can apply at most maxMove moves to the ball.
//
// Given the five integers m, n, maxMove, startRow, startColumn, return the number of paths to move
// the ball out of the grid boundary. Since the answer can be very large, return it modulo 109 + 7.
//
// Runtime: 21 ms
// Memory Usage: 6 MB
//
int findPaths(int m, int n, int maxMove, int startRow, int startColumn){
  int  **Dp;
  int  **Temp;
  int  **Temp2;
  int  Row;
  int  Col;
  int  Step;
  int  Result;
  int  Direction[4][2] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};
  int  Dir;
  int  NewX;
  int  NewY;

  //
  // DP Down-Top solution. Compress 3D array to 2D array.
  //
  Dp   = malloc (m * sizeof (int *));
  Temp = malloc (m * sizeof (int *));
  for (Row = 0; Row < m; Row++) {
    Dp  [Row] = calloc (n, sizeof (int));
    Temp[Row] = calloc (n, sizeof (int));
  }

  Dp[startRow][startColumn] = 1;
  Result = 0;
  for (Step = 0; Step < maxMove; Step++) {
    ZeroMem (Temp, m, n);
    for (Row = 0; Row < m; Row++) {
      for (Col = 0; Col < n; Col++) {
        for (Dir = 0; Dir < 4; Dir++) {
          NewX = Row + Direction[Dir][0];
          NewY = Col + Direction[Dir][1];
          if (NewX < 0 || NewX >= m || NewY < 0 || NewY >= n) {
            Result = (Result + Dp[Row][Col]) % MOD;
          } else {
            Temp[NewX][NewY] = (Temp[NewX][NewY] + Dp[Row][Col]) % MOD;
          }
        }
      }
    }
    Temp2 = Dp;
    Dp    = Temp;
    Temp  = Temp2;
  }

  for (Row = 0; Row < m; Row++) {
    free (Dp[Row]);
    free (Temp[Row]);
  }
  free (Dp);
  free (Temp);

  return Result;
}
//
// Example 1:
// Input: m = 2, n = 2, maxMove = 2, startRow = 0, startColumn = 0
// Output: 6
//
// Example 2:
// Input: m = 1, n = 3, maxMove = 3, startRow = 0, startColumn = 1
// Output: 12
//
void
main (
  void
  )
{

  printf ("findPaths is %d\n", findPaths (2, 2, 2, 0, 0));
  printf ("findPaths is %d\n", findPaths (1, 3, 3, 0, 1));
}
