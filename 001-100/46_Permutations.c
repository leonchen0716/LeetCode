#include <stdio.h>



#if 0
typedef char bool;
#define false 0
#define true 1


void MyPermute(int* nums, int numsSize, int* returnSize, int **ReturnBuffer, bool *Flags, int *Buffer, int UsedItems){
  int Index;

  if (UsedItems == numsSize) {
    memcpy (ReturnBuffer[(*returnSize)], Buffer, numsSize * sizeof (int));
    (*returnSize)++;
    return;
  }

  for (Index = 0; Index < numsSize; Index++) {
    if (Flags[Index]) {
      continue;
    }
    Buffer[UsedItems] = nums[Index];
    Flags[Index] = true;
    MyPermute (nums, numsSize, returnSize, ReturnBuffer, Flags, Buffer, UsedItems + 1);
    Flags[Index] = false;
  }

}

/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
//
//Input: nums = [1,2,3]
//Output: [[1,2,3],[1,3,2],[2,1,3],[2,3,1],[3,1,2],[3,2,1]]
//
int** permute(int* nums, int numsSize, int* returnSize, int** returnColumnSizes){

  int      *Buffer;
  bool     *Flags;
  int      **ReturnBuffer;
  int     TotalSize;
  int     Index = 0;

  if (numsSize == 0) {
    return NULL;
  }
  //
  // Calculate return size and allocate memory first.
  //
  TotalSize = 1;
  for (Index = 2; Index <= numsSize; Index++) {
    TotalSize *= Index;
  }
  ReturnBuffer = (int **)malloc (TotalSize * sizeof (int *));
  *returnColumnSizes = (int *)malloc (TotalSize * sizeof (int));
  for (Index = 0; Index < TotalSize; Index++) {
    ReturnBuffer[Index] = (int *)malloc (numsSize * sizeof (int));
    (*returnColumnSizes)[Index] = numsSize;
  }
  *returnSize = 0;
  Buffer = (int *)malloc (numsSize * sizeof (int));
  Flags = (bool *)malloc (numsSize * sizeof (bool));
  memset (Flags, 0, numsSize * sizeof (bool));
  MyPermute (nums, numsSize, returnSize, ReturnBuffer, Flags, Buffer, 0);
  return ReturnBuffer;
}
#endif

#define SWAP(x,y) {int t; t = x; x = y; y = t;}


void MyPermute(int* nums, int numsSize, int* returnSize, int **ReturnBuffer, int Start){
  int Index;

  if (Start == numsSize) {
    memcpy (ReturnBuffer[(*returnSize)], nums, numsSize * sizeof (int));
    (*returnSize)++;
    return;
  }

  for (Index = Start; Index < numsSize; Index++) {
    SWAP (nums[Index], nums[Start]);
    MyPermute (nums, numsSize, returnSize, ReturnBuffer, Start + 1);
    SWAP (nums[Index], nums[Start]);
  }

}

/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
//
// Input: nums = [1,2,3]
// Output: [[1,2,3],[1,3,2],[2,1,3],[2,3,1],[3,1,2],[3,2,1]]
//
// Runtime
// Details
// 6ms
// Beats 94.54%of users with C
// Memory
// Details
// 7.63MB
// Beats 89.62%of users with C
//
// refer https://leetcode.com/problems/permutations/solutions/1257633/backtracking-solution-c-easy-to-understand-with-explanation/
//
int** permute(int* nums, int numsSize, int* returnSize, int** returnColumnSizes){

  int      **ReturnBuffer;
  int     TotalSize;
  int     Index = 0;

  if (numsSize == 0) {
    return NULL;
  }
  //
  // Calculate return size and allocate memory first.
  //
  TotalSize = 1;
  for (Index = 2; Index <= numsSize; Index++) {
    TotalSize *= Index;
  }
  ReturnBuffer = (int **)malloc (TotalSize * sizeof (int *));
  *returnColumnSizes = (int *)malloc (TotalSize * sizeof (int));
  for (Index = 0; Index < TotalSize; Index++) {
    ReturnBuffer[Index] = (int *)malloc (numsSize * sizeof (int));
    (*returnColumnSizes)[Index] = numsSize;
  }
  *returnSize = 0;
  MyPermute (nums, numsSize, returnSize, ReturnBuffer,  0);
  return ReturnBuffer;
}


main (
  void
  )
{
  int Num1 [] = {1, 2, 3};
//  int Num2 [] = {1, 2, 3, 6, 7};
  int Num3 [] = {1};
  int Num4 [] = {0, 1};
  int ReturnSize;
  int *ReturnColumnSizes;
  int **ReturnBuffer;
  int Index;
  int Index1;

  ReturnBuffer = permute (Num1, sizeof (Num1) / sizeof (int), &ReturnSize, &ReturnColumnSizes);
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
//  ReturnBuffer = permute (Num2, sizeof (Num2) / sizeof (int), &ReturnSize, &ReturnColumnSizes);
//  printf ("The ReturnSize is %d\n", ReturnSize);
//  for (Index = 0; Index < ReturnSize; Index++) {
//    printf ("The ReturnColumnSizes is %d\n", ReturnColumnSizes[Index]);
//  }
//  for (Index = 0; Index < ReturnSize; Index++) {
//    for (Index1 = 0; Index1 < ReturnColumnSizes[Index]; Index1++) {
//      printf ("   %d", ReturnBuffer[Index][Index1]);
//    }
//    printf ("\n");
//  }

  ReturnBuffer = permute (Num3, sizeof (Num3) / sizeof (int), &ReturnSize, &ReturnColumnSizes);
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

  ReturnBuffer = permute (Num4, sizeof (Num4) / sizeof (int), &ReturnSize, &ReturnColumnSizes);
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