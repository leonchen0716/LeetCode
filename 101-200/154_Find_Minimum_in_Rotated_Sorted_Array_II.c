#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))

//
// Suppose an array of length n sorted in ascending order is rotated between 1 and n times.
// For example, the array nums = [0,1,4,4,5,6,7] might become:
//
// [4,5,6,7,0,1,4] if it was rotated 4 times.
// [0,1,4,4,5,6,7] if it was rotated 7 times.
// Notice that rotating an array [a[0], a[1], a[2], ..., a[n-1]] 1 time results in the array
// [a[n-1], a[0], a[1], a[2], ..., a[n-2]].
//
// Given the sorted rotated array nums that may contain duplicates, return the minimum element
// of this array.
//
// You must decrease the overall operation steps as much as possible.
//
// Input: nums = [1,3,5]
// Output: 1
//
// Input: nums = [2,2,2,0,1]
// Output: 0
//
// Runtime: 4 ms
//
int findMin(int* nums, int numsSize){
  int  Start;
  int  End;
  int  Mid;
  int  Min;
  int  Index;

  if (numsSize == 1) {
    return nums[0];
  }

  Start = 0;
  End = numsSize - 1;

  //
  // Try to find the minimum value by using binary search.
  // If no duplicae value, we can find the value trough this search.
  // If Start, Mid and End are the same, using liner search to find the final result.
  //
  Min = nums[End];
  while (End >= Start) {
    Mid = (Start + End) / 2;
//    printf ("The Start is %d, The Mid is %d and The End is %d\n", Start, Mid, End);
    if (Min > nums[Start]) {
      Min = nums[Start];
    }
    if (Min > nums[Mid]) {
      Min = nums[Mid];
    }
    if (Min > nums[End]) {
      Min = nums[End];
    }
    if (nums[Mid] < nums[Start]) {
      End = Mid - 1;
    } else if (nums[Mid] < nums[End]) {
      Start = Mid + 1;
    } else {
      for (Index = Start + 1; Index < End; Index++) {
        if (Min > nums[Index]) {
          Min = nums[Index];
        }
      }
      return Min;
    }
  }
  return Min;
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
  int nums5[5] = {2,2,2,0,1};
  int nums6[5] = {10,1,10,10,10};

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
  printf ("The value is %d\n", findMin (nums5, 5));
  printf ("The value is %d\n", findMin (nums6, 5));
}