#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

//
// You are given an array nums consisting of positive integers.
//
// We call a subarray of an array complete if the following condition is satisfied:
//
// The number of distinct elements in the subarray is equal to the number of distinct elements in the whole array.
// Return the number of complete subarrays.
//
// A subarray is a contiguous non-empty part of an array.
//
// Constraints:
//
// 1 <= nums.length <= 1000
// 1 <= nums[i] <= 2000
//
// Runtime  4     ms  Beats  57.14%
// Memory   10.74 MB  Beats  85.71%
//
int countCompleteSubarrays(int* nums, int numsSize) {
  int    Record[2001] = {0};
  int    Total;
  int    Current;
  int    Index;
  int    Left;
  int    Right;
  int    Result;

  //
  // Clarify the difference between two pointer and sliding window algorithm.
  // Refer to https://leetcode.com/discuss/post/1656171/difference-between-sliding-window-and-tw-mcxo/
  // This solution uses sliding window method not two pointer.
  //

  //
  // Get total number of distinct value.
  //
  Total = 0;
  for (Index = 0; Index < numsSize; Index++) {
    if (Record[nums[Index]] == 0) {
      Total++;
    }
    Record[nums[Index]]++;
  }
  memset (Record, 0, 2001 * sizeof (int));

  //
  // Using sliding window algorithm to get the subarray (between left to right) the
  // number of distinct value is same with whole array.
  // 1. left and right from 0 and increase right.
  // 2. Once we find subarray index a to index b, the array size is c. it must have
  //    c - b subarray fit the condition. (a to b, a to b+1, a to b+2, ...., a to c).
  // 3. When Current == Total, increase left until Current < Total
  //
  Result  = 0;
  Current = 0;
  for (Left = 0, Right = 0; Right < numsSize; Right++) {
    if (Record[nums[Right]] == 0) {
      Current++;
    }
    Record[nums[Right]]++;
    while (Current == Total) {
      Result += numsSize - Right;
      Record[nums[Left]]--;
      if (Record[nums[Left]] == 0) {
        Current--;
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
  int  Result;
  int  Logs1[5] =   {1,3,1,2,2};
  int  Logs2[4] =   {5,5,5,5};


  //
  //  Example 1:
  //
  //  Input: nums = [1,3,1,2,2]
  //  Output: 4
  //  Explanation: The complete subarrays are the following: [1,3,1,2], [1,3,1,2,2], [3,1,2] and [3,1,2,2].
  //  Example 2:
  //
  //  Input: nums = [5,5,5,5]
  //  Output: 10
  //  Explanation: The array consists only of the integer 5, so any subarray is complete. The number of subarrays that we can choose is 10.
  //
  printf ("\n\n");

  Result = countCompleteSubarrays (Logs1, sizeof (Logs1) / sizeof (int));
  if (Result == 4) {
    printf ("The countCompleteSubarrays is 4 and result is passed.\n");
  } else {
    printf ("The countCompleteSubarrays is 4 but the result is %d so it is failed.\n", Result);
  }

  Result = countCompleteSubarrays (Logs2, sizeof (Logs2) / sizeof (int));
  if (Result == 10) {
    printf ("The countCompleteSubarrays is 10 and result is passed.\n");
  } else {
    printf ("The countCompleteSubarrays is 10 but the result is %d so it is failed.\n", Result);
  }

}