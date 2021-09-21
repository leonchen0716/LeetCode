#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
//
// Suppose an array of length n sorted in ascending order is rotated between 1 and n times. For example, the array nums = [0,1,2,4,5,6,7] might become:
//
// [4,5,6,7,0,1,2] if it was rotated 4 times.
// [0,1,2,4,5,6,7] if it was rotated 7 times.
// Notice that rotating an array [a[0], a[1], a[2], ..., a[n-1]] 1 time results in the array [a[n-1], a[0], a[1], a[2], ..., a[n-2]].
//
// Given the sorted rotated array nums of unique elements, return the minimum element of this array.
//
// You must write an algorithm that runs in O(log n) time.
//
// Input: nums = [3,4,5,1,2]
// Output: 1
// Explanation: The original array was [1,2,3,4,5] rotated 3 times.
//
// Input: nums = [4,5,6,7,0,1,2]
// Output: 0
// Explanation: The original array was [0,1,2,4,5,6,7] and it was rotated 4 times.
//
// Input: nums = [11,13,15,17]
// Output: 11
// Explanation: The original array was [11,13,15,17] and it was rotated 4 times
//
int findMin(int* nums, int numsSize){
#if 0
  int  Start;
  int  End;
  int  Mid;

  if (numsSize == 1) {
    return nums[0];
  }
  Start = 0;
  End = numsSize - 1;
  //
  // Runtime: 4 ms
  //
  while (End >= Start) {
    Mid = (Start + End) / 2;
    if (Mid == 0) {
      if (nums[numsSize - 1] > nums[0] && nums[0] < nums[1]) {
        return nums[Mid];
      }
    } else if (Mid == numsSize - 1) {
      if (nums[Mid - 1] > nums[Mid] && nums[Mid] < nums[0]) {
        return nums[Mid];
      }
    } else {
      if (nums[Mid - 1] > nums[Mid] && nums[Mid] < nums[Mid + 1]) {
        return nums[Mid];
      }
    }
    if (nums[Start] < nums[Mid] && nums[Mid] < nums[End]) {
      return nums[Start];
    }
    if (nums[Mid] < nums[Start]) {
      End = Mid - 1;
    } else {
      Start = Mid + 1;
    }
  }
  return nums[Start];
#endif
  int  Start;
  int  End;
  int  Mid;
  //
  // Runtime: 0 ms
  // same idea, but reduce unnecessary comparison.
  if (numsSize == 1) {
    return nums[0];
  }
  Start = 0;
  End = numsSize - 1;
  if (nums[0] < nums[End]) {
    return nums[0];
  }

  while (End >= Start) {
    Mid = (Start + End) / 2;

    if (nums[Mid] > nums[Mid + 1]) {
      return nums[Mid + 1];
    }
    if (nums[Mid] < nums[Start]) {
      End = Mid - 1;
    } else {
      Start = Mid + 1;
    }
  }
  return nums[Start];

}

int
main (
  void
)
{
  int nums1[5] = {3,4,5,1,2};
  int nums2[7] = {4,5,6,7,0,1,2};
  int nums3[4] = {11,13,15,17};

  int nums4[7] = {33, 35, 78, -20, 3, 12, 15};
//  int nums4[5] = {-1, -3, -10, 0, 60};
//  int nums5[5] =  {-2, -40, 0, -2, -3};
//  int nums6[5] =  {0, 0, 0, 0, 0};
//  int nums7[5] =  {0, 0, 0, -20, 0};
//  int nums8[2] =  {0, -20};
//  int nums9[2] =  {-20, 0};
//  int nums10[2] =  {-20, 20};

  printf ("The value is %d\n", findMin (nums1, 5));
  printf ("The value is %d\n", findMin (nums2, 7));
  printf ("The value is %d\n", findMin (nums3, 4));
  printf ("The value is %d\n", findMin (nums4, 7));
}