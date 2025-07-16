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
// You are given an integer array nums.
// A subsequence sub of nums with length x is called valid if it satisfies:
//
// (sub[0] + sub[1]) % 2 == (sub[1] + sub[2]) % 2 == ... == (sub[x - 2] + sub[x - 1]) % 2.
// Return the length of the longest valid subsequence of nums.
//
// A subsequence is an array that can be derived from another array by deleting some or no elements
// without changing the order of the remaining elements.
//
// Constraints:
//
// 2 <= nums.length <= 2 * 10^5
// 1 <= nums[i] <= 10^7
//
// Runtime 4     ms Beats  57.14%
// Memory  20.34 MB Beats  42.86%
//
int maximumLength(int* nums, int numsSize) {
  int   Index;
  int   Cnt;
  int   MaxCnt;
  bool  Odd;

  //
  // As first glance, I think I should use DP to resovle this problem.
  // However, I notice it is %2 so it only has two result 0 or 1.
  // We can only focuse on these two cases to check.
  //

  //
  // Check 1 case first.
  //
  Cnt = 1;
  Odd = nums[0] & 1;
  for (Index = 1; Index < numsSize; Index++) {
    if (Odd && (nums[Index] & 1) == 0) {
      Cnt++;
      Odd = false;
    } else if (!Odd && (nums[Index] & 1) == 1) {
      Cnt++;
      Odd = true;
    }
  }
  MaxCnt = Cnt;
  //
  // Check 0 case:
  // Two possible cases:
  // all of values are odd or all of values are even.
  //
  Odd = nums[0] & 1;
  Cnt = 1;
  for (Index = 1; Index < numsSize; Index++) {
    if (Odd && (nums[Index] & 1) == 1) {
      Cnt++;
    } else if (!Odd && (nums[Index] & 1) == 0) {
      Cnt++;
    }
  }

  //
  // Calculate MaxCnt
  //
  if (numsSize - Cnt > Cnt) {
    Cnt = numsSize - Cnt;
  }
  if (Cnt > MaxCnt) {
    MaxCnt = Cnt;
  }


  return MaxCnt;
}
#endif

#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))

//
// You are given an integer array nums.
// A subsequence sub of nums with length x is called valid if it satisfies:
//
// (sub[0] + sub[1]) % 2 == (sub[1] + sub[2]) % 2 == ... == (sub[x - 2] + sub[x - 1]) % 2.
// Return the length of the longest valid subsequence of nums.
//
// A subsequence is an array that can be derived from another array by deleting some or no elements
// without changing the order of the remaining elements.
//
// Constraints:
//
// 2 <= nums.length <= 2 * 10^5
// 1 <= nums[i] <= 10^7
//
// Runtime 4     ms Beats  57.14%
// Memory  20.34 MB Beats  42.86%
//
int maximumLength(int* nums, int numsSize) {
  int   Index;
  int   Odd;
  int   Even;
  int   Toggle;
  int   C;


  //
  // As first glance, I think I should use DP to resovle this problem.
  // However, I notice it is %2 so it only has two result 0 or 1.
  // We can only focuse on these two cases to check.
  //

  //
  // Refer to https://leetcode.com/problems/find-the-maximum-length-of-valid-subsequence-i/solutions/5389419/beats-100-explained-with-video-c-java-python-js-odd-even-toggle-parity/?envType=daily-question&envId=2025-07-16
  // the logic is getting Odd and even cnt for 0 case.
  //              getting toggle cnt for 1 case.
  //
  C      = nums[0] & 1;
  Odd    = 0;
  Even   = 0;
  Toggle = 0;

  for (Index = 0; Index < numsSize; Index++) {
    if ((nums[Index] & 1) == 0) {
      Even++;
    } else {
      Odd++;
    }
    if ((nums[Index] & 1) == C) {
      Toggle++;
      C ^= 1;
    }
  }
  return MAX (Toggle, MAX (Even, Odd));
}

int
main (
  void
  )
{
  int    nums1[] = {1,2,3,4};
  int    nums2[] = {1,2,1,1,2,1,2};
  int    nums3[] = {1,3};
  int   Result;
  //
  //Example 1:
  //
  //Input: nums = [1,2,3,4]
  //
  //Output: 4
  //
  //Explanation:
  //
  //The longest valid subsequence is [1, 2, 3, 4].
  //
  //Example 2:
  //
  //Input: nums = [1,2,1,1,2,1,2]
  //
  //Output: 6
  //
  //Explanation:
  //
  //The longest valid subsequence is [1, 2, 1, 2, 1, 2].
  //
  //Example 3:
  //
  //Input: nums = [1,3]
  //
  //Output: 2
  //
  //Explanation:
  //
  //The longest valid subsequence is [1, 3].
  //
  printf ("\n\n");




  Result = maximumLength (nums1, sizeof (nums1) / sizeof (int));
  if (Result == 4) {
    printf ("The test reuslt is passed and the retusn is %d.\n", Result);
  } else {
    printf ("The test result is failed. The expected value is %d but the value is %d\n", 4, Result);
  }

  Result = maximumLength (nums2, sizeof (nums2) / sizeof (int));
  if (Result == 6) {
    printf ("The test reuslt is passed and the retusn is %d.\n", Result);
  } else {
    printf ("The test result is failed. The expected value is %d but the value is %d\n", 6, Result);
  }

  Result = maximumLength (nums3, sizeof (nums3) / sizeof (int));
  if (Result == 2) {
    printf ("The test reuslt is passed and the retusn is %d.\n", Result);
  } else {
    printf ("The test result is failed. The expected value is %d but the value is %d\n", 2, Result);
  }

  return 0;
}