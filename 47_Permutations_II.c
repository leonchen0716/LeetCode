#include <stdio.h>
#include <stdlib.h>
typedef char bool;
#define false 0
#define true 1

void MyPermute(int* nums, int numsSize, int* returnSize, int **ReturnBuffer, bool *Flags, int *Buffer, int UsedItems){
  int Index;
  
  if (UsedItems == numsSize) {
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
int** permuteUnique(int* nums, int numsSize, int* returnSize, int** returnColumnSizes){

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

//
// sample code from leetcode. it is versy similar what I do. but can reduce unnecessry function 
// call and needn't compare same items.
//
//static int cmp(const void *a, const void *b){
//    return *(int*)a - *(int*)b;
//}
//
//void bk(const int* nums, const int size, int **set, int *settop, int *cur, const int curtop, bool *used){
//    int i;
//    int last = INT_MIN;
//    
//    if(curtop >= size){
//        set[*settop] = malloc(size * sizeof(int));
//        memcpy(set[*settop], cur, size * sizeof(int));
//        (*settop)++;
//        return;
//    }
//    
//    for(i = 0;i < size;i++){
//        //find duplicate: select value != last
//        //but the first non-used element should alwaus be selectd
//        //to prevent init value for last causing erroneous skip
//        //check for first non-used or init with not-in-set value
//        if(!used[i] && nums[i] != last){
//            used[i] = true;
//            cur[curtop] = nums[i];
//            bk(nums, size, set, settop, cur, curtop + 1, used);
//            used[i] = false;
//            last = nums[i];
//        }
//    }
//    return;
//}
//
///**
// * Return an array of arrays of size *returnSize.
// * The sizes of the arrays are returned as *returnColumnSizes array.
// * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
// */
//int** permuteUnique(int* nums, int numsSize, int* returnSize, int** returnColumnSizes){
//    int **ret;
//    int maxretsize = 1;
//    int i;
//    int buf[numsSize];
//    bool used[numsSize];
//    
//    for(i = numsSize;i > 0;i--){
//        maxretsize *= i;
//    }
//    ret = malloc(maxretsize * sizeof(int*));
//
//    *returnSize = 0;
//    for(i = 0;i < numsSize;i++){
//        used[i] = 0;
//    }
//    
//    qsort(nums, numsSize, sizeof(int), cmp);
//    bk(nums, numsSize, ret, returnSize, buf, 0, used);
//    
//    *returnColumnSizes = malloc((*returnSize) * sizeof(int));
//    for(i = 0;i < *returnSize;i++){
//        (*returnColumnSizes)[i] = numsSize;
//    }
//    
//    return ret;
//    
//}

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