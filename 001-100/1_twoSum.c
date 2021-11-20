#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "uthash.h"

#if 0
int* twoSum(int* nums, int numsSize, int target, int* returnSize){
    int Index1;
    int Index2;
    int *ReturnArray;

    if (nums == NULL || numsSize < 2 || returnSize == NULL) {
      return NULL;
    }
    for (Index1 = 0; Index1 < numsSize - 1; Index1++) {
        for (Index2 = Index1 + 1; Index2 < numsSize; Index2++) {
            if (nums[Index1] + nums[Index2] == target) {
                ReturnArray = (int *) malloc (sizeof (int) * 2);
                if (ReturnArray == NULL) {
                    return NULL;
                }
                ReturnArray [0] = Index1;
                ReturnArray [1] = Index2;
                *returnSize = sizeof (int) * 2;
                return ReturnArray;
            }

        }
    }
    *returnSize = 0;
    return NULL;
}
#endif
#if 0
//
//Runtime: 84 ms
//Memory Usage: 6.4 MB
//
int* twoSum(int* nums, int numsSize, int target, int* returnSize){
  int Index1;
  int Index2;
  int *ReturnArray;

  ReturnArray = (int *) malloc (sizeof (int) * 2);
  *returnSize = 2;
  for (Index1 = 0; Index1 < numsSize - 1; Index1++) {
    for (Index2 = Index1 + 1; Index2 < numsSize; Index2++) {
      if (nums[Index1] + nums[Index2] == target) {
          ReturnArray [0] = Index1;
          ReturnArray [1] = Index2;
          return ReturnArray;
      }
    }
  }
  return ReturnArray;
}
#endif
#if 1
typedef struct {
  int            Id;
  int            Index;
  UT_hash_handle hh;
} HASH_DATA;

HASH_DATA    *t;

HASH_DATA *FindValue (int Value, int *Index) {
    HASH_DATA     *Data;
    HASH_FIND_INT(t, &Value, Data);
    if (Data != NULL) {
      *Index = Data->Index;
    }
    return Data;
}


void AddValue (int Value, int Index) {
  int Index2;
  if(FindValue(Value, &Index2) == NULL){
     HASH_DATA *Data = (HASH_DATA *)malloc (sizeof(HASH_DATA));
     Data->Id    = Value;
     Data->Index = Index;
     HASH_ADD_INT(t, Id, Data);
  }
}
//
// Runtime: 8 ms
// Memory Usage: 7.6 MB
//
int* twoSum(int* nums, int numsSize, int target, int* returnSize){
  int Index1;
  int Index2;
  int Diff;
  int *ReturnArray;

  t = NULL;
  ReturnArray = (int *) malloc (sizeof (int) * 2);
  *returnSize = 2;
  for (Index1 = 0; Index1 < numsSize; Index1++) {
    Diff = target - nums[Index1];
    if (FindValue (Diff, &Index2) != NULL) {
//      printf ("Index2 is %d and Index1 is %d\n", Index2, Index1);
      ReturnArray [0] = Index2;
      ReturnArray [1] = Index1;
      return ReturnArray;
    }
    AddValue (nums[Index1], Index1);
  }
  return ReturnArray;
}
#endif
int
main (
  void
  )
{
   int   ReturnSize;
   int   *ReturnArray;
   int   nums[4] = {2,7,11,15};
   int   nums2[3] = {3,2,4};
   int   nums3[2] = {3,3};

   ReturnArray = twoSum (nums, 4, 9, &ReturnSize);
   if (ReturnArray == NULL) {
     printf ("The Value is not found\n");
   } else {
     printf ("The Value is %d and %d\n", nums[ReturnArray[0]], nums[ReturnArray[1]]);
   }

   ReturnArray = twoSum (nums2, 3, 6, &ReturnSize);
   if (ReturnArray == NULL) {
     printf ("The Value is not found\n");
   } else {
     printf ("The Value is %d and %d\n", nums2[ReturnArray[0]], nums2[ReturnArray[1]]);
   }

   ReturnArray = twoSum (nums3, 2, 6, &ReturnSize);
   if (ReturnArray == NULL) {
     printf ("The Value is not found\n");
   } else {
     printf ("The Value is %d and %d\n", nums3[ReturnArray[0]], nums3[ReturnArray[1]]);
   }
   return 0;
}