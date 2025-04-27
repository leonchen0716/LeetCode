#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"
//
//  Given an integer array nums, return the number of subarrays of length 3 such that the sum of the first
//  and third numbers equals exactly half of the second number.
//
//  Constraints:
//
//  3 <= nums.length <= 100
//  -100 <= nums[i] <= 100
//
// Runtime  1     ms     Beats  31.48%
// Memory   10.25 MB     Beats  81.48%
//
int countSubarrays(int* nums, int numsSize) {
  int   Index;
  int   Result;

  Result = 0;
  for (Index = 0; Index < numsSize - 2; Index++) {
    if ((nums[Index] + nums[Index + 2]) * 2 == nums[Index + 1]) {
      Result++;
    }
  }
  return Result;
}

int
main (
  void
  )
{
  int   Result;
  int   Logs1[6] =   {1,2,1,4,1};
  int   Logs2[4] =   {1,1,1};
  //
  //  Example 1:
  //
  //  Input: nums = [1,2,1,4,1]
  //
  //  Output: 1
  //
  //  Explanation:
  //
  //  Only the subarray [1,4,1] contains exactly 3 elements where the sum of the first and third numbers equals half the middle number.
  //
  //  Example 2:
  //
  //  Input: nums = [1,1,1]
  //
  //  Output: 0
  //
  //  Explanation:
  //
  //  [1,1,1] is the only subarray of length 3. However, its first and third numbers do not add to half the middle number.
  //
  //
  printf ("\n\n");

  Result = countSubarrays (Logs1, sizeof (Logs1) / sizeof (int));
  if (Result == 1) {
    printf ("The countSubarrays is 1 and result is passed.\n");
  } else {
    printf ("The countSubarrays is 1 but the result is %d so it is failed.\n", Result);
  }
  Result = countSubarrays (Logs2, sizeof (Logs2) / sizeof (int));
  if (Result == 0) {
    printf ("The countSubarrays is 0 and result is passed.\n");
  } else {
    printf ("The countSubarrays is 0 but the result is %d so it is failed.\n", Result);
  }

}