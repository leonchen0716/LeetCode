#include <stdio.h>
#include <stdbool.h>

#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))

PrintTwoDimensionalArray (char ** matrix, int matrixSize, int matrixColSize) {

  int Row;
  int Col;

  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixColSize; Col++) {
       printf ("  %c", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");

}


int largestRectangleArea(int* heights, int heightsSize){

  int MaxArea;
  int *Stack;
  int Top;
  int Right;
  int Height;


  Stack = (int *)calloc (heightsSize, sizeof (int));
  Top = 0;
  MaxArea = 0;
  Right   = 0;
  while (true) {
    if (Right < heightsSize  && (Top == 0  || heights[Right] >= heights[Stack[Top - 1]])) {
      Stack[Top++] = Right;
      Right++;
    } else if (Top != 0) {
      Height = heights[Stack[--Top]];
      MaxArea = MAX (MaxArea, Height * (Top == 0 ? Right : Right - Stack[Top - 1] - 1));
    } else {
      break;
    }
  }
  free (Stack);
  return MaxArea;
}
//
//Given a rows x cols binary matrix filled with 0's and 1's, find the largest rectangle containing only 1's and return its area.
//
//Input: matrix = [["1","0","1","0","0"],["1","0","1","1","1"],["1","1","1","1","1"],["1","0","0","1","0"]]
//Output: 6
//Explanation: The maximal rectangle is shown in the above picture.
//
int maximalRectangle(char** matrix, int matrixSize, int* matrixColSize){

  int  MaxArea;
  int  ColCount;
  int  *Rows;
  int  Row;
  int  Col;

  if (matrixSize == 0 || *matrixColSize == 0) {
    return 0;
  }
  ColCount = *matrixColSize;
  Rows = (int *)calloc (ColCount,  sizeof (int));

  MaxArea = 0;
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < ColCount; Col++) {
      Rows[Col] = matrix[Row][Col] == '0' ? 0 : Rows[Col] + 1;
    }
    MaxArea = MAX (MaxArea, largestRectangleArea (Rows, ColCount));
  }
  free (Rows);
  return MaxArea;
}

main (
  void
  )
{
  char matrix[4][5] = {{'1','0','1','0','0'},{'1','0','1','1','1'},{'1','1','1','1','1'},{'1','0','0','1','0'}};
  char matrix2[1][1] = {{'0'}};

  int ReturnSize;
  int *ReturnColSizes;
  char **ReturnBuffer;
  int  Index;


    ReturnBuffer = (char **)calloc(4, sizeof (char *));
    ReturnColSizes = (int *)calloc(4, sizeof (int));
    for (Index = 0; Index < 4; Index++) {
      ReturnBuffer[Index] = (char *)calloc(5, sizeof (char));
      memcpy (ReturnBuffer[Index], matrix[Index], 5 * sizeof (char));
      ReturnColSizes[Index] = 5;
    }

    PrintTwoDimensionalArray (ReturnBuffer, 4, 5);
    printf ("The max area size is %d\n", maximalRectangle (ReturnBuffer, 4, &ReturnColSizes[0]));

    ReturnBuffer = (char **)calloc(1, sizeof (char *));
    ReturnColSizes = (int *)calloc(1, sizeof (int));
    for (Index = 0; Index < 1; Index++) {
      ReturnBuffer[Index] = (char *)calloc(1, sizeof (char));
      memcpy (ReturnBuffer[Index], matrix2[Index], 1 * sizeof (char));
      ReturnColSizes[Index] = 1;
    }
    printf ("The max area size is %d\n", maximalRectangle (ReturnBuffer, 1, &ReturnColSizes[0]));
}
