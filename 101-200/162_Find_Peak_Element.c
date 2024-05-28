#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
//
// A peak element is an element that is strictly greater than its neighbors.
//
// Given an integer array nums, find a peak element, and return its index. If the
// array contains multiple peaks, return the index to any of the peaks.
//
// You may imagine that nums[-1] = nums[n] = -¡Û.
//
// You must write an algorithm that runs in O(log n) time.
//
// Input: nums = [1,2,3,1]
// Output: 2
// Explanation: 3 is a peak element and your function should return the index number 2.
//
// Input: nums = [1,2,1,3,5,6,4]
// Output: 5
// Explanation: Your function can return either index number 1 where the peak element is 2, or index number 5 where the peak element is 6.
//
int findPeakElement(int* nums, int numsSize){
#if 0
  //
  // peak element is an element that is strictly greater than its neighbors.
  // 1. If at index 0, Index 0 > Index 1
  // 2. If at Index numsSize - 1, Index numsSize - 1 > Index numsSize - 2 return Index numsSize - 1.
  // 3. Index n > Index n - 1 and Index n > Index n + 1
  //
  int   Left;
  int   Right;
  int   Mid;

  //
  // There is restriction to use O (log n) to find peak element.
  // Therefore, using binary search to find peak element.
  //
  Left = 0;
  Right = numsSize - 1;
  while (Right >= Left) {
    Mid = (Left + Right) / 2;
    if (Mid && nums[Mid] <  nums[Mid - 1]) {
      Right = Mid - 1;
    } else if (Mid < numsSize - 1 && nums[Mid] <  nums[Mid + 1]) {
      Left = Mid + 1;
    } else {
      return Mid;
    }
  }
  return Left;
#endif
  int   Left;
  int   Right;
  int   Mid;

  Left = 0;
  Right = numsSize - 1;
  while (Left <  Right) {
    Mid = (Left + Right) / 2;
    if (nums[Mid] >  nums[Mid + 1]) {
      Right = Mid;
    } else {
      Left = Mid + 1;
    }
  }
  return Left;

}



int
main (
  void
)
{
  int  Nums1[4] = {1,2,3,1};
  int  Nums2[7] = {1,2,1,3,5,6,4};
  int  Nums3[1] = {1};
  int  Nums4[6] = {8,7,6,5,4,3};
  int  Nums5[6] = {3,4,5,6,7,8};
  int  Nums6[2] = {1,2};

  printf ("The peak index is %d\n", findPeakElement (Nums1, 4));
  printf ("The peak index is %d\n", findPeakElement (Nums2, 7));
  printf ("The peak index is %d\n", findPeakElement (Nums3, 1));
  printf ("The peak index is %d\n", findPeakElement (Nums4, 6));
  printf ("The peak index is %d\n", findPeakElement (Nums5, 6));
  printf ("The peak index is %d\n", findPeakElement (Nums6, 2));
  return 0;
}