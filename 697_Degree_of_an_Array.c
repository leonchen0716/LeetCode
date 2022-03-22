#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <limits.h>
#include "uthash.h"

#if 0

typedef struct {
  int            Id;
  int            Count;
  int            Start;
  int            End;
  UT_hash_handle hh;
} HASH_DATA;

HASH_DATA    *t;

HASH_DATA *FindValue (int Value) {
    HASH_DATA     *Data;
    HASH_FIND_INT(t, &Value, Data);
    return Data;
}


void AddValue (int Value, int Index) {

  HASH_DATA *Data = (HASH_DATA *)malloc (sizeof(HASH_DATA));

  Data->Id    = Value;
  Data->Count = 1;
  Data->Start = Index;
  Data->End   = Index;
  HASH_ADD_INT(t, Id, Data);
}

//void FreeHash (void) {
//  HASH_DATA   *Data;
//  HASH_DATA   *Temp;
//
//  HASH_ITER(hh, t, Data, Temp) {
//    HASH_DEL(t, Data);
//    free(Data);
//  }
//}

//
// Given a non-empty array of non-negative integers nums, the degree of this array is defined as the
// maximum frequency of any one of its elements.
//
// Your task is to find the smallest possible length of a (contiguous) subarray of nums, that has
// the same degree as nums.
//
// Runtime: 39 ms
// Memory Usage: 9.7 MB
//
int findShortestSubArray(int* nums, int numsSize){
  int           Index;
  HASH_DATA     *HashData;
  HASH_DATA     *Temp;
  int           Value;
  int           MaxCount;
  int           MinLen;

  //
  // Using hash table is overskill and it is not a method.
  //
  t = NULL;
  MaxCount = 1;
  Value    = 0;
  MinLen   = INT_MAX;
  for (Index = 0; Index < numsSize; Index++) {
    HashData = FindValue (nums[Index]);
    if (HashData == NULL) {
      AddValue (nums[Index], Index);
    } else {
      HashData->Count++;
      if (MaxCount < HashData->Count) {
        MaxCount = HashData->Count;
      }
       HashData->End = Index;
    }
  }
  if (MaxCount == 1) {
    return 1;
  }
  HASH_ITER(hh, t, HashData, Temp) {
    if (HashData->Count == MaxCount) {
      if (MinLen > HashData->End - HashData->Start + 1) {
        MinLen = HashData->End - HashData->Start + 1;
      }
    }
  }
  return MinLen;
}
#endif
#if 0
int GetLen (int* nums, int numsSize, int Value) {
  int  Index;
  int  Start;
  int  End;

  for (Index = 0; Index < numsSize; Index++) {
    if (nums[Index] == Value) {
      Start = Index;
      break;
    }
  }
  for (;Index < numsSize; Index++) {
    if (nums[Index] == Value) {
      End = Index;
    }
  }
  return End - Start + 1;
}
//
// Given a non-empty array of non-negative integers nums, the degree of this array is defined as the
// maximum frequency of any one of its elements.
//
// Your task is to find the smallest possible length of a (contiguous) subarray of nums, that has
// the same degree as nums.
//
// Runtime: 45 ms
// Memory Usage: 11.1 MB
//
int findShortestSubArray(int* nums, int numsSize){
  int   *Record;
  int   MaxCount;
  int   Index;
  int   Len;
  int   MinLen;

  //
  // How to improve?
  //
  Record = calloc (50000, sizeof (int));

  MaxCount = 0;
  for (Index = 0; Index < numsSize; Index++) {
    Record[nums[Index]]++;
    if (MaxCount < Record[nums[Index]]) {
      MaxCount = Record[nums[Index]];
    }
  }
  if (MaxCount == 1) {
    return 1;
  }
  MinLen = INT_MAX;
  for (Index = 0; Index < 50000; Index++) {
    if (Record[Index] == MaxCount) {
      Len = GetLen (nums, numsSize, Index);
      if (Len < MinLen) {
        MinLen = Len;
      }
    }
  }
  free (Record);
  return MinLen;
}
#endif

int GetLen (int* nums, int numsSize, int Value) {
  int  Index;
  int  Start;
  int  End;

  for (Index = 0; Index < numsSize; Index++) {
    if (nums[Index] == Value) {
      Start = Index;
      break;
    }
  }
  for (;Index < numsSize; Index++) {
    if (nums[Index] == Value) {
      End = Index;
    }
  }
  return End - Start + 1;
}

//
// Given a non-empty array of non-negative integers nums, the degree of this array is defined as the
// maximum frequency of any one of its elements.
//
// Your task is to find the smallest possible length of a (contiguous) subarray of nums, that has
// the same degree as nums.
//
// Runtime: 24 ms
// Memory Usage: 8.5 MB
//
int findShortestSubArray(int* nums, int numsSize){
  int   *Record;
  int   MaxCount;
  int   Index;
  int   Len;
  int   MinLen;
  int   MaxValue;


  //
  // How to improve?
  // Get max value to determine how large bucket do we need.
  // This action can reduce memory usage and improve performance.
  //
  MaxValue = 0;
  for (Index = 0; Index < numsSize; Index++) {
    if (MaxValue < nums[Index]) {
      MaxValue = nums[Index];
    }
  }
  Record = calloc (MaxValue + 1, sizeof (int));

  MaxCount = 0;
  for (Index = 0; Index < numsSize; Index++) {
    Record[nums[Index]]++;
    if (MaxCount < Record[nums[Index]]) {
      MaxCount = Record[nums[Index]];
    }
  }
  if (MaxCount == 1) {
    return 1;
  }
  MinLen = INT_MAX;
  for (Index = 0; Index < MaxValue + 1; Index++) {
    if (Record[Index] == MaxCount) {
      Len = GetLen (nums, numsSize, Index);
      if (Len < MinLen) {
        MinLen = Len;
      }
    }
  }
  free (Record);
  return MinLen;
}

//
// Example 1:
//
// Input: nums = [1,2,2,3,1]
// Output: 2
// Explanation:
// The input array has a degree of 2 because both elements 1 and 2 appear twice.
// Of the subarrays that have the same degree:
// [1, 2, 2, 3, 1], [1, 2, 2, 3], [2, 2, 3, 1], [1, 2, 2], [2, 2, 3], [2, 2]
// The shortest length is 2. So return 2.
// Example 2:
//
// Input: nums = [1,2,2,3,1,4,2]
// Output: 6
// Explanation:
// The degree is 3 because the element 2 is repeated 3 times.
// So [2,2,3,1,4,2] is the shortest subarray, therefore returning 6.
//
void
main (
  void
  )
{
  int Nums1[] = {1,2,2,3,1};
  int Nums2[] = {1,2,2,3,1,4,2};
  int Nums3[] = {1,2,7,3,7,4,6};

  printf ("The findShortestSubArray is %d\n", findShortestSubArray (Nums1, 5));
  printf ("The findShortestSubArray is %d\n", findShortestSubArray (Nums2, 7));
  printf ("The findShortestSubArray is %d\n", findShortestSubArray (Nums3, 7));
}


