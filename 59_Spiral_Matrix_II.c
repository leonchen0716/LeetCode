#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>



/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
int** generateMatrix(int n, int* returnSize, int** returnColumnSizes){

  int **ReturnBuffer;
  int Col;
  int Row;
  int ColEnd;
  int RowEnd;
  int ColStart;
  int RowStart;
  int Index;
  int Count;
  int Total;

  ReturnBuffer = (int **)calloc (n, sizeof (int *));
  *returnColumnSizes = (int *)calloc (n, sizeof (int));
  for (Index = 0; Index < n; Index++) {
    ReturnBuffer[Index] = (int *)calloc (n, sizeof (int));
    (*returnColumnSizes)[Index] = n;
  }
  *returnSize = n;

  Count = 1;
  Total = n * n;
  RowStart = 0;
  RowEnd   = n - 1;
  ColStart = 0;
  ColEnd   = n - 1;

  while (RowEnd >= RowStart && ColEnd >= ColStart) {
    Row = RowStart;
    for (Col = ColStart; Col <= ColEnd; Col++) {
      ReturnBuffer[Row][Col] = Count++;
    }
    if (Count > Total) {
      break;
    }
    Col--;
    for (Row = Row + 1; Row <= RowEnd; Row++) {
      ReturnBuffer[Row][Col] = Count++;
    }
    if (Count > Total) {
      break;
    }
    Row--;
    for (Col = Col - 1 ; Col >= ColStart; Col--) {
      ReturnBuffer[Row][Col] = Count++;
    }
    if (Count > Total) {
      break;
    }
    Col++;
    for (Row = Row - 1 ; Row > RowStart; Row--) {
      ReturnBuffer[Row][Col] = Count++;
    }
    RowStart++;
    RowEnd--;
    ColStart++;
    ColEnd--;
  }
  return ReturnBuffer;
}


main (
  void
  )
{
  int ReturnSize;
  int *ReturnColumnSizes;
  int **ReturnBuffer;
  int Index;
  int  Col;

  ReturnBuffer = generateMatrix (3, &ReturnSize, &ReturnColumnSizes);

   for (Index = 0; Index < ReturnSize; Index++) {
     printf (" [");
     for (Col = 0; Col < ReturnColumnSizes[Index]; Col++) {
       printf ("%4d", ReturnBuffer[Index][Col]);
       if (Col != ReturnColumnSizes[Index] - 1) {
         printf (", ");
       }
     }
     printf ("] ");
   }

}