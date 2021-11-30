#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
//
// An integer array is called arithmetic if it consists of at least three
//   elements and if the difference between any two consecutive elements is the same.
//
// For example, [1,3,5,7,9], [7,7,7,7], and [3,-1,-5,-9] are arithmetic sequences.
// Given an integer array nums, return the number of arithmetic subarrays of nums.
//
// A subarray is a contiguous subsequence of the array.
//
// Runtime: 0 ms
// Memory Usage: 5.9 MB
//
int numberOfArithmeticSlices(int* nums, int numsSize){
  //
  // 3 items is 1
  // 4 items is 1 + 2 = 3;
  // 5 items is 1 + 2 + 3 = 6
  // ....
  // n items is 1 + 2 + ... (n - 2)
  //
  int  Index;
  int  Count;
  int  Total;

  Count = 0;
  Total = 0;
  for (Index = 2; Index < numsSize; Index++) {
    if (nums[Index - 1] - nums[Index - 2] == nums[Index] - nums[Index - 1]) {
      Total += ++Count;
    } else {
      Count = 0;
    }
  }
  return Total;
}
//
// Example 1:
//
// Input: nums = [1,2,3,4]
// Output: 3
// Explanation: We have 3 arithmetic slices in nums: [1, 2, 3], [2, 3, 4] and [1,2,3,4] itself.
// Example 2:
//
// Input: nums = [1]
//
// Output: 0
//
void
main (
  void
  )
{
  int Nums1[4] = {1,2,3,4};
  int Nums2[1] = {1};

  printf ("numberOfArithmeticSlices is %d\n", numberOfArithmeticSlices (Nums1, 4));
  printf ("numberOfArithmeticSlices is %d\n", numberOfArithmeticSlices (Nums2, 1));
}



