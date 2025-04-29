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