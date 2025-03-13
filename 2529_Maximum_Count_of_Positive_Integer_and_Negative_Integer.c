#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#if 0
//
// Given an array nums sorted in non-decreasing order, return the maximum between the number of positive integers and the number of negative integers.
//
// In other words, if the number of positive integers in nums is pos and the number of negative integers is neg, then return the maximum of pos and neg.
// Note that 0 is neither positive nor negative.
//
// Runtime:      0 ms     beats: 100.00%
// Memory Usage: 8.73 MB  beats: 30.52%
//
int maximumCount(int* nums, int numsSize) {
  int   Index;
  int   PositiveNum;
  int   NegtiveNum;

  PositiveNum = 0;
  NegtiveNum  = 0;
  for (Index = 0; Index < numsSize; Index++) {
    if (nums[Index] < 0) {
      NegtiveNum++;
    } else if (nums[Index] > 0) {
      PositiveNum = numsSize - Index;
      break;
    }
  }
  return PositiveNum > NegtiveNum ? PositiveNum : NegtiveNum;

}
#endif
int FindFirstIndex(int *nums, int numsSize, int target){
  int  Left;
  int  Right;
  int  Result;
  int  Mid;

  Left   = 0;
  Right  = numsSize - 1;
  Result = numsSize;

  while (Right >= Left) {
    Mid = Right - (Right - Left) / 2;
    if (target > nums[Mid]) {
      Left = Mid + 1;
    } else {
      Right  = Mid - 1;
      Result = Mid;
    }
  }
  return Result;
}
//
// Given an array nums sorted in non-decreasing order, return the maximum between the number of positive integers and the number of negative integers.
//
// In other words, if the number of positive integers in nums is pos and the number of negative integers is neg, then return the maximum of pos and neg.
// Note that 0 is neither positive nor negative.
//
// Runtime:      0 ms     beats: 100.00%
// Memory Usage: 8.84 MB  beats: 12.68%
//
int maximumCount(int* nums, int numsSize) {
  int   PositiveNum;
  int   NegtiveNum;

  //
  // Find the first index which value is >= 0
  //
  NegtiveNum  = FindFirstIndex (nums, numsSize, 0);
  //
  // Find the first index which value is >= 1
  //
  PositiveNum = numsSize - FindFirstIndex (nums, numsSize, 1);

  return NegtiveNum > PositiveNum ? NegtiveNum : PositiveNum;
}


int
main (
  void
  )
{
  int Number;
  int nums1[] = {-2,-1,-1,1,2,3};
  int nums2[] = {-3,-2,-1,0,0,1,2};
  int nums3[] = {5,20,66,1314};
  int nums4[] = {-1};

  printf ("\n\n");
  Number = maximumCount (nums1, sizeof (nums1) / sizeof (int));
  if (Number == 3) {
    printf ("The nubmer of max count is %d and result is passed.\n", Number);
  } else {
    printf ("TThe nubmer of max count is  %d and result is failed. The result should be 3.\n", Number);
  }
  Number = maximumCount (nums2, sizeof (nums2) / sizeof (int));
  if (Number == 3) {
    printf ("The nubmer of max count is %d and result is passed.\n", Number);
  } else {
    printf ("The nubmer of max count is  %d and result is failed. The result should be 3.\n", Number);
  }
  Number = maximumCount (nums3, sizeof (nums3) / sizeof (int));
  if (Number == 4) {
    printf ("The nubmer of max count is %d and result is passed.\n", Number);
  } else {
    printf ("The nubmer of max count is  %d and result is failed. The result should be 4.\n", Number);
  }

  Number = maximumCount (nums4, sizeof (nums4) / sizeof (int));
  if (Number == 1) {
    printf ("The nubmer of max count is %d and result is passed.\n", Number);
  } else {
    printf ("The nubmer of max count is  %d and result is failed. The result should be 1.\n", Number);
  }
  return 0;
}