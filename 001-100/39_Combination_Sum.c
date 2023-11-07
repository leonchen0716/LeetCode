#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

int cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}

void MyCombinationSum (int* candidates, int candidatesSize, int target,  int *Buffer, int UsedBufferItem,  int CurrentIndex, int ***ReturnBuffer, int* returnSize, int** returnColumnSizes) {
  int Index;

  if (target < 0) {
    return;
  }
  if (target == 0) {
    *returnColumnSizes = realloc(*returnColumnSizes, sizeof(int) * (*returnSize + 1));
    (*returnColumnSizes)[*returnSize] =  UsedBufferItem;
    *ReturnBuffer = realloc(*ReturnBuffer, sizeof(int *) * (*returnSize + 1));
    (*ReturnBuffer)[*returnSize] = malloc(sizeof(int) * (UsedBufferItem));
    memcpy ((*ReturnBuffer)[*returnSize], Buffer, (UsedBufferItem) * sizeof (int));
    (*returnSize)++;
    return;
  }

  for (Index = CurrentIndex; Index < candidatesSize; Index++) {
    if (candidates[Index] > target) {
      return;
    }
    Buffer[UsedBufferItem] = candidates[Index];
    MyCombinationSum (candidates, candidatesSize, target - candidates[Index], Buffer, UsedBufferItem + 1, Index, ReturnBuffer, returnSize, returnColumnSizes);

  }
}
//
// Runtime
// Details
// 13ms
// Beats 50.69%of users with C
// Memory
// Details
// 9.52MB
// Beats 40.97%of users with C
//
/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
int** combinationSum(int* candidates, int candidatesSize, int target, int* returnSize, int** returnColumnSizes){

  int      *Buffer;
  int      **ReturnBuffer;

  qsort(candidates, candidatesSize, sizeof(int), cmp);
  Buffer = (int *)malloc (500 * sizeof (int));
  ReturnBuffer = NULL;
  *returnSize = 0;
  *returnColumnSizes = NULL;
  MyCombinationSum (candidates, candidatesSize, target, Buffer, 0, 0, &ReturnBuffer, returnSize, returnColumnSizes);
  return ReturnBuffer;
}


void
main (
  void
  )
{
  int      Candidates1 [] = {2,3,6,7};
  int      Candidates2 [] = {2,3,5};
  int      Candidates3 [] = {2};
  int      Candidates4 [] = {1};
  int      Candidates5 [] = {2,7,6,3,5,1};
  int      ReturnSize;
  int      *ReturnColumnSizes;
  int      **ReturnBuffer;
  int      Index;
  int      Index1;

  ReturnBuffer = combinationSum (Candidates1, sizeof (Candidates1) / sizeof (int), 7, &ReturnSize, &ReturnColumnSizes);
  printf ("The ReturnSize is %d\n", ReturnSize);
  for (Index = 0; Index < ReturnSize; Index++) {
    printf ("The ReturnColumnSizes is %d\n", ReturnColumnSizes[Index]);
  }
  for (Index = 0; Index < ReturnSize; Index++) {
    for (Index1 = 0; Index1 < ReturnColumnSizes[Index]; Index1++) {
      printf ("   %d", ReturnBuffer[Index][Index1]);
    }
    printf ("\n");
  }

  ReturnBuffer = combinationSum (Candidates2, sizeof (Candidates2) / sizeof (int), 8, &ReturnSize, &ReturnColumnSizes);
  printf ("The ReturnSize is %d\n", ReturnSize);
  for (Index = 0; Index < ReturnSize; Index++) {
    printf ("The ReturnColumnSizes is %d\n", ReturnColumnSizes[Index]);
  }
  for (Index = 0; Index < ReturnSize; Index++) {
    for (Index1 = 0; Index1 < ReturnColumnSizes[Index]; Index1++) {
      printf ("   %d", ReturnBuffer[Index][Index1]);
    }
    printf ("\n");
  }
  ReturnBuffer = combinationSum (Candidates3, sizeof (Candidates3) / sizeof (int), 1, &ReturnSize, &ReturnColumnSizes);
  printf ("The ReturnSize is %d\n", ReturnSize);
  for (Index = 0; Index < ReturnSize; Index++) {
    printf ("The ReturnColumnSizes is %d\n", ReturnColumnSizes[Index]);
  }
  for (Index = 0; Index < ReturnSize; Index++) {
    for (Index1 = 0; Index1 < ReturnColumnSizes[Index]; Index1++) {
      printf ("   %d", ReturnBuffer[Index][Index1]);
    }
    printf ("\n");
  }

  ReturnBuffer = combinationSum (Candidates4, sizeof (Candidates4) / sizeof (int), 1, &ReturnSize, &ReturnColumnSizes);
  printf ("The ReturnSize is %d\n", ReturnSize);
  for (Index = 0; Index < ReturnSize; Index++) {
    printf ("The ReturnColumnSizes is %d\n", ReturnColumnSizes[Index]);
  }
  for (Index = 0; Index < ReturnSize; Index++) {
    for (Index1 = 0; Index1 < ReturnColumnSizes[Index]; Index1++) {
      printf ("   %d", ReturnBuffer[Index][Index1]);
    }
    printf ("\n");
  }
  ReturnBuffer = combinationSum (Candidates4, sizeof (Candidates4) / sizeof (int), 2, &ReturnSize, &ReturnColumnSizes);
  printf ("The ReturnSize is %d\n", ReturnSize);
  for (Index = 0; Index < ReturnSize; Index++) {
    printf ("The ReturnColumnSizes is %d\n", ReturnColumnSizes[Index]);
  }
  for (Index = 0; Index < ReturnSize; Index++) {
    for (Index1 = 0; Index1 < ReturnColumnSizes[Index]; Index1++) {
      printf ("   %d", ReturnBuffer[Index][Index1]);
    }
    printf ("\n");
  }
  //
  //  execpt : [[1,1,1,1,1,1,1,1,1],[1,1,1,1,1,1,1,2],[1,1,1,1,1,1,3],[1,1,1,1,1,2,2],[1,1,1,1,2,3],
  //  [1,1,1,1,5],[1,1,1,2,2,2],[1,1,1,3,3],[1,1,1,6],[1,1,2,2,3],[1,1,2,5],[1,1,7],[1,2,2,2,2],
  //  [1,2,3,3],[1,2,6],[1,3,5],[2,2,2,3],[2,2,5],[2,7],[3,3,3],[3,6]]
  //
  ReturnBuffer = combinationSum (Candidates5, sizeof (Candidates5) / sizeof (int), 9, &ReturnSize, &ReturnColumnSizes);
  printf ("The ReturnSize is %d\n", ReturnSize);
  for (Index = 0; Index < ReturnSize; Index++) {
    printf ("The ReturnColumnSizes is %d\n", ReturnColumnSizes[Index]);
  }
  for (Index = 0; Index < ReturnSize; Index++) {
    for (Index1 = 0; Index1 < ReturnColumnSizes[Index]; Index1++) {
      printf ("   %d", ReturnBuffer[Index][Index1]);
    }
    printf ("\n");
  }
}