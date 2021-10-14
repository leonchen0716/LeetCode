#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#include <stdio.h>

int cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}

void MyIntCopyMem (int *Dest, int *Src, int Size) {
  int  Index;

  for (Index = 0; Index < Size; Index++) {
    Dest[Index] = Src[Index];
  }
}

void subsetsWithDupHelper (int* nums, int numsSize, int* returnSize, int*returnColumnSizes, int Start, int *Buffer, int UsedCount, int **ReturnBuffer) {
  int  Index;


  if (UsedCount == numsSize) {
    return;
  }
  //
  // pass the start parameter to prevent from unnecessary check
  //
  for (Index = Start; Index < numsSize ; Index++) {
    if (Index != Start && nums[Index] == nums[Index - 1]) {
      continue;
    }
    Buffer[UsedCount++] = nums[Index];
    ReturnBuffer[*returnSize] = calloc (UsedCount, sizeof (int));
    MyIntCopyMem (ReturnBuffer[*returnSize], Buffer, UsedCount);
    returnColumnSizes[*returnSize] = UsedCount;
    (*returnSize)++;
    subsetsWithDupHelper (nums, numsSize, returnSize, returnColumnSizes, Index + 1, Buffer, UsedCount, ReturnBuffer);
    UsedCount--;
  }
}

/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
//
//Given an integer array nums that may contain duplicates, return all possible subsets (the power set).
//
//The solution set must not contain duplicate subsets. Return the solution in any order.
//
//Input: nums = [1,2,2]
//Output: [[],[1],[1,2],[1,2,2],[2],[2,2]]
//
int** subsetsWithDup(int* nums, int numsSize, int* returnSize, int** returnColumnSizes){
  int           Index;
  int           TotalCount;
  int           **ReturnBuffer;
  int           *Buffer;


  TotalCount = 1;
  for (Index = 0; Index < numsSize; Index++) {
    TotalCount *= 2;
  }

  Buffer             = (int *)calloc (numsSize, sizeof (int));
  ReturnBuffer       = (int **)calloc (TotalCount, sizeof (int *));
  *returnColumnSizes = (int *)calloc (TotalCount, sizeof (int));
  *returnSize = 1;
  ReturnBuffer[0] = NULL;
  if (numsSize == 0) {
    return ReturnBuffer;
  }
  qsort(nums, numsSize, sizeof(int), cmp);
  subsetsWithDupHelper (nums, numsSize, returnSize, *returnColumnSizes, 0, Buffer, 0, ReturnBuffer);
  free (Buffer);
  return ReturnBuffer;

}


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

int main(void) {
  int       Nums[3] = {1, 1, 1};
  int       ReturnSize;
  int       *ReturnColSize;
  int       **ReturnBuffer;
  int       Index;
  int       Index1;


  ReturnBuffer = subsetsWithDup (Nums, 0, &ReturnSize, &ReturnColSize);
  PrintDoulbePointer (ReturnBuffer, ReturnSize, ReturnColSize);
}

