#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

#if 0
int   mCount;
int   **mBuffer;
int   mBufferCount;
int   mRecord[9];
int   mUsedCount;

void UpdateBuffer (int k, int n, int Start) {
  int  Index;

  if (k == 0) {
    if (n == 0) {
      memcpy (mBuffer[mBufferCount++], mRecord, mUsedCount * sizeof (int));
    }
    return;
  }
  if (n < Start) {
    return;
  }
  for (Index = Start; Index <= 9; Index++) {
    mRecord[mUsedCount++] = Index;
    UpdateBuffer (k - 1, n - Index, Index + 1);
    mUsedCount--;
  }
}

void GetCount (int k, int n, int Start) {
  int  Index;



  if (k == 0) {
    if (n == 0) {
      mCount++;
    }
    return;
  }
  if (n < Start) {
    return;
  }

  for (Index = Start; Index <= 9; Index++) {
    GetCount (k - 1, n - Index, Index + 1);
  }
}

//
// Find all valid combinations of k numbers that sum up to n such that the following conditions are true:
//
// Only numbers 1 through 9 are used.
// Each number is used at most once.
// Return a list of all possible valid combinations. The list must not contain the same combination twice,
// and the combinations may be returned in any order.
//
// Runtime: 0 ms
// Memory Usage: 5.6 MB
//
int** combinationSum3(int k, int n, int* returnSize, int** returnColumnSizes){

  int  Index;

  //
  // The idea is get the count to allocate memory first.
  // And call similar function again to fill the buffer.
  // In the recursion process, it will be return if n < start to
  // reduce unnecessray prasing.
  //
  mCount = 0;
  GetCount (k, n, 1);

  *returnSize = 0;
  *returnColumnSizes = NULL;
  if (mCount == 0) {
    return NULL;
  }

  mBuffer            = (int **)malloc (mCount * sizeof (int *));
  *returnColumnSizes = (int *)malloc (mCount * sizeof (int));
  for (Index = 0; Index < mCount; Index++) {
    (*returnColumnSizes)[Index] = k;
    mBuffer[Index] = (int *)malloc (k * sizeof (int));
  }
  mBufferCount = 0;
  mUsedCount = 0;

  UpdateBuffer (k, n, 1);
  *returnSize = mCount;
  return mBuffer;
}
#endif

//
// The max value is C 9 4 = 9! / (5! * 4*) = (6 * 7 * 8 * 9) / (1 * 2 * 3 * 4) = 2 * 7 * 9 = 126
//
#define MAX_ITEMS     126

void UpdateBuffer (int k, int n, int Start, int *Record, int UsedRecord, int **Buffer, int *Count) {
  int  Index;

  if (UsedRecord == k && n == 0) {
    Buffer[*Count] = malloc (k * sizeof (int));
    memcpy (Buffer[*Count], Record, sizeof (int) * k);
    (*Count)++;
    return;
  }
  if (UsedRecord == k) {
    return;
  }
  for (Index = Start; Index <= 9; Index++) {
    Record[UsedRecord] = Index;
    UpdateBuffer (k, n - Index, Index + 1, Record, UsedRecord + 1, Buffer, Count);
  }
}

//
// Find all valid combinations of k numbers that sum up to n such that the following conditions are true:
//
// Only numbers 1 through 9 are used.
// Each number is used at most once.
// Return a list of all possible valid combinations. The list must not contain the same combination twice,
// and the combinations may be returned in any order.
//
// Runtime: 0 ms
// Memory Usage: 5.77 MB
//
int** combinationSum3(int k, int n, int* returnSize, int** returnColumnSizes){
  int  Index;
  int  **Buffer;
  int  Count;
  int  Record[10];

  Buffer = (int **)malloc (MAX_ITEMS * sizeof (int *));
  Count  = 0;
  UpdateBuffer (k, n, 1, Record, 0, Buffer, &Count);
  *returnSize = Count;
  *returnColumnSizes = malloc (Count * sizeof (int));
  for (Index = 0; Index < Count; Index++) {
    (*returnColumnSizes)[Index] = k;
  }

  return Buffer;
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

int
main (
  void
  )
{
  int  **ReturnBuffer;
  int  ReturnSize;
  int  *ReturnCol;


  ReturnBuffer = combinationSum3 (3, 7, &ReturnSize, &ReturnCol);
  printf ("The result of 3 items and total value is 7\n");
  PrintTwoDimensionalArray (ReturnBuffer, ReturnSize, 3);
  ReturnBuffer = combinationSum3 (3, 9, &ReturnSize, &ReturnCol);
  printf ("The result of 3 items and total value is 9\n");
  PrintTwoDimensionalArray (ReturnBuffer, ReturnSize, 3);
  ReturnBuffer = combinationSum3 (4, 1, &ReturnSize, &ReturnCol);
  printf ("The result of 4 items and total value is 1\n");
  PrintTwoDimensionalArray (ReturnBuffer, ReturnSize, 4);
  ReturnBuffer = combinationSum3 (9, 45, &ReturnSize, &ReturnCol);
  printf ("The result of 9 items and total value is 45 \n");
  PrintTwoDimensionalArray (ReturnBuffer, ReturnSize, 9);
}