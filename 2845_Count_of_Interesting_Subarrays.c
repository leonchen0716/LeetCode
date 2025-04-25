#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"


void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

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
//long long countGood(int* nums, int numsSize, int k) {
//  long long   Result;
//  int         Count;
//  int         Start;
//  int         Current;
//  HASH_DATA   *Data;
//  int         Index;
//
//  //
//  //  The idea is based on two observation:
//  //  1, If a subarray is considered good, all the subarrays containing it will be considered good (because the pair count will increase)
//  //  2, If a subarray is not good, all of its subarrays will not be good (the pair count will get smaller)
//  //
//  t      = NULL;
//
//  Result  = 0;
//  Start   = 0;
//  Current = 0;
//  for (Index = 0; Index < numsSize; Index++) {
//    //
//    // 1. Count how many same value in the subarray. (Count in the Data)
//    // 2. Count how many pairs in the subarray currently (as Current)
//    //
//    Data = FindValue (nums[Index]);
//    if (Data == NULL) {
//      Data = AddValue (nums[Index]);
//    }
//    Current += Data->Count;
//    Data->Count++;
//
//    while (Current >= k) {
//      //
//      // Using policy one to add how many sub-array
//      //
//      Result += (long long)(numsSize - Index);
//      //
//      // Using sliding widow to move start to next index.
//      // Need decrease Count by 1 and decrease Current by Count
//      //
//      Data = FindValue (nums[Start]);
//      Data->Count--;
//      Current -= Data->Count;
//      Start++;
//    }
//  }
//
//  return Result;
//}
//
// You are given a 0-indexed integer array nums, an integer modulo, and an integer k.
//
// Your task is to find the count of subarrays that are interesting.
//
// A subarray nums[l..r] is interesting if the following condition holds:
//
// Let cnt be the number of indices i in the range [l, r] such that nums[i] % modulo == k. Then, cnt % modulo == k.
// Return an integer denoting the count of interesting subarrays.
//
// Note: A subarray is a contiguous non-empty sequence of elements within an array.
//
// Constraints:
//
// 1 <= nums.length <= 10^5
// 1 <= nums[i] <= 10^9
// 1 <= modulo <= 10^9
// 0 <= k < modulo
//
// check solution from
// https://leetcode.com/problems/count-of-interesting-subarrays/solutions/3995124/c-count-subarrays-with-sum-mod-k-easy-ex-6vso/
// and
// https://leetcode.com/problems/subarray-sums-divisible-by-k/solutions/413234/whiteboard-explanation/ (for 974. Subarray Sums Divisible by K)
//
//
// Runtime 97    ms    Beats  100.00%
// Memory  33.50 MB    Beats  75.00%
//
long long countInterestingSubarrays(int* nums, int numsSize, int modulo, int k) {
  long long   Result;
  int         Total;
  int         ModValue;
  int         Find;
  HASH_DATA   *Data;
  int         Index;
  //
  // for example: (modulo is 3 and k is 2)
  // from
  // [1, 2, 4, 5, 8, 5, 11, 7, 14, 4]
  // to
  // [0, 1, 0, 1, 1, 1, 1, 0, 1, 0]
  //
  // Total is 17.
  // 0 - 3, 0 - 6, 0 - 7 is for ModValue == k (3)
  // For "Result += (long long)Data->Count;"
  // 1 - 3 (Find is 0)
  // 2 - 4, 3 - 4 (Find is 1)
  // 4 - 5 (Find is 2)
  // 1 - 6, 5 - 6 (Find is 0)
  // 1 - 7, 5 - 7 (Find is 0)
  // 2 - 8, 3 - 8, 6 - 8 (Find is 1)
  // 2 - 9, 3 - 9, 6 - 9 (Find is 1)
  //
  for (Index = 0; Index < numsSize; Index++) {
    if (nums[Index] % modulo == k) {
      nums[Index] = 1;
    } else {
      nums[Index] = 0;
    }
  }

  t      = NULL;
  Result = 0;
  Total  = 0;
  for (Index = 0; Index < numsSize; Index++) {
    Total += nums[Index];
    ModValue = Total % modulo;
    if (ModValue == k) {
      Result++;
    }
    Find = ModValue - k;
    if (Find < 0) {
      Find += modulo;
    }

    Data = FindValue (Find);
    if (Data != NULL) {
      Result += (long long)Data->Count;
    }

    Data = FindValue (ModValue);
    if (Data == NULL) {
      Data = AddValue (ModValue);
    }
    Data->Count++;

  }
  return Result;
}

int
main (
  void
  )
{
  long long   Result;
  int         Logs1[3] =   {3,2,4};
  int         Logs2[4] =   {3,1,9,6};
  int         Logs3[10] =   {1, 2, 4, 5, 8, 5, 11, 7, 14, 4};
  //
  // Example 1:
  //
  // Input: nums = [3,2,4], modulo = 2, k = 1
  // Output: 3
  // Explanation: In this example the interesting subarrays are:
  // The subarray nums[0..0] which is [3].
  // - There is only one index, i = 0, in the range [0, 0] that satisfies nums[i] % modulo == k.
  // - Hence, cnt = 1 and cnt % modulo == k.
  // The subarray nums[0..1] which is [3,2].
  // - There is only one index, i = 0, in the range [0, 1] that satisfies nums[i] % modulo == k.
  // - Hence, cnt = 1 and cnt % modulo == k.
  // The subarray nums[0..2] which is [3,2,4].
  // - There is only one index, i = 0, in the range [0, 2] that satisfies nums[i] % modulo == k.
  // - Hence, cnt = 1 and cnt % modulo == k.
  // It can be shown that there are no other interesting subarrays. So, the answer is 3.
  // Example 2:
  //
  // Input: nums = [3,1,9,6], modulo = 3, k = 0
  // Output: 2
  // Explanation: In this example the interesting subarrays are:
  // The subarray nums[0..3] which is [3,1,9,6].
  // - There are three indices, i = 0, 2, 3, in the range [0, 3] that satisfy nums[i] % modulo == k.
  // - Hence, cnt = 3 and cnt % modulo == k.
  // The subarray nums[1..1] which is [1].
  // - There is no index, i, in the range [1, 1] that satisfies nums[i] % modulo == k.
  // - Hence, cnt = 0 and cnt % modulo == k.
  // It can be shown that there are no other interesting subarrays. So, the answer is 2.
  //
  printf ("\n\n");

  Result = countInterestingSubarrays (Logs1, sizeof (Logs1) / sizeof (int), 2, 1);
  if (Result == 3) {
    printf ("The countGood is 3 and result is passed.\n");
  } else {
    printf ("The countGood is 3 but the result is %lld so it is failed.\n", Result);
  }

  Result = countInterestingSubarrays (Logs2, sizeof (Logs2) / sizeof (int), 3, 0);
  if (Result == 2) {
    printf ("The countGood is 2 and result is passed.\n");
  } else {
    printf ("The countGood is 2 but the result is %lld so it is failed.\n", Result);
  }

   Result = countInterestingSubarrays (Logs3, sizeof (Logs3) / sizeof (int), 3, 2);
  if (Result == 17) {
    printf ("The countGood is 17 and result is passed.\n");
  } else {
    printf ("The countGood is 17 but the result is %lld so it is failed.\n", Result);
  }

}