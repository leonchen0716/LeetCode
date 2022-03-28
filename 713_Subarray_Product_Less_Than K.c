#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <limits.h>
#include "uthash.h"
//
// Given an array of integers nums and an integer k,
// return the number of contiguous subarrays where the product of
// all the elements in the subarray is strictly less than k.
//
// Runtime: 102 ms
// Memory Usage: 9.4 MB
//
int numSubarrayProductLessThanK(int* nums, int numsSize, int k){
  int  Start;
  int  End;
  int  Total;
  int  Production;

  Total = 0;
  Production = 1;
  Start = 0;
  //
  // Using two pointer to resolve this question.
  //
  for (End = 0; End < numsSize; End++) {
    Production *= nums[End];
    while (Start <= End && Production >= k) {
      Production /= nums[Start++];
    }
    Total += (End - Start + 1);
  }
  return Total;
}
//
// Example 1:
//
// Input: nums = [10,5,2,6], k = 100
// Output: 8
// Explanation: The 8 subarrays that have product less than 100 are:
// [10], [5], [2], [6], [10, 5], [5, 2], [2, 6], [5, 2, 6]
// Note that [10, 5, 2] is not included as the product of 100 is not strictly less than k.
// Example 2:
//
// Input: nums = [1,2,3], k = 0
// Output: 0
//
void
main (
  void
  )
{
  int Nums1[] = {10,5,2,6};
  int Nums2[] = {1,2,3};

  printf ("numSubarrayProductLessThanK is %d\n", numSubarrayProductLessThanK (Nums1, 4, 100));
  printf ("numSubarrayProductLessThanK is %d\n", numSubarrayProductLessThanK (Nums2, 3, 0));
}

