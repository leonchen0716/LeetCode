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

//
// Quick sort for dobule pointer example
//
int cmp2(const void *a, const void *b)
{
 int *A = *(int **)a;
 int *B = *(int **)b;

 if (A[0] != B[0]) {
   return A[0] - B[0];
 }
 return B[1] - A[1];
}

//
// You are given a 2D array points of size n x 2 representing integer coordinates of some points on a 2D plane, where points[i] = [xi, yi].
//
// Count the number of pairs of points (A, B), where
//
// A is on the upper left side of B, and
// there are no other points in the rectangle (or line) they make (including the border).
// Return the count.
//
// Constraints:
//
// 2 <= n <= 50
// points[i].length == 2
// 0 <= points[i][0], points[i][1] <= 50
// All points[i] are distinct.
//
// Runtime  0     ms  Beats  100.00%
// Memory   10.60 MB  Beats  100.00%
//
 int numberOfPairs(int** points, int pointsSize, int* pointsColSize) {
  int   Res;
  int   Max;
  //
  // Sort to A[0] > B[0]. if A[0] == B[0], sort to B[1] > A[1].
  // After sorting, we know the next point must fit the soring result.
  // A[0] >= B[0] if A[0] == B[0], sort to B[1] > A[1].
  // Check every pointer to see if it can find how many pointers fit the requirement.
  //
  qsort(points, pointsSize, sizeof(int *), cmp2);
  Res = 0;
  for (int i = 0; i < pointsSize - 1; i++) {
    Max = -1;
    for (int j = i + 1; j < pointsSize; j++) {
      if (points[j][1] <= points[i][1] && points[j][1] > Max) {
        Res++;
        Max = points[j][1];
      }
    }
  }
  return Res;

}
int
main (
  void
  )
{
  int  Result;
  int  nums1[3][2] = {{1,1},{2,2},{3,3}};
  int  nums2[3][2] = {{6,2},{4,4},{2,6}};
  int  nums3[3][2] = {{3,1},{1,3},{1,1}};
  int  **nums;
  int  Row;
  int  Col;
  //
  // Example 1:
  //
  // Input: points = [[1,1],[2,2],[3,3]]
  //
  // Output: 0
  //
  // Explanation:
  //
  //
  //
  // There is no way to choose A and B so A is on the upper left side of B.
  //
  // Example 2:
  //
  // Input: points = [[6,2],[4,4],[2,6]]
  //
  // Output: 2
  //
  // Explanation:
  //
  //
  //
  // The left one is the pair (points[1], points[0]), where points[1] is on the upper left side of points[0] and the rectangle is empty.
  // The middle one is the pair (points[2], points[1]), same as the left one it is a valid pair.
  // The right one is the pair (points[2], points[0]), where points[2] is on the upper left side of points[0], but points[1] is inside the rectangle so it's not a valid pair.
  // Example 3:
  //
  // Input: points = [[3,1],[1,3],[1,1]]
  //
  // Output: 2
  //
  // Explanation:
  //
  //
  //
  // The left one is the pair (points[2], points[0]), where points[2] is on the upper left side of points[0] and there are no other points on the line they form. Note that it is a valid state when the two points form a line.
  // The middle one is the pair (points[1], points[2]), it is a valid pair same as the left one.
  // The right one is the pair (points[1], points[0]), it is not a valid pair as points[2] is on the border of the rectangle.
  //

  printf ("\n\n");

  Row = 3;
  Col = 2;
  nums = malloc (Row * sizeof (int *));
  for (int i = 0; i < Row; i++) {
    nums[i] = malloc (Col * sizeof (int));
    memcpy (nums[i], nums1[i], Col * sizeof (int));
  }

  Result = numberOfPairs (nums, Row, &Col);
  if (Result  == 0) {
    printf ("The test reuslt is passed and the result is %d\n", Result);

  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 0, Result);
  }

  Row = 3;
  Col = 2;
  nums = malloc (Row * sizeof (int *));
  for (int i = 0; i < Row; i++) {
    nums[i] = malloc (Col * sizeof (int));
    memcpy (nums[i], nums2[i], Col * sizeof (int));
  }

  Result = numberOfPairs (nums, Row, &Col);
  if (Result  == 2) {
    printf ("The test reuslt is passed and the result is %d\n", Result);

  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 2, Result);
  }

  Row = 3;
  Col = 2;
  nums = malloc (Row * sizeof (int *));
  for (int i = 0; i < Row; i++) {
    nums[i] = malloc (Col * sizeof (int));
    memcpy (nums[i], nums3[i], Col * sizeof (int));
  }

  Result = numberOfPairs (nums, Row, &Col);
  if (Result  == 2) {
    printf ("The test reuslt is passed and the result is %d\n", Result);

  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 2, Result);
  }
  return 0;
}