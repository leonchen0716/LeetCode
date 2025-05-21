#include <stdio.h>
#include <stdLib.h>
#include <stdbool.h>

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

//
//Given an m x n integer matrix matrix, if an element is 0,
// set its entire row and column to 0's, and return the matrix.
//
//You must do it in place.
//
// ex:
//
//  1  1  1          1  0  1
//  1  0  1     ->   0  0  0
//  1  1  1          1  0  1
//

void ZeroRow (int** matrix, int matrixColSize, int Row) {
  int Col;

  for (Col = 0; Col < matrixColSize; Col++) {
    matrix[Row][Col] = 0;
  }
}


void ZeroCol (int** matrix, int matrixSize, int Col) {
  int Row;

  for (Row = 0; Row < matrixSize; Row++) {
    matrix[Row][Col] = 0;
  }
}

//
//Given an m x n integer matrix matrix, if an element is 0,
// set its entire row and column to 0's, and return the matrix.
//
//You must do it in place.
//
// ex:
//
//  1  1  1          1  0  1
//  1  0  1     ->   0  0  0
//  1  1  1          1  0  1
//
// Runtime  0      ms   Beats  100.00%
// Memory   16.40  MB   Beats  59.88%
//
void setZeroes(int** matrix, int matrixSize, int* matrixColSize){
  bool    ZeroFirstRow;
  bool    ZeroFirstCol;
  int     Col;
  int     Row;

  ZeroFirstRow = false;
  ZeroFirstCol = false;

  //
  // Set which row and which col need zeroed first.
  //
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < *matrixColSize; Col++) {
      if (matrix[Row][Col] != 0) {
        continue;
      }
      if (Row == 0) {
        ZeroFirstRow = true;
      } else {
        matrix[Row][0] = 0;
      }
      if (Col == 0) {
        ZeroFirstCol = true;
      } else {
        matrix[0][Col] = 0;
      }
    }
  }
  //
  // Zero by row and col
  //
  for (Col = 1; Col < *matrixColSize; Col++) {
    if (matrix[0][Col] == 0) {
      ZeroCol (matrix, matrixSize, Col);
    }
  }

  for (Row = 1; Row < matrixSize; Row++) {
    if (matrix[Row][0] == 0) {
      ZeroRow (matrix, *matrixColSize, Row);
    }
  }
  //
  // zero frist row / first col if need.
  //
  if (ZeroFirstRow) {
    ZeroRow (matrix, *matrixColSize, 0);
  }
  if (ZeroFirstCol) {
    ZeroCol (matrix, matrixSize, 0);
  }
}

int  CompareData (int **Maxtrix1, int **Maxtrix2, int Row, int Col) {
  int  CurCol;
  int  CurRow;

  for (CurRow = 0; CurRow < Row; CurRow++) {
    for (CurCol = 0; CurCol < Col; CurCol++) {
      if (Maxtrix1[CurRow][CurCol] != Maxtrix2[CurRow][CurCol]) {
        return Maxtrix1[CurRow][CurCol] - Maxtrix2[CurRow][CurCol];
      }
    }
  }

  return 0;
}

void
main (
  void
  )
{
  int  MatrixTemp[3][3] = {{1,1,1},{1,0,1},{1,1,1}};
  int  MatrixResArray[3][3] = {{1,0,1},{0,0,0},{1,0,1}};
  int  **Matrix;
  int  **MatrixRes;
  int  Matrix2Temp[3][4] = {{0,1,2,0},{3,4,5,2},{1,3,1,5}};
  int  Matrix2ResArray[3][4] = {{0,0,0,0},{0,4,5,0},{0,3,1,0}};
  int  **Matrix2;
  int  **Matrix2Res;
  int  Index;
  int Col;
  int Row;
  int  matrixColSize;

  //
  //Example 1:
  //
  //
  //Input: matrix = [[1,1,1],[1,0,1],[1,1,1]]
  //Output: [[1,0,1],[0,0,0],[1,0,1]]
  //Example 2:
  //
  //
  //Input: matrix = [[0,1,2,0],[3,4,5,2],[1,3,1,5]]
  //Output: [[0,0,0,0],[0,4,5,0],[0,3,1,0]]
  //

  Matrix    = (int **)calloc (3,  sizeof (int *));
  MatrixRes = (int **)calloc (3,  sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Matrix[Index] = (int *)calloc (3, sizeof (int));
    memcpy (Matrix[Index], MatrixTemp[Index], 3 * sizeof (int));
    MatrixRes[Index] = (int *)calloc (3, sizeof (int));
    memcpy (MatrixRes[Index], MatrixResArray[Index], 3 * sizeof (int));
  }

  matrixColSize = 3;
  setZeroes (Matrix, 3, &matrixColSize);
  if (CompareData (Matrix, MatrixRes, 3, 3) == 0) {
    printf ("The final data is and the result is passed:\n");
    PrintTwoDimensionalArray (Matrix, 3, 3);
  } else {
    printf ("The expected data is :\n");
    PrintTwoDimensionalArray (MatrixRes, 3, 3);
    printf ("But the result is:\n");
    PrintTwoDimensionalArray (Matrix, 3, 3);
    printf ("The test result is failed\n");
  }


  Matrix2    = (int **)calloc (3,  sizeof (int *));
  Matrix2Res = (int **)calloc (3,  sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Matrix2[Index] = (int *)calloc (4, sizeof (int));
    memcpy (Matrix2[Index], Matrix2Temp[Index], 4 * sizeof (int));
    Matrix2Res[Index] = (int *)calloc (4, sizeof (int));
    memcpy (Matrix2Res[Index], Matrix2ResArray[Index], 4 * sizeof (int));
  }
  matrixColSize = 4;
  setZeroes (Matrix2, 3, &matrixColSize);
  if (CompareData (Matrix2, Matrix2Res, 3, 4) == 0) {
    printf ("The final data is and the result is passed:\n");
    PrintTwoDimensionalArray (Matrix2Res, 3, 4);
  } else {
    printf ("The expected data is :\n");
    PrintTwoDimensionalArray (Matrix2Res, 3, 4);
    printf ("But the result is:\n");
    PrintTwoDimensionalArray (Matrix2, 3, 4);
    printf ("The test result is failed\n");
  }


//
//  PrintTwoDimensionalArray (Matrix, 3, 3);
//
//
//  setZeroes (Matrix, 3, &matrixColSize);
//
//  PrintTwoDimensionalArray (Matrix, 3, 3);



//  Matrix2 = (int **)calloc (3,  sizeof (int *));
//  for (Index = 0; Index < 3; Index++) {
//    Matrix2[Index] = (int *)calloc (4, sizeof (int));
//    memcpy (Matrix2[Index], Matrix2Temp[Index], 4 * sizeof (int));
//  }
//
//
//  PrintTwoDimensionalArray (Matrix2, 3, 4);
//
//  matrixColSize = 4;
//  setZeroes (Matrix2, 3, &matrixColSize);
//
//  PrintTwoDimensionalArray (Matrix2, 3, 4);

}