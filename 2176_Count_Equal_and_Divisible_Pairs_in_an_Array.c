#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

//
// Given a 0-indexed integer array nums of length n and an integer k, return
// the number of pairs (i, j) where 0 <= i < j < n, such that nums[i] == nums[j]
// and (i * j) is divisible by k.
//
// Constraints:
//
// 1 <= nums.length <= 100
// 1 <= nums[i], k <= 100
//
// Runtime  0    ms   Beats  100.00%
// Memory   8.33 MB   Beats  14.46%
//
int countPairs(int* nums, int numsSize, int k) {
  long long   Result;
  int         i, j;

  Result  = 0;
  for (i = 0; i < numsSize - 1; i++) {
    for (j = i + 1; j < numsSize; j++) {
      if (nums[i] != nums[j] || (i * j) % k != 0 ) {
        continue;
      }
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
  long long   Result;
  int         Logs1[7] =   {3,1,2,2,2,1,3};
  int         Logs2[4] =   {1,2,3,4};
  //
  //  Example 1:
  //
  //  Input: nums = [3,1,2,2,2,1,3], k = 2
  //  Output: 4
  //  Explanation:
  //  There are 4 pairs that meet all the requirements:
  //  - nums[0] == nums[6], and 0 * 6 == 0, which is divisible by 2.
  //  - nums[2] == nums[3], and 2 * 3 == 6, which is divisible by 2.
  //  - nums[2] == nums[4], and 2 * 4 == 8, which is divisible by 2.
  //  - nums[3] == nums[4], and 3 * 4 == 12, which is divisible by 2.
  //  Example 2:
  //
  //  Input: nums = [1,2,3,4], k = 1
  //  Output: 0
  //  Explanation: Since no value in nums is repeated, there are no pairs (i,j) that meet all the requirements.
  //
  printf ("\n\n");

  Result = countPairs (Logs1, sizeof (Logs1) / sizeof (int), 2);
  if (Result == 4) {
    printf ("The countPairs is 4 and result is passed.\n");
  } else {
    printf ("The countPairs is 4 but the result is %lld so it is failed.\n", Result);
  }

  Result = countPairs (Logs2, sizeof (Logs2) / sizeof (int), 1);
  if (Result == 0) {
    printf ("The countPairs is 0 and result is passed.\n");
  } else {
    printf ("The countPairs is 0 but the result is %lld so it is failed.\n", Result);
  }


}