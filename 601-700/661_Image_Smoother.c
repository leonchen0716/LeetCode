#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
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

int GetNum (int **Image, int Row, int Col, int Rows, int Cols) {
  int CurRow;
  int CurCol;
  int Res;
  int Count;

  Res = 0;
  Count = 0;
  for (CurRow = Row - 1; CurRow <= Row + 1; CurRow++) {
    if (CurRow < 0 || CurRow  >= Rows) {
      continue;
    }
    for (CurCol = Col - 1; CurCol <= Col + 1; CurCol++) {
      if (CurCol < 0 || CurCol  >= Cols) {
        continue;
      }
      Res += Image[CurRow][CurCol];
      Count++;
    }
  }
  return Res / Count;
}

//
//An image smoother is a filter of the size 3 x 3 that can be applied to each cell of an image by
//rounding down the average of the cell and the eight surrounding cells (i.e., the average of the nine
//cells in the blue smoother). If one or more of the surrounding cells of a cell is not present, we do
//not consider it in the average (i.e., the average of the four cells in the red smoother).
//
//Given an m x n integer matrix img representing the grayscale of an image, return the image after applying
//the smoother on each cell of it.
//
int** imageSmoother(int** img, int imgSize, int* imgColSize, int* returnSize, int** returnColumnSizes){
  int  **RetBuffer;
  int  Row;
  int  Col;

  * returnSize = imgSize;
  RetBuffer = malloc (imgSize * sizeof (int*));
  *returnColumnSizes = malloc (imgSize * sizeof (int));
  for (Row = 0; Row < imgSize; Row++) {
    RetBuffer[Row] = malloc (imgColSize[Row] * sizeof (int));
    (*returnColumnSizes)[Row] = imgColSize[0];
  }

  for (Row = 0; Row < imgSize; Row++) {
    for (Col = 0; Col < imgColSize[0]; Col++) {
      RetBuffer[Row][Col] = GetNum (img, Row, Col, imgSize, imgColSize[0]);
    }
  }

  return RetBuffer;
}

//
// Example 1:
//
//
// Input: img = [[1,1,1],[1,0,1],[1,1,1]]
// Output: [[0,0,0],[0,0,0],[0,0,0]]
// Explanation:
// For the points (0,0), (0,2), (2,0), (2,2): floor(3/4) = floor(0.75) = 0
// For the points (0,1), (1,0), (1,2), (2,1): floor(5/6) = floor(0.83333333) = 0
// For the point (1,1): floor(8/9) = floor(0.88888889) = 0
// Example 2:
//
//
// Input: img = [[100,200,100],[200,50,200],[100,200,100]]
// Output: [[137,141,137],[141,138,141],[137,141,137]]
// Explanation:
// For the points (0,0), (0,2), (2,0), (2,2): floor((100+200+200+50)/4) = floor(137.5) = 137
// For the points (0,1), (1,0), (1,2), (2,1): floor((200+200+50+200+100+100)/6) = floor(141.666667) = 141
// For the point (1,1): floor((50+200+200+200+200+100+100+100+100)/9) = floor(138.888889) = 138
//
void
main (
  void
  )
{
  int Matrix1Temp[3][3] = {{1,1,1}, {1,0,1}, {1,0,1}};
  int **Matrix1;
  int Matrix2Temp[3][3] = {{100,200,100},{200,50,200},{100,200,100}};
  int **Matrix2;
  int Index;
  int Cols;
  int RetSize;
  int *RetColSize;
  int **RetBuffer;

  Matrix1 = (int **)malloc (3 * sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Matrix1[Index] = (int *)malloc (3 * sizeof (int));
    memcpy (Matrix1[Index], Matrix1Temp[Index], sizeof (int) * 3);
  }

  printf ("Before rotate, the image is :\n");
  PrintTwoDimensionalArray (Matrix1, 3, 3);
  Cols = 3;
  RetBuffer = imageSmoother (Matrix1, 3, &Cols, &RetSize, &RetColSize);
  PrintTwoDimensionalArray (RetBuffer, RetSize, RetColSize[0]);

  Matrix2 = (int **)malloc (3 * sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Matrix2[Index] = (int *)malloc (3 * sizeof (int));
    memcpy (Matrix2[Index], Matrix2Temp[Index], sizeof (int) * 3);
  }

  printf ("Before rotate, the image is :\n");
  PrintTwoDimensionalArray (Matrix2, 3, 3);
  Cols = 3;
  RetBuffer = imageSmoother (Matrix2, 3, &Cols, &RetSize, &RetColSize);
  PrintTwoDimensionalArray (RetBuffer, RetSize, RetColSize[0]);

}
