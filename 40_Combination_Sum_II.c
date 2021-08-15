#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

int cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}

void MyCombinationSum (int* candidates, int candidatesSize, int target,  int *Buffer, int UsedBufferItem,  int Start, int ***ReturnBuffer, int* returnSize, int** returnColumnSizes) {
  int Index;

  if (target < 0) {
    return;
  }
  if (target == 0) {
    //
    // NOTE: If check the repetition before putting the result to memory, it will spend too much time and cause
    // Time Limit Exceeded. Need check the repetition before calling funciton to do recursion (DFS)
    //
//    for (Index = 0; Index < (*returnSize); Index++) {
//      if (UsedBufferItem == (*returnColumnSizes)[Index] && memcmp ((*ReturnBuffer)[Index], Buffer, sizeof(int) * UsedBufferItem) == 0) {
//        return;
//      }
//    }
    *returnColumnSizes = realloc(*returnColumnSizes, sizeof(int) * (*returnSize + 1));
    (*returnColumnSizes)[*returnSize] =  UsedBufferItem;
    *ReturnBuffer = realloc(*ReturnBuffer, sizeof(int *) * (*returnSize + 1));
    (*ReturnBuffer)[*returnSize] = malloc(sizeof(int) * (UsedBufferItem));
    memcpy ((*ReturnBuffer)[*returnSize], Buffer, (UsedBufferItem) * sizeof (int));
    (*returnSize)++;
    return;
  }

  for (Index = Start; Index < candidatesSize; Index++) {
    if (candidates[Index] > target) {
      return;
    }
    //
    // Only different candidates can be allowed in each traversing level
    // for further traversal.
    // NOTE: doing check here can prevent from doing unnecessary invocation to cause
    //       Time Limit Exceeded
    //
    if (Index == Start || candidates[Index] != candidates[Index - 1]) {
      Buffer[UsedBufferItem] = candidates[Index];
      MyCombinationSum (candidates, candidatesSize, target - candidates[Index], Buffer, UsedBufferItem + 1, Index + 1, ReturnBuffer, returnSize, returnColumnSizes);
    }
  }
}

/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
int** combinationSum2(int* candidates, int candidatesSize, int target, int* returnSize, int** returnColumnSizes){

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
  int      Candidates6 [] = {10,1,2,7,6,1,5};
  int      Candidates7 [] = {2,5,2,1,2};
  int      Candidates8 [] = {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1};

  int      ReturnSize;
  int      *ReturnColumnSizes;
  int      **ReturnBuffer;
  int      Index;
  int      Index1;

  ReturnBuffer = combinationSum2 (Candidates6, sizeof (Candidates6) / sizeof (int), 8, &ReturnSize, &ReturnColumnSizes);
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

  ReturnBuffer = combinationSum2 (Candidates7, sizeof (Candidates7) / sizeof (int), 5, &ReturnSize, &ReturnColumnSizes);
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

  ReturnBuffer = combinationSum2 (Candidates8, sizeof (Candidates8) / sizeof (int), 30, &ReturnSize, &ReturnColumnSizes);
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