#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

#if 0
//
// You are given an integer array nums of size n.
//
// Consider a non-empty subarray from nums that has the maximum possible bitwise AND.
//
// In other words, let k be the maximum value of the bitwise AND of any subarray of nums. Then,
// only subarrays with a bitwise AND equal to k should be considered.
//
// Return the length of the longest such subarray.
//
// The bitwise AND of an array is the bitwise AND of all the numbers in it.
//
// A subarray is a contiguous sequence of elements within an array.
//
// Constraints:
//
// 1 <= nums.length <= 10^5
// 1 <= nums[i] <= 10^6
// Runtime  4     ms  Beats  10.91%
// Memory   16.33 MB  Beats  40.00%
//
int longestSubarray(int* nums, int numsSize) {
  //
  // In fact, I think the question should be the max of repeated max number.
  //
  int  Max;
  int  MaxCnt;
  int  Cnt;
  int  Index;

  Max = 0;
  for (Index = 0; Index < numsSize; Index++) {
    if (Max < nums[Index]) {
      Max = nums[Index];
    }
  }
  Cnt    = 0;
  MaxCnt = 0;
  for (Index = 0; Index < numsSize; Index++) {
    if (Max == nums[Index]) {
      Cnt++;
      if (MaxCnt < Cnt) {
        MaxCnt = Cnt;
      }
    } else {
      Cnt = 0;
    }
  }
  return MaxCnt;
}
#endif
//
// You are given an integer array nums of size n.
//
// Consider a non-empty subarray from nums that has the maximum possible bitwise AND.
//
// In other words, let k be the maximum value of the bitwise AND of any subarray of nums. Then,
// only subarrays with a bitwise AND equal to k should be considered.
//
// Return the length of the longest such subarray.
//
// The bitwise AND of an array is the bitwise AND of all the numbers in it.
//
// A subarray is a contiguous sequence of elements within an array.
//
// Constraints:
//
// 1 <= nums.length <= 10^5
// 1 <= nums[i] <= 10^6
// Runtime 0     ms  Beats  100.00%
// Memory  16.36 MB  Beats  40.00%
//
int longestSubarray(int* nums, int numsSize) {
  //
  // In fact, I think the question should be the max of repeated max number.
  // Simplify the code to one loop
  //
  int  Max;
  int  MaxCnt;
  int  Cnt;
  int  Index;

  Max    = 0;
  Cnt    = 0;
  MaxCnt = 0;
  for (Index = 0; Index < numsSize; Index++) {
    if (Max == nums[Index]) {
      Cnt++;
    } else if (Max > nums[Index]) {
      Cnt = 0;
    } else {
      Max = nums[Index];
      Cnt = 1;
      MaxCnt = 1;
    }
    if (MaxCnt < Cnt) {
      MaxCnt = Cnt;
    }
  }
  return MaxCnt;
}

int
main (
  void
  )
{
  int  nums1[] = {1,2,3,3,2,2};
  int  nums2[] = {1,2,3,4};
  int  Result;
  //
  // Example 1:
  //
  // Input: nums = [1,2,3,3,2,2]
  // Output: 2
  // Explanation:
  // The maximum possible bitwise AND of a subarray is 3.
  // The longest subarray with that value is [3,3], so we return 2.
  // Example 2:
  //
  // Input: nums = [1,2,3,4]
  // Output: 1
  // Explanation:
  // The maximum possible bitwise AND of a subarray is 4.
  // The longest subarray with that value is [4], so we return 1.
  //
  printf ("\n\n");




  Result = longestSubarray (nums1, sizeof (nums1) / sizeof (int));
  if (Result == 2) {
    printf ("The test reuslt is passed and the result is %d.\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 2, Result);
  }

  Result = longestSubarray (nums2, sizeof (nums2) / sizeof (int));
  if (Result == 1) {
    printf ("The test reuslt is passed and the result is %d.\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 1, Result);
  }

  return 0;
}