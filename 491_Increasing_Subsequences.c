#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

typedef struct {
  int            Id[15];
  UT_hash_handle hh;
} HASH_DATA;

HASH_DATA *t;

HASH_DATA *FindValue (int *Array, int Size) {
  HASH_DATA     *Data;
  int           Id[15];

  memcpy (Id, Array, Size * sizeof (int));
  HASH_FIND(hh, t, Id, Size * sizeof (int), Data);
  return Data;
}

void AddValue (int *Array, int Size) {

  if(FindValue(Array, Size) == NULL){
     HASH_DATA *Data = (HASH_DATA *)malloc (sizeof(HASH_DATA));
     memcpy (Data->Id, Array, Size * sizeof (int));
     HASH_ADD(hh, t, Id, Size * sizeof (int), Data);
  }
}


void FindSubSequencesHelper (int* nums, int numsSize, int Start, int *Record, int RecordCnt, int*** ReturnBuffer, int** ColSize, int *UsedSize, int *BaseSize) {
  int  Index;

  if (Start == numsSize) {
    return;
  }

  for (Index = Start; Index < numsSize; Index++) {
    if (RecordCnt == 0 || nums[Index] >= Record[RecordCnt - 1]) {
      Record[RecordCnt] = nums[Index];
      if (RecordCnt + 1 >= 2) {
        if (FindValue (Record, RecordCnt + 1) == NULL) {
          if (*UsedSize + 1 >= *BaseSize) {
            *BaseSize *= 2;
            *ReturnBuffer = realloc (*ReturnBuffer, *BaseSize * sizeof (int *));
            *ColSize      = realloc (*ColSize,      *BaseSize * sizeof (int));
          }
          (*ReturnBuffer)[*UsedSize] = malloc ((RecordCnt + 1) * sizeof (int));
          memcpy ((*ReturnBuffer)[*UsedSize], Record, (RecordCnt + 1) * sizeof (int));
          (*ColSize)[*UsedSize] = RecordCnt + 1;
          (*UsedSize)++;
          AddValue (Record, RecordCnt + 1);
        }
      }
      FindSubSequencesHelper (nums, numsSize, Index + 1, Record, RecordCnt + 1, ReturnBuffer, ColSize, UsedSize, BaseSize);
    }
  }
}

//
// Given an integer array nums, return all the different possible increasing subsequences
// of the given array with at least two elements. You may return the answer in any order.
//
// The given array may contain duplicates, and two equal integers should also be considered
// a special case of increasing sequence.
//
// Runtime: 192 ms
// Memory Usage: 38.1 MB
//
int** findSubsequences(int* nums, int numsSize, int* returnSize, int** returnColumnSizes){
  int       BaseSize;
  int       UsedSize;
  int       **ReturnBuffer;
  int       *Record;
  HASH_DATA *Data;
  HASH_DATA *Temp;

  //
  // Standard backtracking method to resolve problem.
  // To check duplicated item, using hash table to do this.
  // Using third party hash table to do it
  //
  t = NULL;
  BaseSize = 0x20;
  ReturnBuffer       = malloc (BaseSize * sizeof (int **));
  *returnColumnSizes = malloc (BaseSize * sizeof (int));
  Record             = malloc (BaseSize * sizeof (int));
  UsedSize           = 0;
  FindSubSequencesHelper (nums, numsSize, 0, Record, 0, &ReturnBuffer, returnColumnSizes, &UsedSize, &BaseSize);
  *returnSize = UsedSize;

  free (Record);
  HASH_ITER(hh, t, Data, Temp) {
    HASH_DEL(t, Data);
    free(Data);
  }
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
//
// Input: nums = [4,6,7,7]
// Output: [[4,6],[4,6,7],[4,6,7,7],[4,7],[4,7,7],[6,7],[6,7,7],[7,7]]
// Example 2:
//
// Input: nums = [4,4,3,2,1]
// Output: [[4,4]]
//
void
main (
  void
  )
{
  int Nums1[4] = {4,6,7,7};
  int Nums2[5] = {4,4,3,2,1};
  int Nums3[7] = {7,8, 9, 3,4,11, 2};
  int **ReturnBuffer;
  int ReturnSize;
  int *ReturnColSize;

  ReturnBuffer = findSubsequences (Nums1, 4, &ReturnSize, &ReturnColSize);
  PrintDoulbePointer (ReturnBuffer, ReturnSize, ReturnColSize);
  ReturnBuffer = findSubsequences (Nums2, 5, &ReturnSize, &ReturnColSize);
  PrintDoulbePointer (ReturnBuffer, ReturnSize, ReturnColSize);
  ReturnBuffer = findSubsequences (Nums3, 7, &ReturnSize, &ReturnColSize);
  PrintDoulbePointer (ReturnBuffer, ReturnSize, ReturnColSize);

}



