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

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

void
PrintStrings (char **matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %s", matrix[Row]);
  }
  printf ("\n");
}

#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))

int  Dfs (int *Value, int i, int j, int **Dp) {
  int  Res;

  Res = INT_MAX;
  if (Dp[i][j] != 0) {
    return Dp[i][j];
  }
  if (j - i < 2) {
    return 0;
  }
  for (int k = i + 1; k < j; k++) {
    Res = MIN (Res, Value[i] * Value[j] * Value[k] + Dfs (Value, i, k, Dp) + Dfs (Value, k, j, Dp));
  }
  Dp[i][j] = Res;
  return Res;
}
//
// You have a convex n-sided polygon where each vertex has an integer value. You are given an
// integer array values where values[i] is the value of the ith vertex in clockwise order.
//
// Polygon triangulation is a process where you divide a polygon into a set of triangles and the
// vertices of each triangle must also be vertices of the original polygon. Note that no other
// shapes other than triangles are allowed in the division. This process will result in n - 2 triangles.
//
// You will triangulate the polygon. For each triangle, the weight of that triangle is the product
// of the values at its vertices. The total score of the triangulation is the sum of these weights
// over all n - 2 triangles.
//
// Return the minimum possible score that you can achieve with some triangulation of the polygon.
//
// Constraints:
//
// n == values.length
// 3 <= n <= 50
// 1 <= values[i] <= 100
//
// Runtime  3    ms   Beats   100.00%
// Memory   8.26 MB   Beats   100.00%
//
int minScoreTriangulation(int* values, int valuesSize) {
  int   **Dp;
  int   Res;

  //
  // refer to solution at https://leetcode.com/problems/minimum-score-triangulation-of-polygon/solutions/286753/c-with-picture/?envType=daily-question&envId=2025-09-29
  // DFS + memoisation.
  //
  Dp = malloc (valuesSize * sizeof (int *));
  for (int i = 0; i < valuesSize; i++) {
    Dp[i] = calloc (valuesSize, sizeof (int));
  }
  Res = Dfs (values, 0, valuesSize - 1, Dp);
  for (int i = 0; i < valuesSize; i++) {
    free (Dp[i]);
  }
  free (Dp);
  return Res;
}


int
main (
  void
  )
{
  int    Result;
  int    nums1[] = {1,2,3};
  int    nums2[] = {3,7,4,5};
  int    nums3[] = {1,3,1,4,1,5};
  //
  //Example 1:
  //
  //
  //
  //Input: values = [1,2,3]
  //
  //Output: 6
  //
  //Explanation: The polygon is already triangulated, and the score of the only triangle is 6.
  //
  //Example 2:
  //
  //
  //
  //Input: values = [3,7,4,5]
  //
  //Output: 144
  //
  //Explanation: There are two triangulations, with possible scores: 3*7*5 + 4*5*7 = 245, or 3*4*5 + 3*4*7 = 144.
  //The minimum score is 144.
  //
  //Example 3:
  //
  //
  //
  //Input: values = [1,3,1,4,1,5]
  //
  //Output: 13
  //
  //Explanation: The minimum score triangulation is 1*1*3 + 1*1*4 + 1*1*5 + 1*1*1 = 13.
  //
  printf ("\n\n");

  Result = minScoreTriangulation (nums1, sizeof (nums1) / sizeof (int));
  if (Result == 6) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but it is %d\n", 6, Result);
  }

  Result = minScoreTriangulation (nums2, sizeof (nums2) / sizeof (int));
  if (Result == 144) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but it is %d\n", 144, Result);
  }

  Result = minScoreTriangulation (nums3, sizeof (nums3) / sizeof (int));
  if (Result == 13) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but it is %d\n", 13, Result);
  }

  return 0;
}