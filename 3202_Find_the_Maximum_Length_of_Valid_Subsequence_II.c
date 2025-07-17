#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"
//
// You are given an integer array nums and a positive integer k.
// A subsequence sub of nums with length x is called valid if it satisfies:
//
// (sub[0] + sub[1]) % k == (sub[1] + sub[2]) % k == ... == (sub[x - 2] + sub[x - 1]) % k.
// Return the length of the longest valid subsequence of nums.
//
// Constraints:
//
// 2 <= nums.length <= 10^3
// 1 <= nums[i] <= 10^7
// 1 <= k <= 10^3
//
int maximumLength(int* nums, int numsSize, int k) {
  int   **Dp;
  int   Max;
  int   Index;
  int   Mod;
  int   CurNum;
  int   PreNum;
  //
  // I think we can use DP to resovle this problem but I could come out solution for this.
  // refer to https://leetcode.com/problems/find-the-maximum-length-of-valid-subsequence-ii/solutions/5389322/yes-its-a-2d-dp-by-jay_1410-mm3a/
  //
  // Using k * k 2-dimension array to record the number of remaing from 0 - (k - 1) in colum.
  //                                  record the Current Number in Row. It is (Current Num % k). When Index is i Current Number is nums[i]
  // (CurNum + PreNum) % k == Mod
  // so PreNum = (Mod - CurNum + k) % Mod
  //
  // i from 0 to numsSize - 1
  //   Mode from 0 to k -1.
  // Dp[CurNum][Mod] = 1 + Dp[PreNum][Mod]
  // Get the Max value in it.
  //

  Dp = malloc (k * sizeof (int *));
  for (Index = 0; Index < k; Index++) {
    Dp[Index] = calloc (k, sizeof (int));
  }

  Max = 0;
  for (Index = 0; Index < numsSize; Index++) {
    for (Mod = 0; Mod < k; Mod++) {
      CurNum = nums[Index] % k;
      PreNum = (Mod - CurNum + k) % k;
      Dp[CurNum][Mod] = 1 + Dp[PreNum][Mod];
      if (Max < Dp[CurNum][Mod]) {
        Max = Dp[CurNum][Mod];
      }
    }
  }

  return Max;
}

int
main (
  void
  )
{
  int    nums1[] = {1,2,3,4,5};
  int    nums2[] = {1,4,2,3,1,4};
  int    Result;
  //
  //
  // Example 1:
  //
  // Input: nums = [1,2,3,4,5], k = 2
  //
  // Output: 5
  //
  // Explanation:
  //
  // The longest valid subsequence is [1, 2, 3, 4, 5].
  //
  // Example 2:
  //
  // Input: nums = [1,4,2,3,1,4], k = 3
  //
  // Output: 4
  //
  // Explanation:
  //
  // The longest valid subsequence is [1, 4, 1, 4].
  //

  printf ("\n\n");




  Result = maximumLength (nums1, sizeof (nums1) / sizeof (int), 2);
  if (Result == 5) {
    printf ("The test reuslt is passed and the retusn is %d.\n", Result);
  } else {
    printf ("The test result is failed. The expected value is %d but the value is %d\n", 5, Result);
  }

  Result = maximumLength (nums2, sizeof (nums2) / sizeof (int), 3);
  if (Result == 4) {
    printf ("The test reuslt is passed and the retusn is %d.\n", Result);
  } else {
    printf ("The test result is failed. The expected value is %d but the value is %d\n", 4, Result);
  }

  return 0;
}