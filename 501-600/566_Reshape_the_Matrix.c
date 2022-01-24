#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
// Runtime: 43 ms
// Memory Usage: 10.2 MB
int** matrixReshape(int** mat, int matSize, int* matColSize, int r, int c, int* returnSize, int** returnColumnSizes){
  int  **Ret;
  int  Row;
  int  Col;
  int  Total;

  if (matSize * matColSize[0] != r * c) {
    *returnSize = matSize;
    *returnColumnSizes = malloc (matSize * sizeof (int));
    memcpy (*returnColumnSizes, matColSize, matSize * sizeof (int));
    return mat;
  }
  *returnSize = r;
  Ret = malloc (r * sizeof (int *));
  *returnColumnSizes = malloc (r * sizeof (int));
  for (Row = 0; Row < r; Row++) {
    (*returnColumnSizes)[Row] = c;
    Ret[Row] = malloc (c * sizeof (int));
  }
  for (Row = 0; Row < matSize; Row++) {
    for (Col = 0; Col < matColSize[0]; Col++) {
      Total = Row * matColSize[0] + Col;
      Ret[Total / c][Total % c] = mat[Row][Col];
    }
  }
  return Ret;
}

PrintDoulbePointer (int ** matrix, int matrixSize, int *returnColumnSizes) {

  int Row;
  int Col;

  printf ("The matrixSize is %d \n", matrixSize);
  for (Row = 0; Row < matrixSize; Row++) {
    printf ("(%03d). ", Row + 1);
    for (Col = 0; Col < returnColumnSizes[Row]; Col++) {
       printf ("  %3d", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");

}

//
// Example 1:
//
//
// Input: mat = [[1,2],[3,4]], r = 1, c = 4
// Output: [[1,2,3,4]]
// Example 2:
//
//
// Input: mat = [[1,2],[3,4]], r = 2, c = 4
// Output: [[1,2],[3,4]]
//
void
main (
  void
  )
{
  int  Matrix1Temp[2][2] = {{1, 2}, {3, 4}};
  int  **Matrix1;
  int  Matrix2Temp[4][1] = {{1}, {2}, {3}, {4}};
  int  **Matrix2;
  int  Index;
  int  Col[2] = {2, 2};
  int  Col2[4] = {1, 1, 1, 1};
  int  **Ret;
  int  RetSize;
  int  *RetColSize;

//  Matrix1 = (int **)malloc (2 * sizeof (int *));
//  for (Index = 0; Index < 2; Index++) {
//    Matrix1[Index] = (int *)malloc (2 * sizeof (int));
//    memcpy (Matrix1[Index], Matrix1Temp[Index], sizeof (int) * 2);
//  }
//  PrintDoulbePointer (Matrix1, 2, Col);
//  Ret = matrixReshape (Matrix1, 2, Col, 1, 4, &RetSize, &RetColSize);
//  PrintDoulbePointer (Ret, RetSize, RetColSize);
//  Ret = matrixReshape (Matrix1, 2, Col, 4, 1, &RetSize, &RetColSize);
//  PrintDoulbePointer (Ret, RetSize, RetColSize);

  Matrix2 = (int **)malloc (4 * sizeof (int *));
  for (Index = 0; Index < 4; Index++) {
    Matrix2[Index] = (int *)malloc (1 * sizeof (int));
    memcpy (Matrix2[Index], Matrix2Temp[Index], sizeof (int) * 1);
  }
  PrintDoulbePointer (Matrix2, 4, Col2);
  Ret = matrixReshape (Matrix2, 4, Col2, 2, 2, &RetSize, &RetColSize);
  PrintDoulbePointer (Ret, RetSize, RetColSize);
}