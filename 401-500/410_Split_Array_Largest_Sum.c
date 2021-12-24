#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "uthash.h"

bool CanSplit(int* nums, int numsSize, int m, long long sum) {
    int       Count;
    long long CurSum;
    int       Index;

    Count = 1;
    CurSum = 0;
    for (Index = 0; Index < numsSize; Index++) {
      CurSum += nums[Index];
      if (CurSum > sum) {
        CurSum = nums[Index];
        Count++;
        if (Count > m) {
          return false;
        }
      }
    }
    return true;
}
//
//
// Given an array nums which consists of non-negative integers and an
// integer m, you can split the array into m non-empty continuous subarrays.
//
// Write an algorithm to minimize the largest sum among these m subarrays.
//
// Runtime: 0 ms
// Memory Usage: 5.7 MB
//
int splitArray(int* nums, int numsSize, int m){
  long long  Left;
  long long  Right;
  int        Index;
  long long  Mid;

  Left = 0;
  Right = 0;
  //
  // Using binary search to speed up the search.
  //
  for (Index = 0; Index < numsSize; ++Index) {
    if (Left < nums[Index]) {
      Left = nums[Index];
    }
    Right += nums[Index];
  }
  while (Left < Right) {
    Mid = Left + (Right - Left) / 2;
    if (CanSplit(nums, numsSize, m, Mid)) {
      Right = Mid;
    } else {
      Left = Mid + 1;
    }
  }
  return Right;
}
//
// Example 1:
//
// Input: nums = [7,2,5,10,8], m = 2
// Output: 18
// Explanation:
// There are four ways to split nums into two subarrays.
// The best way is to split it into [7,2,5] and [10,8],
// where the largest sum among the two subarrays is only 18.
// Example 2:
//
// Input: nums = [1,2,3,4,5], m = 2
// Output: 9
// Example 3:
//
// Input: nums = [1,4,4], m = 3
// Output: 4
//
void
main (
  void
  )
{
  int   Nums1[5] = {1, 2, 3, 4, 5};
  int   Nums2[5] = {7,2,5,10,8};
  int   Nums3[3] = {1,4,4};

  printf ("The splitArray is %d\n", splitArray (Nums1, 5, 2));
  printf ("The splitArray is %d\n", splitArray (Nums1, 5, 3));
  printf ("The splitArray is %d\n", splitArray (Nums2, 5, 2));
  printf ("The splitArray is %d\n", splitArray (Nums3, 3, 3));
}