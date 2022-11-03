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

typedef struct {
  int  Row;
  int  Col;
} INFO;

//
// An image is represented by an m x n integer grid image where image[i][j] represents the pixel value of the image.
//
// You are also given three integers sr, sc, and newColor. You should perform a flood fill on the image starting
// from the pixel image[sr][sc].
//
// To perform a flood fill, consider the starting pixel, plus any pixels connected 4-directionally to the starting
// pixel of the same color as the starting pixel, plus any pixels connected 4-directionally to those pixels
// (also with the same color), and so on. Replace the color of all of the aforementioned pixels with newColor.
//
// Return the modified image after performing the flood fill.
//
/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
//
// Runtime: 34 ms
// Memory Usage: 8.2 MB
//
int** floodFill(int** image, int imageSize, int* imageColSize, int sr, int sc, int newColor, int* returnSize, int** returnColumnSizes){
  INFO  *Queue;
  int  Start;
  int  End;
  int  Index;
  int  Directions[4][2] = {{1, 0}, {0, 1}, {-1, 0}, {0, -1}};
  int  Row;
  int  Col;
  int  OrgCol;


  *returnSize = imageSize;
  *returnColumnSizes = malloc (imageSize * sizeof (int));
  for (Index = 0; Index < imageSize; Index++) {
    (*returnColumnSizes)[Index] = imageColSize[0];
  }

  Start = 0;
  End = 0;
  OrgCol = image[sr][sc];
  if (newColor == OrgCol) {
    return image;
  }
 Queue = malloc (imageSize * imageColSize[0] * sizeof (INFO));
  image[sr][sc] = newColor;
  Queue[End].Row = sr;
  Queue[End].Col = sc;
  End++;
  while (Start < End) {
    for (Index = 0; Index < 4; Index++) {
      Row = Queue[Start].Row + Directions[Index][0] ;
      Col = Queue[Start].Col + Directions[Index][1];
      if (Row < 0 || Row >= imageSize || Col < 0 || Col >= imageColSize[0]) {
        continue;
      }
      if (image[Row][Col] != OrgCol) {
        continue;
      }
      image[Row][Col] = newColor;
      Queue[End].Row = Row;
      Queue[End].Col = Col;
      End++;
    }
    Start++;
  }

  free (Queue);
  return image;
}
//
// Example 1:
//
//
// Input: image = [[1,1,1],[1,1,0],[1,0,1]], sr = 1, sc = 1, newColor = 2
// Output: [[2,2,2],[2,2,0],[2,0,1]]
// Explanation: From the center of the image with position (sr, sc) = (1, 1) (i.e., the red pixel), all pixels connected by a path of the same color as the starting pixel (i.e., the blue pixels) are colored with the new color.
// Note the bottom corner is not colored 2, because it is not 4-directionally connected to the starting pixel.
// Example 2:
//
// Input: image = [[0,0,0],[0,0,0]], sr = 0, sc = 0, newColor = 2
// Output: [[2,2,2],[2,2,2]]
//
void
main (
  void
  )
{
  int Matrix1Temp[3][3] = {{1,1,1}, {1,1,0}, {1,0,1}};
  int **Matrix1;
  int Matrix2Temp[2][3] = {{0,0,0},{0,0,0}};
  int **Matrix2;
  int Matrix3Temp[2][3] = {{0,0,0},{0,1,1}};
  int **Matrix3;
  int Index;
  int Col;
  int RetSize;
  int *RetColSize;

  Matrix1 = (int **)malloc (3 * sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Matrix1[Index] = (int *)malloc (3 * sizeof (int));
    memcpy (Matrix1[Index], Matrix1Temp[Index], sizeof (int) * 3);
  }

  PrintTwoDimensionalArray (Matrix1, 3, 3);
  Col = 3;
  Matrix1 = floodFill (Matrix1, 3, &Col, 1, 1, 2, &RetSize, &RetColSize);
  PrintTwoDimensionalArray (Matrix1, 3, 3);

  Matrix2 = (int **)malloc (2 * sizeof (int *));
  for (Index = 0; Index < 2; Index++) {
    Matrix2[Index] = (int *)malloc (3 * sizeof (int));
    memcpy (Matrix2[Index], Matrix2Temp[Index], sizeof (int) * 3);
  }
  PrintTwoDimensionalArray (Matrix2, 2, 3);
  Col = 3;
  Matrix2 = floodFill (Matrix2, 2, &Col, 0, 0, 2, &RetSize, &RetColSize);
  PrintTwoDimensionalArray (Matrix2, 2, 3);

  Matrix3 = (int **)malloc (2 * sizeof (int *));
  for (Index = 0; Index < 2; Index++) {
    Matrix3[Index] = (int *)malloc (3 * sizeof (int));
    memcpy (Matrix3[Index], Matrix3Temp[Index], sizeof (int) * 3);
  }
  PrintTwoDimensionalArray (Matrix3, 2, 3);
  Col = 3;
  Matrix2 = floodFill (Matrix3, 2, &Col, 1, 1, 1, &RetSize, &RetColSize);
  PrintTwoDimensionalArray (Matrix3, 2, 3);
}


