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
// You are given an integer array nums consisting of n elements, and an integer k.
//
// Find a contiguous subarray whose length is equal to k that has the maximum average value and return this value.
// Any answer with a calculation error less than 10-5 will be accepted.
//
// Runtime: 277 ms
// Memory Usage: 14.1 MB
//
double findMaxAverage(int* nums, int numsSize, int k){
  int  MaxTotal;
  int  Total;
  int  Index;

  Total = 0;
  for (Index = 0; Index < k; Index++) {
    Total += nums[Index];
  }
  MaxTotal = Total;
  for (; Index < numsSize; Index++) {
    Total += (nums[Index] - nums[Index - k]);
    if (MaxTotal < Total) {
      MaxTotal = Total;
    }
  }
  return (double)MaxTotal / k;
}
//
// Example 1:
//
// Input: nums = [1,12,-5,-6,50,3], k = 4
// Output: 12.75000
// Explanation: Maximum average is (12 - 5 - 6 + 50) / 4 = 51 / 4 = 12.75
// Example 2:
//
// Input: nums = [5], k = 1
// Output: 5.00000
//
void
main (
  void
  )
{
  int  Nums1[6] = {1,12,-5,-6,50,3};
  int  Nums2[1] = {5};

  printf ("The Maximum average is %llf\n",  findMaxAverage (Nums1, 6, 4));
  printf ("The Maximum average is %llf\n",  findMaxAverage (Nums2, 1, 1));
}

