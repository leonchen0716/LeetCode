#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

int Cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}

int GetCounter (int* nums, int numsSize, int Target) {
  int  Index;
  int  RIndex;
  int  Count;

  RIndex = 0;
  Count = 0;
  for (Index = 0; Index < numsSize; Index++) {
    while (RIndex < numsSize && nums[RIndex] <= nums[Index] + Target) {
      RIndex++;
    }
    Count += RIndex - Index - 1;
  }
  return Count;
}

//
// The distance of a pair of integers a and b is defined as the absolute difference between a and b.
//
// Given an integer array nums and an integer k, return the kth smallest distance among all the pairs
// nums[i] and nums[j] where 0 <= i < j < nums.length.
//
// Runtime: 14 ms
// Memory Usage: 6.8 MB
//
int smallestDistancePair(int* nums, int numsSize, int k){
  int  Low;
  int  High;
  int  Index;
  int  Mid;

  qsort(nums, numsSize, sizeof(int), Cmp);
  Low = 0;
  High = nums[numsSize - 1] - nums[0];

  while (Low < High) {
    Mid = Low + (High - Low) / 2;
    if (GetCounter (nums, numsSize, Mid) < k) {
      Low = Mid + 1;
    } else {
      High = Mid;
    }
  }
  return High;

}
//
// Example 1:
//
// Input: nums = [1,3,1], k = 1
// Output: 0
// Explanation: Here are all the pairs:
// (1,3) -> 2
// (1,1) -> 0
// (3,1) -> 2
// Then the 1st smallest distance pair is (1,1), and its distance is 0.
// Example 2:
//
// Input: nums = [1,1,1], k = 2
// Output: 0
// Example 3:
//
// Input: nums = [1,6,1], k = 3
// Output: 5
//
void
main (
  void
  )
{
  int Nums1[] = {1,3,1};
  int Nums2[] = {1,1,1};
  int Nums3[] = {1,6,1};

  printf ("smallestDistancePair is %d\n", smallestDistancePair (Nums1, 3, 1));
  printf ("smallestDistancePair is %d\n", smallestDistancePair (Nums2, 3, 2));
  printf ("smallestDistancePair is %d\n", smallestDistancePair (Nums3, 3, 3));

}


