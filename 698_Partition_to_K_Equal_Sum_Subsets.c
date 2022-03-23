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
bool  mFound;

void Dfs (int* nums, int numsSize, int k, int Value, int CurVal) {
  int  Index;
  int  BackVal;

  if (mFound) {
    return;
  }
  if (k == 1) {
    mFound = true;
    return;
  }

  for (Index = 0; Index < numsSize; Index++) {
    if (nums[Index] == 0) {
      continue;
    }
    if (nums[Index] + CurVal < Value) {
      BackVal = nums[Index];
      CurVal += BackVal;
      nums[Index] = 0;
      Dfs (nums, numsSize, k, Value, CurVal);
      nums[Index] = BackVal;
      CurVal -= BackVal;
    } else if (nums[Index] + CurVal == Value) {
      BackVal = nums[Index];
      CurVal += BackVal;
      nums[Index] = 0;
      Dfs (nums, numsSize, k - 1, Value, 0, Index + 1);
      nums[Index] = BackVal;
      CurVal -= BackVal;
    }
  }
}

//
// Given an integer array nums and an integer k, return true if it is possible
// to divide this array into k non-empty subsets whose sums are all equal.
//
bool canPartitionKSubsets(int* nums, int numsSize, int k){
  int   Total;
  int   Index;
  int   Value;

  //
  // TLE: Using DFS but not memorized.
  //      Need add code to do memorized.
  //
  Total = 0;
  for (Index = 0; Index < numsSize; Index++) {
    Total += nums[Index];
  }
  if (Total % k != 0) {
    return false;
  }
  mFound = false;
  Value = Total / k;

  Dfs (nums, numsSize, k, Value, 0);

  return mFound;

}
#endif
#if 0
bool  mFound;

void Dfs (int* nums, int numsSize, int k, int Value, int CurVal, int *Record, int Start) {
  int  Index;
  int  BackVal;

  if (mFound) {
    return;
  }
  if (CurVal > Value) {
    return;
  }

  if (k == 1) {
    mFound = true;
    return;
  }
  if (CurVal == Value) {
    Dfs (nums, numsSize, k - 1, Value, 0, Record, 0);
    return;
  }

  for (Index = Start; Index < numsSize; Index++) {
    if (Record[Index] == 1) {
      continue;
    }
    Record[Index] = 1;
    Dfs (nums, numsSize, k, Value, CurVal + nums[Index], Record, Index + 1);
    if (mFound) {
      return;
    }
    Record[Index] = 0;
  }
}


//
// Given an integer array nums and an integer k, return true if it is possible
// to divide this array into k non-empty subsets whose sums are all equal.
// 159 / 159 test cases passed, but took too long.
//
bool canPartitionKSubsets(int* nums, int numsSize, int k){
  int   Total;
  int   Index;
  int   Value;
  int   *Record;

  //
  // Already improve but still cannot pass all test case.
  // 159 / 159 test cases passed, but took too long.
  //....
  Total = 0;
  for (Index = 0; Index < numsSize; Index++) {
    Total += nums[Index];
  }
  if (Total % k != 0) {
    return false;
  }
  mFound = false;
  Value = Total / k;
  Record = calloc (numsSize, sizeof (int));
  Dfs (nums, numsSize, k, Value, 0, Record, 0);

  return mFound;

}
#endif
int  mDp[65537];


int Dfs (int* nums, int numsSize, int k, int Value, int CurVal, int Mask) {
  int  Index;
  int  Ans;
  int  Temp;

  if (k == 1) {
    return 1;
  }
  if(mDp[Mask] != -1) {
    return mDp[Mask];
  }

  Ans = 0;
  for (Index = 0; Index < numsSize; Index++) {
    if(Mask & (1 << Index)) {
      continue;
    }
    if(CurVal + nums [Index] > Value) {
      break;
    }
    if (CurVal + nums [Index] == Value) {
      Mask ^= (1 << Index);
      Temp = Dfs (nums,
 numsSize, k - 1, Value, 0, Mask);
      if (Temp > Ans) {
        Ans = Temp;
      }
      Mask ^= (1 << Index);
    } else {
      Mask ^= (1 << Index);
      Temp = Dfs (nums, numsSize, k, Value, CurVal + nums [Index], Mask);
      if (Temp > Ans) {
        Ans = Temp;
      }
      Mask ^= (1 << Index);
    }
    if (Ans == 1) {
      break;
    }
  }
  return mDp[Mask] = Ans;
}

//
// Given an integer array nums and an integer k, return true if it is possible
// to divide this array into k non-empty subsets whose sums are all equal.
// 159 / 159 test cases passed, but took too long.
//
// Runtime: 17 ms
// Memory Usage: 6.1 MB
//
bool canPartitionKSubsets(int* nums, int numsSize, int k){
  int   Total;
  int   Index;
  int   Value;
  int   *Record;

  //
  // Refer to solution from https://leetcode.com/problems/partition-to-k-equal-sum-subsets/discuss/480707/C%2B%2B-DP-bit-manipulation-in-20-lines
  // It's hard to know how to implement code to memorize record.
  // Using bit map to record the result.
  // -1 uninitlaized.
  // 0  failed
  // 1  Passed
  //
  Total = 0;
  for (Index = 0; Index < numsSize; Index++) {
    Total += nums[Index];
  }
  if (Total % k != 0) {
    return false;
  }
  for (Index = 0; Index < 65537; Index++) {
    mDp[Index] = -1;
  }
  Value = Total / k;
  return Dfs (nums, numsSize, k, Value, 0, 0);
}
//
//Example 1:
//
//Input: nums = [4,3,2,3,5,2,1], k = 4
//Output: true
//Explanation: It is possible to divide it into 4 subsets (5), (1, 4), (2,3), (2,3) with equal sums.
//Example 2:
//
//Input: nums = [1,2,3,4], k = 3
//Output: false
//
void
main (
  void
  )
{
  int  Nums1[] = {4,3,2,3,5,2,1};
  int  Nums2[] = {1,2,3,4};
  int  Nums3[] = {1,1,1,1,2,2,2,2};
  int  Nums4[] = {10,12,1,2,10,7,5,19,13,1};


  printf ("canPartitionKSubsets ? %s\n", canPartitionKSubsets (Nums1, 7 , 4) ? "True" : "False");
  printf ("canPartitionKSubsets ? %s\n", canPartitionKSubsets (Nums2, 4 , 3) ? "True" : "False");
  printf ("canPartitionKSubsets ? %s\n", canPartitionKSubsets (Nums3, 8 , 4) ? "True" : "False");
  printf ("canPartitionKSubsets ? %s\n", canPartitionKSubsets (Nums4, 10 , 4) ? "True" : "False");

}


