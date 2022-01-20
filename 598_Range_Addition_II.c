#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

//
// You are given an m x n matrix M initialized with all 0's and an array of
// operations ops, where ops[i] = [ai, bi] means M[x][y] should be incremented
// by one for all 0 <= x < ai and 0 <= y < bi.
//
// Count and return the number of maximum integers in the matrix after
// performing all the operations.
//
// Runtime: 16 ms
// Memory Usage: 7.2 MB
//
int maxCount(int m, int n, int** ops, int opsSize, int* opsColSize){
  int  Rows;
  int  Cols;
  int  Index;

  Rows = m;
  Cols = n;

  for (Index = 0; Index < opsSize; Index++) {
    if (Rows > ops[Index][0]) {
      Rows = ops[Index][0];
    }
    if (Cols > ops[Index][1]) {
      Cols = ops[Index][1];
    }
  }
  return Rows * Cols;
}
//
// Input: m = 3, n = 3, ops = [[2,2],[3,3]]
// Output: 4
// Explanation: The maximum integer in M is 2, and there are four of it in M. So return 4.
// Example 2:
//
// Input: m = 3, n = 3, ops = [[2,2],[3,3],[3,3],[3,3],[2,2],[3,3],[3,3],[3,3],[2,2],[3,3],[3,3],[3,3]]
// Output: 4
// Example 3:
//
// Input: m = 3, n = 3, ops = []
// Output: 9
//
void
main (
  void
  )
{
  int Matrix1Temp[2][2] = {{2,2},{3,3}};
  int **Matrix1;
  int Matrix2Temp[12][2] = {{2,2},{3,3},{3,3},{3,3},{2,2},{3,3},{3,3},{3,3},{2,2},{3,3},{3,3},{3,3}};
  int **Matrix2;
  int Cols1[2] = {2, 2};
  int Cols2[12] = {2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2};
  int Index;

  Matrix1 = (int **)malloc (2 * sizeof (int *));
  for (Index = 0; Index < 2; Index++) {
    Matrix1[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Matrix1[Index], Matrix1Temp[Index], sizeof (int) * 2);
  }

  printf ("The maxCount is %d\n", maxCount (3, 3, Matrix1, 2, Cols1));

  Matrix2 = (int **)malloc (12 * sizeof (int *));
  for (Index = 0; Index < 12; Index++) {
    Matrix2[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Matrix2[Index], Matrix2Temp[Index], sizeof (int) * 2);
  }
  printf ("The maxCount is %d\n", maxCount (3, 3, Matrix2, 12, Cols1));

  printf ("The maxCount is %d\n", maxCount (3, 3, NULL, 0, NULL));
}
