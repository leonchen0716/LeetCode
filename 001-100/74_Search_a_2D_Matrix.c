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
#if 0
//
// Write an efficient algorithm that searches for a value in an m x n matrix. This matrix has the following properties:
//
// Integers in each row are sorted from left to right.
// The first integer of each row is greater than the last integer of the previous row.
//
// ex:
//
//  1  3  5  7
//  10 11 16 20
//  23 30 34 60
//

bool searchMatrix(int** matrix, int matrixSize, int* matrixColSize, int target){
  int Start;
  int Left;
  int Right;
  int Mid;
  int Row;
  int Col;

  //
  // covert 2D array to 1D and use binary search to find target.
  //
  Left = 0;
  Right = matrixSize * *matrixColSize - 1;

  while(Left <= Right) {
    Mid = (Left + Right) / 2;
    Row = Mid / *matrixColSize;
    Col = Mid - *matrixColSize * Row;
    if(matrix[Row][Col] == target) {
      return true;
    }
    if(matrix[Row][Col] < target) {
      Left = Mid + 1;
    } else {
      Right = Mid - 1;
    }
  }
  return false;
}
#endif
//
// Write an efficient algorithm that searches for a value in an m x n matrix. This matrix has the following properties:
//
// Integers in each row are sorted from left to right.
// The first integer of each row is greater than the last integer of the previous row.
//
// ex:
//
//  1  3  5  7
//  10 11 16 20
//  23 30 34 60
//
//  Runtime
//  0
//  ms
//  Beats
//  100.00%
//  of users with C
//  Memory
//  6.96
//  MB
//  Beats
//  48.15%
//  of users with C
//
bool searchMatrix(int** matrix, int matrixSize, int* matrixColSize, int target){
  int Start;
  int Left;
  int Right;
  int Mid;
  int MidValue;

  //
  // covert 2D array to 1D and use binary search to find target.
  //
  Left = 0;
  Right = matrixSize * *matrixColSize - 1;
  while(Left <= Right) {
    Mid = (Left + Right) / 2;
    MidValue = matrix[Mid / *matrixColSize][Mid % *matrixColSize];
    if(MidValue == target) {
      return true;
    } else if (MidValue < target) {
      Left = Mid + 1;
    } else {
      Right = Mid - 1;
    }
  }
  return false;
}

void
main (
  void
  )
{
  int  MatrixTemp[1][1] = {{5}};
  int  **Matrix;
  int  Matrix2Temp[3][4] = {{1,3,5,7},{10,11,16,20},{23,30,34,60}};
  int  **Matrix2;
  int  Index;
  int Col;
  int Row;
  int  matrixColSize;

  Matrix = (int **)calloc (1,  sizeof (int *));
  for (Index = 0; Index < 1; Index++) {
    Matrix[Index] = (int *)calloc (1, sizeof (int));
    memcpy (Matrix[Index], MatrixTemp[Index], 1 * sizeof (int));
  }


  PrintTwoDimensionalArray (Matrix, 1, 1);
  matrixColSize = 1;
  printf (" Find is %s \n", searchMatrix (Matrix, 1, &matrixColSize, 5) ? "True" : "False");




  Matrix2 = (int **)calloc (3,  sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Matrix2[Index] = (int *)calloc (4, sizeof (int));
    memcpy (Matrix2[Index], Matrix2Temp[Index], 4 * sizeof (int));
  }


  PrintTwoDimensionalArray (Matrix2, 3, 4);
  matrixColSize = 4;
  printf (" Find is %s \n", searchMatrix (Matrix2, 3, &matrixColSize, 4) ? "True" : "False");


}