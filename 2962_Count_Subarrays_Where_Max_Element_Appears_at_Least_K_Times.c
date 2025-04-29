#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

typedef struct {
  int            Id;
  int            Count;
  UT_hash_handle hh;
} HASH_DATA;

HASH_DATA    *t;

HASH_DATA *FindValue (int Value) {
    HASH_DATA     *Data;
    HASH_FIND_INT(t, &Value, Data);
    return Data;
}

HASH_DATA * AddValue (int Value) {

  if(FindValue(Value) == NULL){
     HASH_DATA *Data = (HASH_DATA *)malloc (sizeof(HASH_DATA));
     Data->Id    = Value;
     Data->Count = 0;
     HASH_ADD_INT(t, Id, Data);
     return Data;
  }
  return NULL;
}

void FreeHash (void) {
  HASH_DATA   *Data;
  HASH_DATA   *Temp;

  HASH_ITER(hh, t, Data, Temp) {
    HASH_DEL(t, Data);
    free(Data);
  }
}
//
// Refer to https://leetcode.com/problems/count-the-number-of-good-subarrays/solutions/3052887/c-solution-sliding-window/?envType=daily-question&envId=2025-04-16
// to use sliding window to resolve this problem.
//
//
// Given an integer array nums and an integer k, return the number of good subarrays of nums.
//
// A subarray arr is good if there are at least k pairs of indices (i, j) such that i < j and arr[i] == arr[j].
//
// A subarray is a contiguous non-empty sequence of elements within an array.
//
// Constraints:
//
// 1 <= nums.length <= 10^5
// 1 <= nums[i], k <= 10^9
//
// Runtime  119   ms  Beats  100.00%
// Memory   48.60 MB  Beats  100.00%
//
//
long long countGood(int* nums, int numsSize, int k) {
  long long   Result;
  int         Count;
  int         Start;
  int         Current;
  HASH_DATA   *Data;
  int         Index;

  //
  //  The idea is based on two observation:
  //  1, If a subarray is considered good, all the subarrays containing it will be considered good (because the pair count will increase)
  //  2, If a subarray is not good, all of its subarrays will not be good (the pair count will get smaller)
  //
  t      = NULL;

  Result  = 0;
  Start   = 0;
  Current = 0;
  for (Index = 0; Index < numsSize; Index++) {
    //
    // 1. Count how many same value in the subarray. (Count in the Data)
    // 2. Count how many pairs in the subarray currently (as Current)
    //
    Data = FindValue (nums[Index]);
    if (Data == NULL) {
      Data = AddValue (nums[Index]);
    }
    Current += Data->Count;
    Data->Count++;

    while (Current >= k) {
      //
      // Using policy one to add how many sub-array
      //
      Result += (long long)(numsSize - Index);
      //
      // Using sliding widow to move start to next index.
      // Need decrease Count by 1 and decrease Current by Count
      //
      Data = FindValue (nums[Start]);
      Data->Count--;
      Current -= Data->Count;
      Start++;
    }
  }

  return Result;
}
//
// You are given an integer array nums and a positive integer k.
//
// Return the number of subarrays where the maximum element of nums appears at least k times in that subarray.
//
// A subarray is a contiguous sequence of elements within an array.
//
// Constraints:
//
// 1 <= nums.length <= 10^5
// 1 <= nums[i] <= 10^6
// 1 <= k <= 10^5
//
long long countSubarrays(int* nums, int numsSize, int k) {
  int           Max;
  int           MaxCnt;
  long long     Result;
  int           Index;
  int           Left;
  int           Right;

  //
  // Using sliding window to implement solution.
  //
  Max = 0;
  for (Index = 0; Index < numsSize; Index++) {
    if (Max < nums[Index]) {
      Max = nums[Index];
    }
  }
  MaxCnt = 0;
  Result = 0;
  for (Left = 0, Right = 0; Right < numsSize; Right++) {
    if (nums[Right] == Max) {
      MaxCnt++;
    }
    while (MaxCnt >= k) {
      Result += numsSize - Right;
      if (nums[Left] == Max) {
        MaxCnt--;
      }
      Left++;
    }
  }
  return Result;
}


int
main (
  void
  )
{
  long long   Result;
  int         Logs1[5] =   {1,3,2,3,3};
  int         Logs2[4] =   {1,4,2,1};
  //
  //  Example 1:
  //
  //  Input: nums = [1,3,2,3,3], k = 2
  //  Output: 6
  //  Explanation: The subarrays that contain the element 3 at least 2 times are: [1,3,2,3], [1,3,2,3,3], [3,2,3], [3,2,3,3], [2,3,3] and [3,3].
  //  Example 2:
  //
  //  Input: nums = [1,4,2,1], k = 3
  //  Output: 0
  //  Explanation: No subarray contains the element 4 at least 3 times.
  //
  printf ("\n\n");

  Result = countSubarrays (Logs1, sizeof (Logs1) / sizeof (int), 2);
  if (Result == 6) {
    printf ("The countSubarrays is 6 and result is passed.\n");
  } else {
    printf ("The countSubarrays is 6 but the result is %lld so it is failed.\n", Result);
  }

  Result = countSubarrays (Logs2, sizeof (Logs2) / sizeof (int), 3);
  if (Result == 0) {
    printf ("The countSubarrays is 0 and result is passed.\n");
  } else {
    printf ("The countSubarrays is 0 but the result is %lld so it is failed.\n", Result);
  }


}