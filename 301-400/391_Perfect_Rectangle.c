#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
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


typedef struct {
  int            Id[2];
  UT_hash_handle hh;
} HASH_DATA;

HASH_DATA    *t;

HASH_DATA *FindValue (int Value1, int Value2) {
    HASH_DATA     *Data;
    int           Id[2];

    Id[0] = Value1;
    Id[1] = Value2;
    HASH_FIND(hh, t, Id, 8, Data);
    return Data;
}


void AddValue (int Value1, int Value2) {

  if(FindValue(Value1, Value2) == NULL){
     HASH_DATA *Data = (HASH_DATA *)malloc (sizeof(HASH_DATA));
     Data->Id[0] = Value1;
     Data->Id[1] = Value2;
     HASH_ADD(hh, t, Id, 8, Data);
  }
}

void DeleteData (HASH_DATA *Data) {
  HASH_DEL(t, Data);
}

//
// Given an array rectangles where rectangles[i] = [xi, yi, ai, bi] represents
// an axis-aligned rectangle. The bottom-left point of the rectangle is (xi, yi)
// and the top-right point of it is (ai, bi).
//
// Return true if all the rectangles together form an exact cover of a rectangular region.
//
// Runtime: 80 ms
// Memory Usage: 20.9 MB
//
bool isRectangleCover(int** rectangles, int rectanglesSize, int* rectanglesColSize){
  int       MinX;
  int       MinY;
  int       MaxX;
  int       MaxY;
  long long Area;
  int       Index;
  HASH_DATA *Data;

  //
  // 1. the large rectangle area should be equal to the sum of small rectangles
  // 2. count of all the points should be even, and that of all the four corner points should be one
  // using uthash to implement the solution.
  //
  // Refer to https://leetcode.com/problems/perfect-rectangle/discuss/87181/Really-Easy-Understanding-Solution(O(n)-Java)
  //     and  https://leetcode.com/problems/perfect-rectangle/discuss/87180/O(n)-solution-by-counting-corners-with-detailed-explaination
  //
  t    = NULL;
  MinX = INT_MAX;
  MinY = INT_MAX;
  MaxX = INT_MIN;
  MaxY = INT_MIN;
  Area = 0;
  for (Index = 0; Index <  rectanglesSize; Index++) {
    //
    // Using long long to prevent from overflow.
    //
    Area += (long long)(rectangles[Index][3] - rectangles[Index][1]) * (long long)(rectangles[Index][2] - rectangles[Index][0]);
    if (MinX > rectangles[Index][0]) {
      MinX = rectangles[Index][0];
    }
    if (MaxX < rectangles[Index][2]) {
      MaxX = rectangles[Index][2];
    }
    if (MinY > rectangles[Index][1]) {
      MinY = rectangles[Index][1];
    }
    if (MaxY < rectangles[Index][3]) {
      MaxY = rectangles[Index][3];
    }

    Data = FindValue (rectangles[Index][0], rectangles[Index][3]);
    if (Data != NULL) {
      DeleteData (Data);
    } else {
      AddValue (rectangles[Index][0], rectangles[Index][3]);
    }
    Data = FindValue (rectangles[Index][0], rectangles[Index][1]);
    if (Data != NULL) {
      DeleteData (Data);
    } else {
      AddValue (rectangles[Index][0], rectangles[Index][1]);
    }
    Data = FindValue (rectangles[Index][2], rectangles[Index][3]);
    if (Data != NULL) {
      DeleteData (Data);
    } else {
      AddValue (rectangles[Index][2], rectangles[Index][3]);
    }
    Data = FindValue (rectangles[Index][2], rectangles[Index][1]);
    if (Data != NULL) {
      DeleteData (Data);
    } else {
      AddValue (rectangles[Index][2], rectangles[Index][1]);
    }
  }
  if (FindValue (MinX, MinY) == NULL || FindValue (MinX, MaxY) == NULL ||
      FindValue (MaxX, MinY) == NULL || FindValue (MaxX, MaxY) == NULL) {
    return false;
  }
  if (HASH_COUNT(t) != 4) {
    return false;
  }
  return Area == (long long)(MaxY - MinY) * (long long)(MaxX - MinX);
}

int
main (
  void
  )
{
  int Matrix1Temp[5][4] = {{1,1,3,3},{3,1,4,2},{3,2,4,4},{1,3,2,4},{2,3,3,4}};
  int **Matrix1;
  int Matrix2Temp[4][4] = {{1,1,2,3},{1,3,2,4},{3,1,4,2},{3,2,4,4}};
  int **Matrix2;
  int Matrix3Temp[4][4] = {{1,1,3,3},{3,1,4,2},{1,3,2,4},{3,2,4,4}};
  int **Matrix3;
  int Matrix4Temp[4][4] = {{1,1,3,3},{3,1,4,2},{1,3,2,4},{2,2,4,4}};
  int **Matrix4;
  int Index;
  int ColSize;

  Matrix1 = (int **)malloc (5 * sizeof (int *));
  for (Index = 0; Index < 5; Index++) {
    Matrix1[Index] = (int *)malloc (4 * sizeof (int));
    memcpy (Matrix1[Index], Matrix1Temp[Index], sizeof (int) * 4);
  }
  ColSize = 4;
  printf ("isRectangleCover %d\n", isRectangleCover (Matrix1, 5, &ColSize));

  Matrix2 = (int **)malloc (4 * sizeof (int *));
  for (Index = 0; Index < 4; Index++) {
    Matrix2[Index] = (int *)malloc (4 * sizeof (int));
    memcpy (Matrix2[Index], Matrix2Temp[Index], sizeof (int) * 4);
  }
  ColSize = 4;
  printf ("isRectangleCover %d\n", isRectangleCover (Matrix2, 4, &ColSize));

  Matrix3 = (int **)malloc (4 * sizeof (int *));
  for (Index = 0; Index < 4; Index++) {
    Matrix3[Index] = (int *)malloc (4 * sizeof (int));
    memcpy (Matrix3[Index], Matrix3Temp[Index], sizeof (int) * 4);
  }
  ColSize = 4;
  printf ("isRectangleCover %d\n", isRectangleCover (Matrix3, 4, &ColSize));

  Matrix4 = (int **)malloc (4 * sizeof (int *));
  for (Index = 0; Index < 4; Index++) {
    Matrix4[Index] = (int *)malloc (4 * sizeof (int));
    memcpy (Matrix4[Index], Matrix4Temp[Index], sizeof (int) * 4);
  }
  ColSize = 4;
  printf ("isRectangleCover %d\n", isRectangleCover (Matrix4, 4, &ColSize));
  return 0;
}