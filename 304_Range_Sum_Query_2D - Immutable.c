#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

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
  int Rows;
  int Cols;
  int **Accum;
} NumMatrix;


NumMatrix* numMatrixCreate(int** matrix, int matrixSize, int* matrixColSize) {
  NumMatrix   *obj;
  int         **Accum;
  int         Row;
  int         Col;

  Accum = (int **)malloc (matrixSize * sizeof (int *));
  for (Row = 0; Row < matrixSize; Row++) {
    Accum[Row]    = (int *)malloc (matrixColSize[0] * sizeof (int));
  }

  //
  // Build Column accumulate array.
  //
  for (Col = 0; Col < matrixColSize[0]; Col++) {
    Accum[0][Col] = matrix[0][Col];
  }
  for (Row = 1; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixColSize[0]; Col++) {
      Accum[Row][Col] = Accum[Row - 1][Col] + matrix[Row][Col];
    }
  }
  for (Row = 1; Row < matrixSize; Row++) {
    Accum[Row][0] = Accum[Row - 1][0] + matrix[Row][0];
  }
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 1; Col < matrixColSize[0]; Col++) {
      Accum[Row][Col] += Accum[Row][Col - 1];
    }
  }

  obj = (NumMatrix *)malloc (sizeof (NumMatrix));
  obj->Rows = matrixSize;
  obj->Cols = matrixColSize[0];
  obj->Accum = Accum;
  return obj;
}

//
// Original idea need a buffer to record col accumulate data. Finally, I found we need use this so
// remove it to simplify the code.
//
//
//NumMatrix* numMatrixCreate(int** matrix, int matrixSize, int* matrixColSize) {
//  NumMatrix   *obj;
//  int         **ColAccum;
//  int         **Accum;
//  int         Row;
//  int         Col;
//
//
//  ColAccum = (int **)malloc (matrixSize * sizeof (int *));
//  Accum = (int **)malloc (matrixSize * sizeof (int *));
//  for (Row = 0; Row < matrixSize; Row++) {
//    ColAccum[Row] = (int *)malloc (matrixColSize[0] * sizeof (int));
//    Accum[Row]    = (int *)malloc (matrixColSize[0] * sizeof (int));
//  }
//
//  //
//  // Build Column accumulate array.
//  //
//  for (Col = 0; Col < matrixColSize[0]; Col++) {
//    ColAccum[0][Col] = matrix[0][Col];
//  }
//  for (Row = 1; Row < matrixSize; Row++) {
//    for (Col = 0; Col < matrixColSize[0]; Col++) {
//      ColAccum[Row][Col] = ColAccum[Row - 1][Col] + matrix[Row][Col];
//    }
//  }
////  printf ("The column accumulate array is\n");
////  PrintTwoDimensionalArray (ColAccum, matrixSize, matrixColSize[0]);
//
//  //
//  // Build accumulate array by using data in Column accumulate array.
//  //
//  Accum[0][0] = matrix[0][0];
//  for (Row = 1; Row < matrixSize; Row++) {
//    Accum[Row][0] = Accum[Row - 1][0] + matrix[Row][0];
//  }
//  for (Row = 0; Row < matrixSize; Row++) {
//    for (Col = 1; Col < matrixColSize[0]; Col++) {
//      Accum[Row][Col] = Accum[Row][Col - 1] + ColAccum[Row][Col];
//    }
//  }
////  printf ("The accumulate array is\n");
////  PrintTwoDimensionalArray (Accum, matrixSize, matrixColSize[0]);
//  for (Row = 0; Row < matrixSize; Row++) {
//    free (ColAccum[Row]);
//  }
//  free (ColAccum);
//
//  obj = (NumMatrix *)malloc (sizeof (NumMatrix));
//  obj->Rows = matrixSize;
//  obj->Cols = matrixColSize[0];
//  obj->Accum = Accum;
//  return obj;
//}

int numMatrixSumRegion(NumMatrix* obj, int row1, int col1, int row2, int col2) {


  if (row1 != 0 && col1 != 0) {
    return obj->Accum[row2][col2] + obj->Accum[row1 - 1][col1 - 1] - obj->Accum[row1 - 1][col2] - obj->Accum[row2][col1 - 1];
  } else if (row1 == 0 && col1 != 0) {
    return obj->Accum[row2][col2] - obj->Accum[row2][col1 - 1];
  } else if (row1 != 0 && col1 == 0) {
    return obj->Accum[row2][col2] - obj->Accum[row1 - 1][col2];
  }
  return obj->Accum[row2][col2];
}

void numMatrixFree(NumMatrix* obj) {
  int Row;

  for (Row = 0; Row < obj->Rows; Row++) {
    free (obj->Accum[Row]);
  }
  free (obj->Accum);
  free (obj);
}

/**
 * Your NumMatrix struct will be instantiated and called as such:
 * NumMatrix* obj = numMatrixCreate(matrix, matrixSize, matrixColSize);
 * int param_1 = numMatrixSumRegion(obj, row1, col1, row2, col2);

 * numMatrixFree(obj);
*/
//
// Given a 2D matrix matrix, handle multiple queries of the following type:
//
// Calculate the sum of the elements of matrix inside the rectangle defined by its upper left corner
// (row1, col1) and lower right corner (row2, col2).
// Implement the NumMatrix class:
//
// NumMatrix(int[][] matrix) Initializes the object with the integer matrix matrix.
// int sumRegion(int row1, int col1, int row2, int col2) Returns the sum of the elements of matrix inside the
// rectangle defined by its upper left corner (row1, col1) and lower right corner (row2, col2).
//
// Input
// ["NumMatrix", "sumRegion", "sumRegion", "sumRegion"]
// [[[[3, 0, 1, 4, 2], [5, 6, 3, 2, 1], [1, 2, 0, 1, 5], [4, 1, 0, 1, 7], [1, 0, 3, 0, 5]]], [2, 1, 4, 3], [1, 1, 2, 2], [1, 2, 2, 4]]
// Output
// [null, 8, 11, 12]
//
// Explanation
// NumMatrix numMatrix = new NumMatrix([[3, 0, 1, 4, 2], [5, 6, 3, 2, 1], [1, 2, 0, 1, 5], [4, 1, 0, 1, 7], [1, 0, 3, 0, 5]]);
// numMatrix.sumRegion(2, 1, 4, 3); // return 8 (i.e sum of the red rectangle)
// numMatrix.sumRegion(1, 1, 2, 2); // return 11 (i.e sum of the green rectangle)
// numMatrix.sumRegion(1, 2, 2, 4); // return 12 (i.e sum of the blue rectangle)
//
// Runtime: 400 ms
// Memory Usage: 72.6 MB
//
int
main (
  void
  )
{
  int         Matrix1Temp[5][5] = {{3, 0, 1, 4, 2}, {5, 6, 3, 2, 1}, {1, 2, 0, 1, 5}, {4, 1, 0, 1, 7}, {1, 0, 3, 0, 5}};
  int         **Matrix1;
  int         Index;
  int         matrixColSize;
  int         matrixSize;
  NumMatrix   *Array;


  Matrix1 = (int **)malloc (5 * sizeof (int *));
  for (Index = 0; Index < 5; Index++) {
    Matrix1[Index] = (int *)malloc (5 * sizeof (int));
    memcpy (Matrix1[Index], Matrix1Temp[Index], sizeof (int) * 5);
  }
  matrixSize = 5;
  matrixColSize = 5;
//  printf ("The input array is\n");
//  PrintTwoDimensionalArray (Matrix1, 5, 5);

  Array = numMatrixCreate (Matrix1, matrixSize, &matrixColSize);
  printf ("The size is %d\n", numMatrixSumRegion(Array, 2, 1, 4, 3));
  printf ("The size is %d\n", numMatrixSumRegion(Array, 1, 1, 2, 2));
  printf ("The size is %d\n", numMatrixSumRegion(Array, 1, 2, 2, 4));
  printf ("The size is %d\n", numMatrixSumRegion(Array, 0, 0, 4, 3));
  printf ("The size is %d\n", numMatrixSumRegion(Array, 0, 1, 4, 3));
  printf ("The size is %d\n", numMatrixSumRegion(Array, 1, 0, 4, 3));

}



