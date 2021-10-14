#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>



int searchInsert(int* nums, int numsSize, int target){
  int Left;
  int Right;
  int Mid;

  Left = 0;
  Right = numsSize - 1;

  while(Left <= Right) {
    Mid = (Right + Left) / 2;
    if (nums[Mid] == target) {
      return Mid;
    }
    if(nums[Mid] < target) {
      Left = Mid + 1;
    } else {
      Right = Mid - 1;
    }
  }
  return Left;
}

void
main (
  void
  )
{
  int nums1[] = {1, 3, 5, 6};
  int nums2[] = {1};

  printf ("The searchInsert is  %d\n", searchInsert (nums1, sizeof (nums1) / sizeof (int), 5));
  printf ("The searchInsert is  %d\n", searchInsert (nums1, sizeof (nums1) / sizeof (int), 2));
  printf ("The searchInsert is  %d\n", searchInsert (nums1, sizeof (nums1) / sizeof (int), 7));
  printf ("The searchInsert is  %d\n", searchInsert (nums1, sizeof (nums1) / sizeof (int), 0));
  printf ("The searchInsert is  %d\n", searchInsert (nums2, sizeof (nums2) / sizeof (int), 1));
}