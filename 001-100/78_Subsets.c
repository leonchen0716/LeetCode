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
#if 0
/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
//
// Given an integer array nums of unique elements, return all possible subsets (the power set).
//
// The solution set must not contain duplicate subsets. Return the solution in any order.
//
// Input: nums = [1,2,3]
// Output: [[],[1],[2],[1,2],[3],[1,3],[2,3],[1,2,3]]
//
int** subsets(int* nums, int numsSize, int* returnSize, int** returnColumnSizes){

  int Index;
  int TotalSize;
  int **ReturnBuffer;
  int UsedCount;
  int Count;

  //
  //  1.  [[],[1]]
  //  2.  [[],[1],[2],[1,2]]
  //  3.  [[],[1],[2],[1,2],[3],[1,3],[2,3],[1,2,3]]
  //  ....
  //  Obeserve the rule :
  //  For item 2 to item 3
  //  (Item 5) [3]       = []     + [3]    <--- []     (Item 0) + [3] (new)
  //  (Item 6) [1, 3]    = [1]    + [3]    <--- [1]    (Item 1) + [3] (new)
  //  (Item 7) [2, 3]    = [2]    + [3]    <--- [2]    (Item 2) + [3] (new)
  //  (Item 8) [1, 2, 3] = [1, 2] + [3]    <--- [1, 2] (Item 3) + [3] (new)
  //



  TotalSize = 1;
  for (Index = 0; Index < numsSize; Index++) {
    TotalSize *= 2;
  }

  ReturnBuffer       = (int **)calloc (TotalSize, sizeof (int *));
  *returnColumnSizes = (int *)calloc (TotalSize, sizeof (int));

  ReturnBuffer[0]         = NULL;
  (*returnColumnSizes)[0] = 0;
  ReturnBuffer[1] = (int *)calloc (1, sizeof (int));
  ReturnBuffer[1][0] = nums[0];
  (*returnColumnSizes)[1] = 1;

  UsedCount = 2;
  for (Index = 2 ; Index <= numsSize; Index++) {
    for (Count = 0; Count < UsedCount; Count++) {
       ReturnBuffer[UsedCount + Count] = (int *)calloc ((*returnColumnSizes)[Count] + 1, sizeof (int));
       if ((*returnColumnSizes)[Count] != 0) {
         memcpy (ReturnBuffer[UsedCount + Count], ReturnBuffer[Count], (*returnColumnSizes)[Count] * sizeof(int));
       }
       ReturnBuffer[UsedCount + Count][(*returnColumnSizes)[Count]] = nums[Index - 1];
       (*returnColumnSizes)[UsedCount + Count] = (*returnColumnSizes)[Count] + 1;
    }
    UsedCount *= 2;
  }

  *returnSize = UsedCount;
  return ReturnBuffer;
}
#endif
#if 1
/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
//
// Given an integer array nums of unique elements, return all possible subsets (the power set).
//
// The solution set must not contain duplicate subsets. Return the solution in any order.
//
// Input: nums = [1,2,3]
// Output: [[],[1],[2],[1,2],[3],[1,3],[2,3],[1,2,3]]
//
// Runtime 3 ms
// Beats 92.80% of users with C
// Memory 6.28 MB
// Beats 87.20% of users with C
//

int** subsets(int* nums, int numsSize, int* returnSize, int** returnColumnSizes){
  int Index;
  int Value;
  int TotalSize;
  int **ReturnBuffer;
  int Count;
  int Offset;

  //
  //  1.  [[],[1]]
  //  2.  [[],[1],[2],[1,2]]
  //  3.  [[],[1],[2],[1,2],[3],[1,3],[2,3],[1,2,3]]
  //  ....
  //  Obeserve the rule :
  //  0b   -> []       not bit is set
  //  1b   -> [1]      bit 0 is set
  //  10b  -> [2]      bit 1 is set
  //  11b  -> [1, 2]   bit 0, 1 are set
  //  100b -> [3]      bit2   is  set
  //  101b -> [1, 3]   bit 0, 2 are set
  //  ....
  //
  //

  TotalSize = 1;
  for (Index = 0; Index < numsSize; Index++) {
    TotalSize *= 2;
  }
  ReturnBuffer       = (int **)calloc (TotalSize, sizeof (int *));
  *returnColumnSizes = (int *)calloc (TotalSize, sizeof (int));
  for (Index = 0; Index < TotalSize; Index++) {
    ReturnBuffer[Index] = (int *)calloc (numsSize, sizeof (int));
    Count = 0;
    Offset = 0;
    for (Value = Index; Value != 0; Value >>= 1) {
      if (Value & 1 != 0) {
        ReturnBuffer[Index][Count++] = nums[Offset];
      }
      Offset++;
    }
    (*returnColumnSizes)[Index] = Count;
  }

  *returnSize = TotalSize;
  return ReturnBuffer;
}
#endif

#if 0
void
Helper (int* nums, int numsSize, int *TempBuffer, int Start, int UsedCnt, int Len, int **ReturnBuffer, int *returnSize, int *returnColumnSizes) {

  int  Index;

  if (Len == UsedCnt) {
    ReturnBuffer[*returnSize] = (int *)calloc (Len, sizeof (int));
    memcpy (ReturnBuffer[*returnSize], TempBuffer, Len * sizeof (int));
    returnColumnSizes[*returnSize] = Len;
    (*returnSize)++;
    return;
  }
  for (Index = Start; Index < numsSize; Index++) {
    TempBuffer[UsedCnt] = nums[Index];
    Helper (nums, numsSize, TempBuffer, Index + 1, UsedCnt + 1, Len, ReturnBuffer, returnSize, returnColumnSizes);
  }
}



/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
//
// Given an integer array nums of unique elements, return all possible subsets (the power set).
//
// The solution set must not contain duplicate subsets. Return the solution in any order.
//
// Input: nums = [1,2,3]
// Output: [[],[1],[2],[1,2],[3],[1,3],[2,3],[1,2,3]]
//
// Runtime 6 ms
// Beats 53.49% of users with C
// Memory 6.06 MB
// Beats 94.57% of users with C
//

int** subsets(int* nums, int numsSize, int* returnSize, int** returnColumnSizes){
  int Index;
  int TotalSize;
  int **ReturnBuffer;
  int *TempBuffer;
  //
  //  1.  [[],[1]]
  //  2.  [[],[1],[2],[1,2]]
  //  3.  [[],[1],[2],[1,2],[3],[1,3],[2,3],[1,2,3]]
  //  ....
  //  Try to use back tracking to implement this
  //
  //

  TotalSize = 1;
  for (Index = 0; Index < numsSize; Index++) {
    TotalSize *= 2;
  }
  ReturnBuffer       = (int **)calloc (TotalSize, sizeof (int *));
  *returnColumnSizes = (int *)calloc (TotalSize, sizeof (int));
  TempBuffer         = (int *)calloc (numsSize, sizeof (int));
  *returnSize        = 0;
  for (Index = 0; Index <= numsSize; Index++) {
     Helper (nums, numsSize, TempBuffer, 0, 0, Index, ReturnBuffer, returnSize, *returnColumnSizes);
  }
  return ReturnBuffer;
}
#endif
void main(void) {

  int  Nums[3] = {1, 2, 3};
  int  Nums2[5] = {1, 2, 3, 4, 5};
  int  ReturnSize;
  int  *ReturnColumnSizes;
  int  **ReturnBuffer;

  ReturnBuffer = subsets (Nums, 3, &ReturnSize, &ReturnColumnSizes);
  PrintDoulbePointer (ReturnBuffer, ReturnSize, ReturnColumnSizes);

  ReturnBuffer = subsets (Nums2, 5, &ReturnSize, &ReturnColumnSizes);
  PrintDoulbePointer (ReturnBuffer, ReturnSize, ReturnColumnSizes);
}

