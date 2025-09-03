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
// You are given a 2D array points of size n x 2 representing integer coordinates of some points on a 2D-plane, where points[i] = [xi, yi].
//
// We define the right direction as positive x-axis (increasing x-coordinate) and the left direction as negative x-axis (decreasing x-coordinate). Similarly, we define the up direction as positive y-axis (increasing y-coordinate) and the down direction as negative y-axis (decreasing y-coordinate)
//
// You have to place n people, including Alice and Bob, at these points such that there is exactly one person at every point. Alice wants to be alone with Bob, so Alice will build a rectangular fence with Alice's position as the upper left corner and Bob's position as the lower right corner of the fence (Note that the fence might not enclose any area, i.e. it can be a line). If any person other than Alice and Bob is either inside the fence or on the fence, Alice will be sad.
//
// Return the number of pairs of points where you can place Alice and Bob, such that Alice does not become sad on building the fence.
//
// Note that Alice can only build a fence with Alice's position as the upper left corner, and Bob's position as the lower right corner. For example, Alice cannot build either of the fences in the picture below with four corners (1, 1), (1, 3), (3, 1), and (3, 3), because:
//
// With Alice at (3, 3) and Bob at (1, 1), Alice's position is not the upper left corner and Bob's position is not the lower right corner of the fence.
// With Alice at (1, 3) and Bob at (1, 1), Bob's position is not the lower right corner of the fence.
//
// Constraints:
//
// 2 <= n <= 1000
// points[i].length == 2
// -10^9 <= points[i][0], points[i][1] <= 10^9
// All points[i] are distinct.
//
//
// Runtime  162   ms  Beats  100.00%
// Memory   14.95 MB  Beats  -%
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
    Max = INT_MIN;
    for (int j = i + 1; j < pointsSize; j++) {
      if (points[j][1] <= points[i][1] && points[j][1] > Max) {
        Res++;
        Max = points[j][1];
        if (points[i][1] == Max) {
          break;
        }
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
  //
  // Input: points = [[1,1],[2,2],[3,3]]
  // Output: 0
  // Explanation: There is no way to place Alice and Bob such that Alice can build a fence with Alice's position as the upper left corner and Bob's position as the lower right corner. Hence we return 0.
  // Example 2:
  //
  //
  // Input: points = [[6,2],[4,4],[2,6]]
  // Output: 2
  // Explanation: There are two ways to place Alice and Bob such that Alice will not be sad:
  // - Place Alice at (4, 4) and Bob at (6, 2).
  // - Place Alice at (2, 6) and Bob at (4, 4).
  // You cannot place Alice at (2, 6) and Bob at (6, 2) because the person at (4, 4) will be inside the fence.
  // Example 3:
  //
  //
  // Input: points = [[3,1],[1,3],[1,1]]
  // Output: 2
  // Explanation: There are two ways to place Alice and Bob such that Alice will not be sad:
  // - Place Alice at (1, 1) and Bob at (3, 1).
  // - Place Alice at (1, 3) and Bob at (1, 1).
  // You cannot place Alice at (1, 3) and Bob at (3, 1) because the person at (1, 1) will be on the fence.
  // Note that it does not matter if the fence encloses any area, the first and second fences in the image are valid.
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