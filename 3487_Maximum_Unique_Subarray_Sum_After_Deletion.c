#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

//
// You are given an integer array nums.
//
// You are allowed to delete any number of elements from nums without making it empty.
// After performing the deletions, select a subarray of nums such that:
//
// All elements in the subarray are unique.
// The sum of the elements in the subarray is maximized.
// Return the maximum sum of such a subarray.
//
// Constraints:
//
// 1 <= nums.length <= 100
// -100 <= nums[i] <= 100
//
// Runtime  0    ms  Beats  100.00%
// Memory   9.38 MB  Beats  50.00%
//
int maxSum(int* nums, int numsSize) {
  int  Result;
  int  Max;
  int  Record[101] = {0};
  int  Index;

  //
  // There three major contrains in this problem.
  // 1.All elements in the subarray are unique.
  // 2.The sum of the elements in the subarray is maximized.
  // 3.The subarry cannot be empty.
  //
  // The idea is:
  // 1. Add all of unique values are lager than 0 once.
  // 2. If no any value is lager than 0 use the maximum value to make
  //    sure this subarray is not empty.
  //
  Max    = INT_MIN;
  Result = 0;
  for (Index = 0; Index < numsSize; Index++) {
    if (Max < nums[Index]) {
      Max = nums[Index];
    }
    if (nums[Index] > 0 && Record[nums[Index]] == 0) {
      Record[nums[Index]]++;
      Result += nums[Index];
    }
  }
  if (Max <= 0) {
    return Max;
  }
  return Result;
}

int
main (
  void
  )
{
  int  nums1[] = {1,2,3,4,5};
  int  nums2[] = {1,1,0,1,1};
  int  nums3[] = {1,2,-1,-2,1,0,-1};
  int  Result;
  //
  //Example 1:
  //
  //Input: nums = [1,2,3,4,5]
  //
  //Output: 15
  //
  //Explanation:
  //
  //Select the entire array without deleting any element to obtain the maximum sum.
  //
  //Example 2:
  //
  //Input: nums = [1,1,0,1,1]
  //
  //Output: 1
  //
  //Explanation:
  //
  //Delete the element nums[0] == 1, nums[1] == 1, nums[2] == 0, and nums[3] == 1. Select the entire array [1] to obtain the maximum sum.
  //
  //Example 3:
  //
  //Input: nums = [1,2,-1,-2,1,0,-1]
  //
  //Output: 3
  //
  //Explanation:
  //
  //Delete the elements nums[2] == -1 and nums[3] == -2, and select the subarray [2, 1] from [1, 2, 1, 0, -1] to obtain the maximum sum.
  //
  printf ("\n\n");




  Result = maxSum (nums1, sizeof (nums1) / sizeof (int));
  if (Result == 15) {
    printf ("The test reuslt is passed and the result is %d.\n", Result);
  } else {
    printf ("The test result is failed. The expected value is %d but the value is %d\n", 15, Result);
  }

  Result = maxSum (nums2, sizeof (nums2) / sizeof (int));
  if (Result == 1) {
    printf ("The test reuslt is passed and the result is %d.\n", Result);
  } else {
    printf ("The test result is failed. The expected value is %d but the value is %d\n", 1, Result);
  }


  Result = maxSum (nums3, sizeof (nums3) / sizeof (int));
  if (Result == 3) {
    printf ("The test reuslt is passed and the result is %d.\n", Result);
  } else {
    printf ("The test result is failed. The expected value is %d but the value is %d\n", 3, Result);
  }


  return 0;
}