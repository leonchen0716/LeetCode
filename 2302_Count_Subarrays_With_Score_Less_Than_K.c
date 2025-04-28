#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

//
// The score of an array is defined as the product of its sum and its length.
//
// For example, the score of [1, 2, 3, 4, 5] is (1 + 2 + 3 + 4 + 5) * 5 = 75.
// Given a positive integer array nums and an integer k, return the number of non-empty subarrays of
// nums whose score is strictly less than k.
//
// A subarray is a contiguous sequence of elements within an array.
//
// Constraints:
//
// 1 <= nums.length <= 10^5
// 1 <= nums[i] <= 10^5
//  1 <= k <= 10^15
//
// Runtime  0     ms  Beats  100.00%
// Memory   17.00 MB  Beats  -%
//
long long countSubarrays(int* nums, int numsSize, long long k) {
  long long  Result;
  long long  Value;
  long long  Total;
  int        Left;
  int        Right;

  //
  // ex: {2, 1, 4, 3, 5}, k = 10
  // Left = 0, Right = 0 --> fit  + 1 (0, 0)        ---> 2 * 1 < 10
  // Left = 0, Right = 1 --> fit  + 2 (0, 1) (1, 1) ---> (2 + 1) * 2 < 10
  // Left = 0, Right = 2 --> not fit                ---> (2 + 1 + 4) * 3 >= 10  (move left)
  // Left = 1, Right = 2 --> not fit                ---> (1 + 4) * 2 >= 10      (move left)
  // Left = 2, Right = 2 --> fit  + 1 (2, 2)        ---> 4 * 1 < 10
  // Left = 2, Right = 3 --> not fit                ---> (4 + 3) * 2 >= 10      (move left)
  // Left = 3, Right = 3 --> fit  + 1 (3, 3)        ---> 3 * 1 < 10
  // Left = 3, Right = 4 --> not fit                ---> (3 + 5) * 2 >= 10      (move left)
  // Left = 4, Right = 4 --> fit  + 1 (4, 4)        ---> 4 * 1 < 10
  // The Result is 6.
  // Using sliding window to do this.
  // If fit, addding result and increasing right pointer.
  // If not fit, increasing left pointer until fit requirement.
  //
  Result = 0;
  Value  = 0;
  Total  = 0;
  for (Left = 0, Right = 0; Right < numsSize; Right++) {
    Value += nums[Right];
    Total = (Right - Left + 1) * Value;
    while (Total >= k) {
      Value -= nums[Left];
      Total = (Right - Left) * Value;
      Left++;
    }

    Result += Right - Left + 1;
  }


  return Result;
}

int
main (
  void
  )
{
  long long    Result;
  int          Logs1[5] =   {2,1,4,3,5};
  int          Logs2[3] =   {1,1,1};
  //
  // Example 1:
  //
  // Input: nums = [2,1,4,3,5], k = 10
  // Output: 6
  // Explanation:
  // The 6 subarrays having scores less than 10 are:
  // - [2] with score 2 * 1 = 2.
  // - [1] with score 1 * 1 = 1.
  // - [4] with score 4 * 1 = 4.
  // - [3] with score 3 * 1 = 3.
  // - [5] with score 5 * 1 = 5.
  // - [2,1] with score (2 + 1) * 2 = 6.
  // Note that subarrays such as [1,4] and [4,3,5] are not considered because their scores are 10 and 36 respectively, while we need scores strictly less than 10.
  // Example 2:
  //
  // Input: nums = [1,1,1], k = 5
  // Output: 5
  // Explanation:
  // Every subarray except [1,1,1] has a score less than 5.
  // [1,1,1] has a score (1 + 1 + 1) * 3 = 9, which is greater than 5.
  // Thus, there are 5 subarrays having scores less than 5.
  //
  printf ("\n\n");

  Result = countSubarrays (Logs1, sizeof (Logs1) / sizeof (int), 10);
  if (Result == 6) {
    printf ("The countSubarrays is 6 and result is passed.\n");
  } else {
    printf ("The countSubarrays is 6 but the result is %lld so it is failed.\n", Result);
  }
  Result = countSubarrays (Logs2, sizeof (Logs2) / sizeof (int), 5);
  if (Result == 5) {
    printf ("The countSubarrays is 5 and result is passed.\n");
  } else {
    printf ("The countSubarrays is 5 but the result is %lld so it is failed.\n", Result);
  }

}