#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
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

//
// Given an m x n matrix mat, return an array of all the elements of the array in a diagonal order.
//
// Runtime: 68 ms
// Memory Usage: 14.6 MB
//
int* findDiagonalOrder(int** mat, int matSize, int* matColSize, int* returnSize){
  int  Size;
  int  *Ret;
  int  Index;
  int  Row;
  int  Col;

  Size        = matSize * *matColSize;
  *returnSize = Size;
  Ret = malloc (Size * sizeof (int));

  Row = 0;
  Col = 0;
  for (Index = 0; Index < Size; Index++) {
    Ret[Index] = mat[Row][Col];
    if ((Row + Col) % 2 == 0)  {
      if (Col == matColSize[0] - 1) {
        Row++;
      } else if (Row == 0) {
        Col++;
      } else {
        Row--;
        Col++;
      }
    } else {
      if (Row == matSize - 1) {
        Col++;
      } else if (Col == 0) {
        Row++;
      } else {
        Row++;
        Col--;
      }
    }
  }
  return Ret;

}

//
// Example 1:
// Input: mat = [[1,2,3],[4,5,6],[7,8,9]]
// Output: [1,2,4,7,5,3,6,8,9]
// Example 2:
//
// Input: mat = [[1,2],[3,4]]
// Output: [1,2,3,4]
//
void
main (
  void
  )
{
  int Matrix1Temp[3][3] = {{1, 2, 3}, {4, 5, 6}, {7,8,9}};
  int **Matrix1;
  int Matrix2Temp[4][4] = {{1,2},{3,4}};
  int **Matrix2;
  int ReturnSize;
  int *ReturnBuffer;
  int ColSize;
  int Index;

  Matrix1 = (int **)malloc (3 * sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Matrix1[Index] = (int *)malloc (3 * sizeof (int));
    memcpy (Matrix1[Index], Matrix1Temp[Index], sizeof (int) * 3);
  }
  ColSize = 3;
  ReturnBuffer = findDiagonalOrder (Matrix1, 3, &ColSize, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);

  Matrix2 = (int **)malloc (2 * sizeof (int *));
  for (Index = 0; Index < 2; Index++) {
    Matrix2[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Matrix2[Index], Matrix2Temp[Index], sizeof (int) * 2);
  }
  ColSize = 2;
  ReturnBuffer = findDiagonalOrder (Matrix2, 2, &ColSize, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);

}



