#include <stdio.h>
#include <stdlib.h>
typedef char bool;
#define false 0
#define true 1


//
//================================================================Old Solution Start=============================================================
//
#if 0
void MyPermute2(int* nums, int numsSize, int* returnSize, int **ReturnBuffer, bool *Flags, int *Buffer, int UsedItems){
  int Index;

  if (UsedItems == numsSize) {
    //
    // compare if have same items.
    // TODO: This part spend too much time. need improve algorithm to remove this part.
    //
    for (Index = 0; Index < *returnSize; Index++) {
      if (memcmp (ReturnBuffer[Index], Buffer, numsSize * sizeof (int)) == 0) {
        return;
      }
    }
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
// Input: nums = [1,1,2]
// Output:
// [[1,1,2],
//  [1,2,1],
//  [2,1,1]]
//
int** permuteUnique2(int* nums, int numsSize, int* returnSize, int** returnColumnSizes){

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
//
//================================================================Old Solution End=============================================================
//

#if 0
int cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}

void MyPermute(int* nums, int numsSize, int* returnSize, int **ReturnBuffer, bool *Flags, int *Buffer, int UsedItems){
  int Index;
  int Last;

  if (UsedItems == numsSize) {
    ReturnBuffer[*returnSize] = (int *)malloc (numsSize * sizeof (int));
    memcpy (ReturnBuffer[(*returnSize)], Buffer, numsSize * sizeof (int));
    (*returnSize)++;
    return;
  }
  //
  // As restriction of this function, the value will not be larger than 10.
  // Pick a large enough value can prevent from repetition.
  //
  Last = 9999999;

  for (Index = 0; Index < numsSize; Index++) {
    if (Flags[Index] || Last == nums[Index]) {
      continue;
    }
    Buffer[UsedItems] = nums[Index];
    Flags[Index] = true;
    MyPermute (nums, numsSize, returnSize, ReturnBuffer, Flags, Buffer, UsedItems + 1);
    Flags[Index] = false;
    Last = nums[Index];
  }

}

/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
//
// Input: nums = [1,1,2]
// Output:
// [[1,1,2],
//  [1,2,1],
//  [2,1,1]]
//
int** permuteUnique(int* nums, int numsSize, int* returnSize, int** returnColumnSizes){

  int      *Buffer;
  bool     *Flags;
  int      **ReturnBuffer;
  int     TotalSize;
  int     Index = 0;

  if (numsSize == 0) {
    return NULL;
  }
  qsort(nums, numsSize, sizeof(int), cmp);
  //
  // Calculate return size and allocate memory first.
  //
  TotalSize = 1;
  for (Index = 2; Index <= numsSize; Index++) {
    TotalSize *= Index;
  }
  ReturnBuffer = (int **)malloc (TotalSize * sizeof (int *));
  *returnSize = 0;
  Buffer = (int *)malloc (numsSize * sizeof (int));
  Flags = (bool *)malloc (numsSize * sizeof (bool));
  memset (Flags, 0, numsSize * sizeof (bool));
  MyPermute (nums, numsSize, returnSize, ReturnBuffer, Flags, Buffer, 0);

  *returnColumnSizes = (int *)malloc (*returnSize * sizeof (int));
  for (Index = 0; Index < *returnSize; Index++) {
    (*returnColumnSizes)[Index] = numsSize;
  }
  free (Buffer);
  free (Flags);
  return ReturnBuffer;
}
#endif

#if 1

#define SWAP(x,y) {int t; t = x; x = y; y = t;}
#define MAX_VALUE  10
#define MIN_VALUE  -10

void MyPermute(int* nums, int numsSize, int* returnSize, int **ReturnBuffer, int Start){
  int Index;
  bool Check[MAX_VALUE - MIN_VALUE + 1] = {0};
  if (Start == numsSize) {
    memcpy (ReturnBuffer[(*returnSize)], nums, numsSize * sizeof (int));
    (*returnSize)++;
    return;
  }

  for (Index = Start; Index < numsSize; Index++) {
    if (Check[nums[Index] - MIN_VALUE]) {
      continue;
    }
    Check[nums[Index] - MIN_VALUE] = true;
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
// Input: nums = [1,1,2]
// Output:
// [[1,1,2],
//  [1,2,1],
//  [2,1,1]]
//
// Runtime
// Details
// 32ms
// Beats 12.00%of users with C
// Memory
// Details
// 21.46MB
// Beats 6.00%of users with C
//
int** permuteUnique(int* nums, int numsSize, int* returnSize, int** returnColumnSizes){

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

#endif
main (
  void
  )
{
  int Num1 [] = {1, 2, 3};
//  int Num2 [] = {1, 2, 3, 6, 7};
  int Num3 [] = {1};
  int Num4 [] = {0, 1};
  int Num5 [] = {1,1,2};
  int ReturnSize;
  int *ReturnColumnSizes;
  int **ReturnBuffer;
  int Index;
  int Index1;

  ReturnBuffer = permuteUnique (Num1, sizeof (Num1) / sizeof (int), &ReturnSize, &ReturnColumnSizes);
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
//  ReturnBuffer = permuteUnique (Num2, sizeof (Num2) / sizeof (int), &ReturnSize, &ReturnColumnSizes);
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

  ReturnBuffer = permuteUnique (Num3, sizeof (Num3) / sizeof (int), &ReturnSize, &ReturnColumnSizes);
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

  ReturnBuffer = permuteUnique (Num4, sizeof (Num4) / sizeof (int), &ReturnSize, &ReturnColumnSizes);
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
  ReturnBuffer = permuteUnique (Num5, sizeof (Num5) / sizeof (int), &ReturnSize, &ReturnColumnSizes);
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