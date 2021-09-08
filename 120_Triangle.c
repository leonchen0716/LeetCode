#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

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

#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))
//
// Given a triangle array, return the minimum path sum from top to bottom.
//
// For each step, you may move to an adjacent number of the row below. More formally, if
// you are on index i on the current row, you may move to either index i or index i + 1 on
// the next row.
//
//
// Input: triangle = [[2],[3,4],[6,5,7],[4,1,8,3]]
// Output: 11
// Explanation: The triangle looks like:
//    2
//   3 4
//  6 5 7
// 4 1 8 3
// The minimum path sum from top to bottom is 2 + 3 + 5 + 1 = 11 (underlined above).
//

int minimumTotal(int** triangle, int triangleSize, int* triangleColSize){
  int     *Buffer;
  int     Col;
  int     Row;
  int     Result;

  Buffer = (void *)malloc (triangleSize * sizeof(int));
  for (Col = 0; Col < triangleSize; Col++) {
    Buffer[Col] = triangle[triangleSize - 1][Col];
  }

  for (Row = triangleSize - 2; Row >= 0; Row--) {
    for (Col = 0; Col <= Row; Col++) {
      Buffer[Col] = triangle[Row][Col] + MIN (Buffer[Col], Buffer[Col + 1]);
    }
  }
  Result = Buffer[0];
  free (Buffer);
  return Result;
}
int
main (
  void
  )
{

  int Array[4][4] = {{2,0,0,0}, {3,4,0,0}, {6,5,7,0}, {4,1,8,3}};
  int triangleColSize[4] = {1, 2, 3, 4};
  int Array2[1][1] = {{-10}};
  int triangleColSize2[1] = {1};
  int Index;
  int **Triangle;

  Triangle = (int **)malloc (4 * sizeof(int *));
  for (Index = 0; Index < 4; Index++) {
    Triangle[Index] = (int *)malloc ((Index + 1) * sizeof(int *));
    memcpy (Triangle[Index], Array[Index], sizeof(int) * (Index + 1));
  }

  PrintDoulbePointer (Triangle, 4, triangleColSize);

  printf ("The minimum total of the triangle is %d\n", minimumTotal (Triangle, 4, triangleColSize));

  Triangle = (int **)malloc (1 * sizeof(int *));
  for (Index = 0; Index < 1; Index++) {
    Triangle[Index] = (int *)malloc ((Index + 1) * sizeof(int *));
    memcpy (Triangle[Index], Array2[Index], sizeof(int) * (Index + 1));
  }

  PrintDoulbePointer (Triangle, 1, triangleColSize2);

  printf ("The minimum total of the triangle is %d\n", minimumTotal (Triangle, 1, triangleColSize2));
}