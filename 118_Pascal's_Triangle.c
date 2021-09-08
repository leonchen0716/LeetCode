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

/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
//
//Given an integer numRows, return the first numRows of Pascal's triangle.
//
//In Pascal's triangle, each number is the sum of the two numbers directly above it as shown:
//
//Input: numRows = 5
//Output: [[1],[1,1],[1,2,1],[1,3,3,1],[1,4,6,4,1]]
//
int** generate(int numRows, int* returnSize, int** returnColumnSizes){
  int   **ReturnBuffer;
  int   Index;
  int   Row;
  int   Col;
  int   EndofCol;

  *returnSize = numRows;
  ReturnBuffer = (int **) malloc (numRows * sizeof (int *));
  *returnColumnSizes =  (int *) malloc (numRows * sizeof (int));
  for (Index = 0; Index < numRows; Index++) {
    (*returnColumnSizes)[Index] = Index + 1;
    ReturnBuffer[Index] = malloc ((Index + 1) * sizeof (int));
  }
  ReturnBuffer[0][0] = 1;
  for (Row = 1; Row < numRows; Row++) {
    ReturnBuffer[Row][0] = 1;
    ReturnBuffer[Row][Row] = 1;
    EndofCol = (Row + 1) % 2 == 0 ? (Row + 1) / 2 : (Row + 1) / 2 + 1;
    for (Col = 1; Col <  EndofCol; Col++) {
      ReturnBuffer[Row][Col] = ReturnBuffer[Row - 1][Col - 1] + ReturnBuffer[Row - 1][Col];
      ReturnBuffer[Row][Row - Col] = ReturnBuffer[Row][Col];
    }
  }

  return ReturnBuffer;

}

int
main (
  void
  )
{
  int   ReturnSize;
  int   *ReturnCols;
  int   **ReturnBuffers;


  ReturnBuffers = generate (1, &ReturnSize, &ReturnCols);

  PrintDoulbePointer (ReturnBuffers, ReturnSize, ReturnCols);
}