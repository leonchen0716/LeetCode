#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

int cmp(const void *a, const void *b) {

 return (*(int **)a)[1] - (*(int **)b)[1];
}
//
// Given an array of intervals intervals where intervals[i] = [starti, endi], return the minimum
// number of intervals you need to remove to make the rest of the intervals non-overlapping.
//
// Runtime: 346 ms
// Memory Usage: 31.7 MB
//
int eraseOverlapIntervals(int** intervals, int intervalsSize, int* intervalsColSize){
  int  Count;
  int  End;
  int  Index;

  //
  // Count is the maximum numbers in the array to make them non-overlapping.
  // Total - Count is the result.
  //
  qsort(intervals, intervalsSize, sizeof(int *), cmp);

  Count = 1;
  End = intervals[0][1];

  for (Index = 1; Index < intervalsSize; Index++) {
    if (intervals[Index][0] >= End) {
      End = intervals[Index][1];
      Count++;
    }
  }
  return intervalsSize - Count;
}
//
// Example 1:
//
// Input: intervals = [[1,2],[2,3],[3,4],[1,3]]
// Output: 1
// Explanation: [1,3] can be removed and the rest of the intervals are non-overlapping.
// Example 2:
//
// Input: intervals = [[1,2],[1,2],[1,2]]
// Output: 2
// Explanation: You need to remove two [1,2] to make the rest of the intervals non-overlapping.
// Example 3:
//
// Input: intervals = [[1,2],[2,3]]
// Output: 0
// Explanation: You don't need to remove any of the intervals since they're already non-overlapping.
//
void
main (
  void
  )
{
  int Matrix1Temp[4][2] = {{1,2}, {2,3}, {3,4}, {1,3}};
  int **Matrix1;
  int Matrix2Temp[3][2] = {{1,2}, {1, 2}, {1,2}};
  int **Matrix2;
  int Matrix3Temp[2][2] = {{1,2}, {2, 3}};
  int **Matrix3;
  int Index;
  int ColSize;

  Matrix1 = (int **)malloc (4 * sizeof (int *));
  for (Index = 0; Index < 4; Index++) {
    Matrix1[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Matrix1[Index], Matrix1Temp[Index], sizeof (int) * 2);
  }
  ColSize = 2;
  printf ("eraseOverlapIntervals is %d\n", eraseOverlapIntervals (Matrix1, 4, &ColSize));

  Matrix2 = (int **)malloc (3 * sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Matrix2[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Matrix2[Index], Matrix2Temp[Index], sizeof (int) * 2);
  }
  ColSize = 2;
  printf ("eraseOverlapIntervals is %d\n", eraseOverlapIntervals (Matrix2, 3, &ColSize));

  Matrix3 = (int **)malloc (2 * sizeof (int *));
  for (Index = 0; Index < 2; Index++) {
    Matrix3[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Matrix3[Index], Matrix3Temp[Index], sizeof (int) * 2);
  }
  ColSize = 2;
  printf ("eraseOverlapIntervals is %d\n", eraseOverlapIntervals (Matrix3, 2, &ColSize));
}



