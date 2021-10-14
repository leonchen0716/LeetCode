#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#include <stdio.h>



void CombineHelper(int n, int k, int* returnSize, int Start,  int *Buffer, int UsedCount, int **ReturnBuffer){
  int  Index;


  if (UsedCount == k) {
    memcpy (ReturnBuffer[*returnSize], Buffer, k * sizeof (int));
    (*returnSize)++;
    return;
  }

  //
  // pass the start parameter to prevent from unnecessary check
  //
  for (Index = Start; Index <= n ; Index++) {
    Buffer[UsedCount] = Index;
    CombineHelper (n, k, returnSize, Index + 1, Buffer, UsedCount + 1, ReturnBuffer);
  }

}
/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
//
// Given two integers n and k, return all possible combinations of k numbers out of the range [1, n].
//
// You may return the answer in any order.
//
// ex:
// Input: n = 4, k = 2
// Output:
// [
//   [2,4],
//   [3,4],
//   [2,3],
//   [1,2],
//   [1,3],
//   [1,4],
// ]
//
int** combine(int n, int k, int* returnSize, int** returnColumnSizes){
  int             Index;
  int             TotalCount;
  int             **ReturnBuffer;
  int             *Buffer;
  int             Base;

  Base = k;
  if (n - k > k) {
    Base = n - k;
  }
  //
  // Calculate count first
  //
  TotalCount = 1;
  for (Index = Base + 1; Index <= n; Index++) {
    TotalCount *= Index;
  }
  for (Index = 2; Index <= n - Base; Index++) {
    TotalCount /= Index;
  }

  Buffer             = (int *)calloc (k, sizeof (int));
  ReturnBuffer       = (int **)calloc (TotalCount, sizeof (int *));
  *returnColumnSizes = (int *)calloc (TotalCount, sizeof (int));
  for (Index = 0; Index < TotalCount; Index++) {
    ReturnBuffer[Index] = (int *)calloc (k, sizeof (int));
    (*returnColumnSizes)[Index] = k;
  }
  *returnSize = 0;

  CombineHelper (n, k, returnSize, 1, Buffer, 0, ReturnBuffer);
  free (Buffer);

  return ReturnBuffer;
}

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

int main(void) {

  int       ReturnSize;
  int       *ReturnColSize;
  int       **ReturnBuffer;
  int       Index;
  int       Index1;


  ReturnBuffer = combine (4, 2, &ReturnSize, &ReturnColSize);
  PrintTwoDimensionalArray (ReturnBuffer, ReturnSize, ReturnColSize[0]);
}

