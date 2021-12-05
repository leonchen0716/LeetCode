#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "uthash.h"




void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}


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

typedef  struct {
//  int   Interval[2];
  int   Start;
  int   Pos;
} INTERVAL;

int cmp(const void *a, const void *b)
{

  return ((INTERVAL *)a)->Start - ((INTERVAL *)b)->Start;
}
//
// You are given an array of intervals, where intervals[i] = [starti, endi]
// and each starti is unique.
//
// The right interval for an interval i is an interval j such that startj >= endi
// and startj is minimized.
//
// Return an array of right interval indices for each interval i. If no right interval
// exists for interval i, then put -1 at index i.
//
// Runtime: 80 ms
// Memory Usage: 15.3 MB
//
int* findRightInterval(int** intervals, int intervalsSize, int* intervalsColSize, int* returnSize){
  INTERVAL    *IntervalsInfo;
  int         Index;
  int         *ReturnBuffer;
  int         Left;
  int         Right;
  int         Mid;
  bool        Found;

  //
  // 1. Using qsort to sort ascending order for start position.
  // 2. Using binary search to find the position.
  //
  IntervalsInfo = malloc (intervalsSize * sizeof (INTERVAL));
  for (Index = 0; Index < intervalsSize; Index++) {
    IntervalsInfo[Index].Start = intervals[Index][0];
//    IntervalsInfo[Index].Interval[1] = intervals[Index][1];
    IntervalsInfo[Index].Pos = Index;
  }
  qsort(IntervalsInfo, intervalsSize, sizeof(INTERVAL), cmp);

  ReturnBuffer = malloc (intervalsSize * sizeof (int));
  *returnSize = intervalsSize;
  for (Index = 0; Index < intervalsSize; Index++) {
    if (IntervalsInfo[intervalsSize - 1].Start < intervals[Index][1]) {
      ReturnBuffer[Index] = -1;
      continue;
    }
    Left = 0;
    Right = intervalsSize - 1;
    Found = false;
    while (Left < Right) {
      Mid = (Left + Right) / 2;
      if (IntervalsInfo[Mid].Start == intervals[Index][1]) {
        ReturnBuffer[Index] = IntervalsInfo[Mid].Pos;
        Found = true;
        break;
      }
      if (IntervalsInfo[Mid].Start < intervals[Index][1]) {
        Left = Mid + 1;
      } else {
        Right = Mid;
      }
    }
    if (!Found) {
      ReturnBuffer[Index] = IntervalsInfo[Left].Pos;
    }
  }
  free (IntervalsInfo);
  return ReturnBuffer;
}
//
// Example 1:
//
// Input: intervals = [[1,2]]
// Output: [-1]
// Explanation: There is only one interval in the collection, so it outputs -1.
// Example 2:
//
// Input: intervals = [[3,4],[2,3],[1,2]]
// Output: [-1,0,1]
// Explanation: There is no right interval for [3,4].
// The right interval for [2,3] is [3,4] since start0 = 3 is the smallest start that is >= end1 = 3.
// The right interval for [1,2] is [2,3] since start1 = 2 is the smallest start that is >= end2 = 2.
// Example 3:
//
// Input: intervals = [[1,4],[2,3],[3,4]]
// Output: [-1,2,-1]
// Explanation: There is no right interval for [1,4] and [3,4].
// The right interval for [2,3] is [3,4] since start2 = 3 is the smallest start that is >= end1 = 3
//
void
main (
  void
  )
{
  int Matrix1Temp[3][2] = {{3,4}, {2,3}, {1,2}};
  int **Matrix1;
  int Matrix2Temp[1][2] = {{1,2}};
  int **Matrix2;
  int Matrix3Temp[3][2] = {{1,4}, {2,3}, {3,4}};
  int **Matrix3;
  int Matrix4Temp[6][2] = {{1,12}, {2,9}, {3,10}, {13,14}, {15,16}, {16,17}};
  int **Matrix4;
  //
  // [3,3,3,4,5,-1]
  //
  int Index;
  int ColSize;
  int ReturnSize;
  int *ReturnBuffer;

  Matrix1 = (int **)malloc (3 * sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Matrix1[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Matrix1[Index], Matrix1Temp[Index], sizeof (int) * 2);
  }
  ColSize = 2;
  ReturnBuffer = findRightInterval (Matrix1, 3, &ColSize, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);

  Matrix2 = (int **)malloc (1 * sizeof (int *));
  for (Index = 0; Index < 1; Index++) {
    Matrix2[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Matrix2[Index], Matrix2Temp[Index], sizeof (int) * 2);
  }
  ColSize = 2;
  ReturnBuffer = findRightInterval (Matrix2, 1, &ColSize, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);

  Matrix3 = (int **)malloc (3 * sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Matrix3[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Matrix3[Index], Matrix3Temp[Index], sizeof (int) * 2);
  }

//  PrintTwoDimensionalArray (Matrix3, 3, 2);
  ColSize = 2;
  ReturnBuffer = findRightInterval (Matrix3, 3, &ColSize, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);

  Matrix4 = (int **)malloc (6 * sizeof (int *));
  for (Index = 0; Index < 6; Index++) {
    Matrix4[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Matrix4[Index], Matrix4Temp[Index], sizeof (int) * 2);
  }

  //
  // [3,3,3,4,5,-1]
  //
//  PrintTwoDimensionalArray (Matrix3, 3, 2);
  ColSize = 2;
  ReturnBuffer = findRightInterval (Matrix4, 6, &ColSize, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
}
