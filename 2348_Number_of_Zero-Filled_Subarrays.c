#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

//
// Given an integer array nums, return the number of subarrays filled with 0.
//
// A subarray is a contiguous non-empty sequence of elements within an array
//
// Constraints:
//
// 1 <= nums.length <= 10^5
// -10^9 <= nums[i] <= 10^9
//
// Runtime  0     ms  Beats  100.00%
// Memory   17.54 MB  Beats  29.03%
//
long long zeroFilledSubarray(int* nums, int numsSize) {
  long long Result;
  int       Cur;
  int       Index;

  Result = 0;
  Cur    = 0;
  for (Index = 0; Index < numsSize; Index++) {
    if (nums[Index] == 0) {
      Cur++;
      Result += Cur;
    } else {
      Cur = 0;
    }
  }
  return Result;
}


int
main (
  void
  )
{
  long long  Result;
  int        nums1[] = {1,3,0,0,2,0,0,4};
  int        nums2[] = {0,0,0,2,0,0};
  int        nums3[] = {2,10,2019};
  //
  // Example 1:
  //
  // Input: nums = [1,3,0,0,2,0,0,4]
  // Output: 6
  // Explanation:
  // There are 4 occurrences of [0] as a subarray.
  // There are 2 occurrences of [0,0] as a subarray.
  // There is no occurrence of a subarray with a size more than 2 filled with 0. Therefore, we return 6.
  // Example 2:
  //
  // Input: nums = [0,0,0,2,0,0]
  // Output: 9
  // Explanation:
  // There are 5 occurrences of [0] as a subarray.
  // There are 3 occurrences of [0,0] as a subarray.
  // There is 1 occurrence of [0,0,0] as a subarray.
  // There is no occurrence of a subarray with a size more than 3 filled with 0. Therefore, we return 9.
  // Example 3:
  //
  // Input: nums = [2,10,2019]
  // Output: 0
  // Explanation: There is no subarray filled with 0. Therefore, we return 0.
  //
  printf ("\n\n");


  Result = zeroFilledSubarray (nums1, sizeof (nums1) / sizeof (int));
  if (Result == 6) {
    printf ("The test reuslt is passed and the result is %lld\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %lld but the result is %lld\n", 6ll, Result);
  }

  Result = zeroFilledSubarray (nums2, sizeof (nums2) / sizeof (int));
  if (Result == 9) {
    printf ("The test reuslt is passed and the result is %lld\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %lld but the result is %lld\n", 9ll, Result);
  }

  Result = zeroFilledSubarray (nums3, sizeof (nums3) / sizeof (int));
  if (Result == 0) {
    printf ("The test reuslt is passed and the result is %lld\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %lld but the result is %lld\n", 0ll, Result);
  }
  return 0;
}