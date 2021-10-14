#include <stdio.h>
//
// Input: m = 3, n = 2
// Output: 3
// Explanation:
// From the top-left corner, there are a total of 3 ways to reach the bottom-right corner:
// 1. Right -> Down -> Down
// 2. Down -> Down -> Right
// 3. Down -> Right -> Down
//
//int uniquePaths(int m, int n){
//  int    **Dp;
//  int    Index;
//  int    Col;
//  int    Row;
//  int    Result;
//
//  //
//  // handle m or n is 1 case.
//  //
//  if (m == 1 || n == 1) {
//    return 1;
//  }
//  //
//  // Using Dp method (two dimensional array) to record the path.
//  //
//  Dp = (int **)calloc (m,  sizeof (int *));
//  for (Index = 0; Index < m; Index++) {
//    Dp[Index] = (int *)calloc (n, sizeof (int));
//  }
//  for (Index = 1; Index < n; Index++) {
//    Dp[0][Index] = 1;
//  }
//  for (Index = 1; Index < m; Index++) {
//    Dp[Index][0] = 1;
//  }
//
//  for (Row = 1; Row < m; Row++) {
//    for (Col = 1; Col < n; Col++) {
//      Dp[Row][Col] = Dp[Row - 1][Col] + Dp[Row][Col - 1];
//    }
//  }
//  Result = Dp[m - 1][n -1];
//  free (Dp);
//  return Result;
//}

//
// Input: m = 3, n = 2
// Output: 3
// Explanation:
// From the top-left corner, there are a total of 3 ways to reach the bottom-right corner:
// 1. Right -> Down -> Down
// 2. Down -> Down -> Right
// 3. Down -> Right -> Down
//
int uniquePaths(int m, int n){
  int    *Dp;
  int    Index;
  int    Col;
  int    Row;
  int    Result;

  //
  // try to use one dimensional array for this.
  //
  Dp = (int *)calloc (n,  sizeof (int));

  for (Index = 0; Index < n; Index++) {
    Dp[Index] = 1;
  }
  for (Row = 1; Row < m; Row++) {
    for (Col = 1; Col < n; Col++) {
      Dp[Col ] = Dp[Col] + Dp[Col - 1];
    }
  }
  Result = Dp[n - 1];
  free (Dp);
  return Result;
}

int
main (
  void
  )
{
  printf ("7 X 3 two dimensional array is %d\n", uniquePaths (7, 3));
  printf ("3 X 3 two dimensional array is %d\n", uniquePaths (3, 3));

}