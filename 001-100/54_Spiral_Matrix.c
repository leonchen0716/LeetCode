#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#include <stdio.h>


/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* spiralOrder(int** matrix, int matrixSize, int* matrixColSize, int* returnSize){

  int *ReturnBuffer;
  int Col;
  int Row;
  int ColEnd;
  int RowEnd;
  int ColStart;
  int RowStart;
  int Index;

  *returnSize = 0;
  if (matrixSize == 0 || *matrixColSize == 0) {
    return NULL;
  }
  *returnSize = matrixSize * (*matrixColSize);
  ReturnBuffer = (int *) calloc (*returnSize, sizeof (int));
  RowStart = 0;
  RowEnd   = matrixSize - 1;
  ColStart = 0;
  ColEnd   = *matrixColSize - 1;
  Index    = 0;

  while (RowEnd >= RowStart && ColEnd >= ColStart) {
    Row = RowStart;
    for (Col = ColStart; Col <= ColEnd; Col++) {
      ReturnBuffer[Index++] = matrix[Row][Col];
    }
    if (Index >= *returnSize) {
      break;
    }
    Col--;
    for (Row = Row + 1; Row <= RowEnd; Row++) {
      ReturnBuffer[Index++] = matrix[Row][Col];
    }
    if (Index >= *returnSize) {
      break;
    }
    Row--;
    for (Col = Col - 1 ; Col >= ColStart; Col--) {
      ReturnBuffer[Index++] = matrix[Row][Col];
    }
    if (Index >= *returnSize) {
      break;
    }
    Col++;
    for (Row = Row - 1 ; Row > RowStart; Row--) {
      ReturnBuffer[Index++] = matrix[Row][Col];
    }
    RowStart++;
    RowEnd--;
    ColStart++;
    ColEnd--;
  }

  return ReturnBuffer;
}


//
// Using dynamic programming algorithm to record the result to improve
// performance.
//
int main(void) {
  //  Input: matrix = [[1,2,3],[4,5,6],[7,8,9]]
  //  Output: [1,2,3,6,9,8,7,4,5]

  int Matrix1Temp[3][3] = {{1, 2, 3}, {4, 5, 6}, {7,8,9}};
  int **Matrix1;
  int Matrix2Temp[3][4] = {{1,2,3,4}, {5,6,7,8}, {9,10,11,12}};
  int **Matrix2;
  int Index;
  int ReturnSize;
  int colSize;
  int *ReturnBuffer;

  Matrix1 = (int **)malloc (3 * sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Matrix1[Index] = (int *)malloc (3 * sizeof (int));
    memcpy (Matrix1[Index], Matrix1Temp[Index], sizeof (int) * 3);
  }
  colSize = 3;
  ReturnBuffer = spiralOrder (Matrix1, 3, &colSize, &ReturnSize);

  printf ("The array is .....\n");
  for (Index = 0; Index < ReturnSize; Index++) {
    printf (" %3d", ReturnBuffer[Index]);
  }

  Matrix2 = (int **)malloc (3 * sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Matrix2[Index] = (int *)malloc (3 * sizeof (int));
    memcpy (Matrix2[Index], Matrix2Temp[Index], sizeof (int) * 4);
  }
  colSize = 4;
  ReturnBuffer = spiralOrder (Matrix2, 3, &colSize, &ReturnSize);

  printf ("\nThe array is .....\n");
  for (Index = 0; Index < ReturnSize; Index++) {
    printf (" %3d", ReturnBuffer[Index]);
  }

}

