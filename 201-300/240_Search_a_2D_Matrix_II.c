#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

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
// Write an efficient algorithm that searches for a target value in an m x n integer matrix. The matrix has the following properties:
//
// Integers in each row are sorted in ascending from left to right.
// Integers in each column are sorted in ascending from top to bottom.
//
// Input: matrix = [[1,4,7,11,15],[2,5,8,12,19],[3,6,9,16,22],[10,13,14,17,24],[18,21,23,26,30]], target = 5
// Output: true
//
// Input: matrix = [[1,4,7,11,15],[2,5,8,12,19],[3,6,9,16,22],[10,13,14,17,24],[18,21,23,26,30]], target = 20
// Output: false
//
// Runtime: 80 ms
// Memory Usage: 9.4 MB
//
// Runtime: 52 ms
// Memory Usage: 9.1 MB
//
bool searchMatrix(int** matrix, int matrixSize, int* matrixColSize, int target){

#if 0
  int   Start;
  int   End;
  int   Mid;
  int   Row;

  //
  // Binary search is not good solution, we should find a method to use the hint of ROW and COL are both
  // ascending (We only use row is ascending and Col is ascending but don't use both of them are ascending).
  //
  // if targer is smaller than smallest or is larger than largest value, return false directly.
  //
  //
  // Runtime: 80 ms
  // Memory Usage: 9.4 MB
  //
  if (matrix[0][0] > target || matrix[matrixSize - 1][matrixColSize[0] - 1] < target) {
    return false;
  }
  //
  // Get the row which is the last row which the value in colum 0 is smaller than target.
  //
  Start = 0;
  End = matrixSize - 1;
//  printf ("Start Get lines.....\n");
  while (Start <= End) {
    Mid = (End + Start) / 2;
//    printf ("Start is %d, End is %d Mid is %d....\n", Start, End, Mid);
    if (matrix[Mid][0] < target) {
      Start = Mid + 1;
    } else if (matrix[Mid][0] > target) {
      End = Mid - 1;
    } else {
      return true;
    }
  }
//  printf ("End Get lines and end of rows is %d.....\n", End);
  //
  // Find the target from last row to 0.
  //
//  printf ("Start Get Cols.....\n");
  for (Row = End; Row >= 0; Row--) {
    if (target >  matrix[Row][matrixColSize[0] - 1]) {
//      printf ("Break the loop\n");
      break;
    }
    Start = 0;
    End = matrixColSize[0] - 1;
    while (Start <= End) {
      Mid = (End + Start) / 2;
//      printf ("Row is %d, Start is %d, End is %d Mid is %d....\n", Row, Start, End, Mid);
      if (matrix[Row][Mid] < target) {
        Start = Mid + 1;
      } else if (matrix[Row][Mid] > target) {
        End = Mid - 1;
      } else {
        return true;
      }
    }
  }
//  printf ("End Get Cols.....\n");
  return false;
#endif

  int Row;
  int Col;

  if (matrix[0][0] > target || matrix[matrixSize - 1][matrixColSize[0] - 1] < target) {
    return false;
  }

  //
  // using colum and row to close the target. the worse case is col + row time.
  // maybe similar with binary search ? NO, this method is better and only spend 52 ms.
  // Runtime: 52 ms
  // Memory Usage: 9.1 MB
  //
  Row = matrixSize - 1;
  Col = 0;
  while (Row >= 0 && Col < matrixColSize[0]) {
    if (matrix[Row][Col] > target) {
      Row--;
    } else if (matrix[Row][Col] < target) {
      Col++;
    } else {
      return true;
    }
  }
  return false;
}
#endif

#if 1
//
// Write an efficient algorithm that searches for a target value in an m x n integer matrix. The matrix has the following properties:
//
// Integers in each row are sorted in ascending from left to right.
// Integers in each column are sorted in ascending from top to bottom.
//
// Input: matrix = [[1,4,7,11,15],[2,5,8,12,19],[3,6,9,16,22],[10,13,14,17,24],[18,21,23,26,30]], target = 5
// Output: true
//
// Input: matrix = [[1,4,7,11,15],[2,5,8,12,19],[3,6,9,16,22],[10,13,14,17,24],[18,21,23,26,30]], target = 20
// Output: false
//
// Runtime: 80 ms
// Memory Usage: 9.4 MB
//
// Runtime: 52 ms
// Memory Usage: 9.1 MB
//
bool searchMatrix(int** matrix, int matrixSize, int* matrixColSize, int target){
  int     Row;
  int     Col;


  //
  // From upper-right matrix to find the value. (Row = 0, Col = matrixColSize[0] - 1)
  // Row must < matrixSize and Col must >= 0
  // If the target > Current[Row][Col], Row++.
  // If the target > Current[Row][Col], Col--
  // If the target == Current[Row][Col], return true.
  // If target is not found, return false.
  //
  Row = 0;
  Col = matrixColSize[0] - 1;
  while (Row < matrixSize && Col >= 0) {
    if (target > matrix[Row][Col]) {
      Row++;
    } else if (target < matrix[Row][Col]) {
      Col--;
    } else {
      return true;
    }
  }
  return false;
#if 0
  //
  // We can search from upper-right or lower-left to implement solution.
  // Here is the lower-left version solutoin.
  //
  Row = matrixSize - 1;
  Col = 0;
  while (Row >= 0 && Col < matrixColSize[0]) {
    if (target > matrix[Row][Col]) {
      Col++;
    } else if (target < matrix[Row][Col]) {
      Row--;
    } else {
      return true;
    }
  }
  return false;
#endif
}
#endif

int
main (
  void
  )
{

// Input: matrix = [[1,4,7,11,15],[2,5,8,12,19],[3,6,9,16,22],[10,13,14,17,24],[18,21,23,26,30]], target = 5
// Output: true
//
// Input: matrix = [[1,4,7,11,15],[2,5,8,12,19],[3,6,9,16,22],[10,13,14,17,24],[18,21,23,26,30]], target = 20
// Output: false
//
  int Matrix1Temp[5][5] = {{1,4,7,11,15}, {2,5,8,12,19}, {3,6,9,16,22}, {10,13,14,17,24}, {18,21,23,26,30}};
  int **Matrix1;
  int Index;
  int ColSize;


  Matrix1 = (int **)malloc (5 * sizeof (int *));
  for (Index = 0; Index < 5; Index++) {
    Matrix1[Index] = (int *)malloc (5 * sizeof (int));
    memcpy (Matrix1[Index], Matrix1Temp[Index], sizeof (int) * 5);
  }

  PrintTwoDimensionalArray (Matrix1, 5, 5);
  ColSize = 5;
  printf ("Try to find  5 in array? Is Found? %d\n", searchMatrix (Matrix1, 5, &ColSize, 5));
  printf ("Try to find 20 in array? Is Found? %d\n", searchMatrix (Matrix1, 5, &ColSize, 20));

}



