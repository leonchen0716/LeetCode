#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <limits.h>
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


typedef struct {
  int Row;
  int Col;
  int Val;
} INFO;

typedef struct {
  int Row;
  int Col;
  int Step;
} INFO2;

void
PrintArray2 (INFO *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf (" X is %d and Y is %d and value is  %3d\n", matrix[Row].Row, matrix[Row].Col, matrix[Row].Val);
  }
  printf ("\n");
}

INFO2 mQueue[2500];

int Cmp(const void *a, const void *b)
{
 return ((INFO *)a)->Val - ((INFO *)b)->Val;
}

int GetMinSteps (int Row, int Col, INFO *EndInfo, int **Forest, int Rows, int Cols, int *Record) {
  int  Start;
  int  End;
  int  Actions[4][2] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};
  int  Steps;
  int  Index;
  int  NewRow;
  int  NewCol;

  if (Row == EndInfo->Row && Col == EndInfo->Col) {
    return 0;
  }
  memset (Record, 0, Cols * Rows * sizeof (int));
  Start = 0;
  End = 0;
  mQueue[End].Row   = Row;
  mQueue[End].Col   = Col;
  mQueue[End].Step = 0;
  End++;
  Record[Row * Cols + Col] = 1;
  Steps = 0;
  while (Start < End) {
    if (mQueue[Start].Row == EndInfo->Row && mQueue[Start].Col == EndInfo->Col) {
      return mQueue[Start].Step;
    }
    for (Index = 0; Index < 4; Index++) {
      NewRow = mQueue[Start].Row + Actions[Index][0];
      NewCol = mQueue[Start].Col + Actions[Index][1];
      if (NewRow < 0 || NewRow >= Rows || NewCol < 0 || NewCol >= Cols) {
        continue;
      }
      if (Forest[NewRow][NewCol] == 0 || Record[NewRow * Cols + NewCol] == 1 ) {
        continue;
      }
      mQueue[End].Row   = NewRow;
      mQueue[End].Col   = NewCol;
      mQueue[End].Step = mQueue[Start].Step + 1;
      Record[NewRow * Cols + NewCol] = 1;
      End++;
    }
    Start++;
  }
  return -1;
}

//
// You are asked to cut off all the trees in a forest for a golf event. The forest is
// represented as an m x n matrix. In this matrix:
//
// 0 means the cell cannot be walked through.
// 1 represents an empty cell that can be walked through.
// A number greater than 1 represents a tree in a cell that can be walked through, and this number
// is the tree's height.
// In one step, you can walk in any of the four directions: north, east, south, and west. If you are
// standing in a cell with a tree, you can choose whether to cut it off.
//
// You must cut off the trees in order from shortest to tallest. When you cut off a tree, the value
// at its cell becomes 1 (an empty cell).
//
// Starting from the point (0, 0), return the minimum steps you need to walk to cut off all the trees.
// If you cannot cut off all the trees, return -1.
//
// You are guaranteed that no two trees have the same height, and there is at least one tree needs
// to be cut off.
//
// Runtime: 418 ms
// Memory Usage: 7.1 MB
//
int cutOffTree(int** forest, int forestSize, int* forestColSize){
  int       TotalSize;
  INFO      *Infos;
  int       *Records;
  int       Row;
  int       Col;
  int       Count;
  int       MinSteps;
  int       Step;
  int       Index;

  //
  // Sort according to height and then using BFS to find minstep.
  //
  //
  TotalSize = forestSize * (*forestColSize);
  Infos  = malloc (TotalSize * sizeof (INFO));
  Records = malloc (TotalSize * sizeof (int));

  Count = 0;
  for (Row = 0; Row < forestSize; Row++) {
    for (Col = 0; Col < *forestColSize; Col++) {
      Infos[Count].Row   = Row;
      Infos[Count].Col   = Col;
      Infos[Count].Val = forest[Row][Col];
      Count++;
    }
  }

  MinSteps = 0;
  qsort (Infos, TotalSize, sizeof (INFO), Cmp);
  for (Index = 0; Infos[Index].Val <= 1 && Index < TotalSize; Index++);
  if (Index == TotalSize) {
    return 0;
  }
  Step = GetMinSteps (0, 0, &Infos[Index], forest, forestSize, *forestColSize, Records);
  if (Step == -1) {
    return -1;
  }
  MinSteps += Step;
  for ( ;Index < TotalSize - 1; Index++) {
    Step = GetMinSteps (Infos[Index].Row, Infos[Index].Col, &Infos[Index + 1], forest, forestSize, *forestColSize, Records);
    if (Step == -1) {
      return -1;
    }
    MinSteps += Step;
  }
  free (Infos);
  free (Records);
  return MinSteps;
}
//
//Example 1:
//Input: forest = [[1,2,3],[0,0,4],[7,6,5]]
//Output: 6
//Explanation: Following the path above allows you to cut off the trees from shortest to tallest in 6 steps.
//
//Example 2:
//Input: forest = [[1,2,3],[0,0,0],[7,6,5]]
//Output: -1
//Explanation: The trees in the bottom row cannot be accessed as the middle row is blocked.
//
//Example 3:
//Input: forest = [[2,3,4],[0,0,5],[8,7,6]]
//Output: 6
//Explanation: You can follow the same path as Example 1 to cut off all the trees.
//Note that you can cut off the first tree at (0, 0) before making any steps.

void
main (
  void
  )
{
  int Matrix1Temp[3][3] = {{1, 2, 3}, {0,0,4}, {7,6,5}};
  int **Matrix1;
  int Matrix2Temp[3][3] = {{1,2,3},{0,0,0},{7,6,5}};
  int **Matrix2;
  int Matrix3Temp[3][3] = {{2,3,4},{0,0,5},{8,7,6}};
  int **Matrix3;
  int Matrix4Temp[2][3] = {{2,3,4},{0,0,5}};
  int **Matrix4;
  int Index;
  int ColSize;
//[[0,0,0,3528,2256,9394,3153],[8740,1758,6319,3400,4502,7475,6812],[0,0,3079,6312,0,0,0],[6828,0,0,0,0,0,8145],[6964,4631,0,0,0,4811,0],[0,0,0,0,9734,4696,4246],[3413,8887,0,4766,0,0,0],[7739,0,0,2920,0,5321,2250],[3032,0,3015,0,3269,8582,0]]
  Matrix1 = (int **)malloc (3 * sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Matrix1[Index] = (int *)malloc (3 * sizeof (int));
    memcpy (Matrix1[Index], Matrix1Temp[Index], sizeof (int) * 3);
  }
  ColSize = 3;
  printf ("cutOffTree is %d\n", cutOffTree (Matrix1, 3, &ColSize));
  Matrix2 = (int **)malloc (3 * sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Matrix2[Index] = (int *)malloc (3 * sizeof (int));
    memcpy (Matrix2[Index], Matrix2Temp[Index], sizeof (int) * 3);
  }
  ColSize = 3;
  printf ("cutOffTree is %d\n", cutOffTree (Matrix2, 3, &ColSize));

  Matrix3 = (int **)malloc (3 * sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Matrix3[Index] = (int *)malloc (3 * sizeof (int));
    memcpy (Matrix3[Index], Matrix3Temp[Index], sizeof (int) * 3);
  }
  ColSize = 3;
  printf ("cutOffTree is %d\n", cutOffTree (Matrix3, 3, &ColSize));

  Matrix4 = (int **)malloc (2 * sizeof (int *));
  for (Index = 0; Index < 2; Index++) {
    Matrix4[Index] = (int *)malloc (3 * sizeof (int));
    memcpy (Matrix4[Index], Matrix4Temp[Index], sizeof (int) * 3);
  }
  ColSize = 3;
  printf ("cutOffTree is %d\n", cutOffTree (Matrix4, 2, &ColSize));
}


