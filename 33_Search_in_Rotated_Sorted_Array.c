#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

//
// using binary search to find the distinct values
//
int search(int* nums, int numsSize, int target){

  int Start;
  int End;
  int Mid;
  if (numsSize == 0) {
    return -1;
  }
  Start = 0;
  End = numsSize - 1;


  while (End >= Start) {
    Mid = (Start + End) / 2;
    if (nums[Mid] == target) {
      return Mid;
    }
    //
    // 1. Find which is rotated part.
    // 2. Check the taret is whether in NOT rotated part (is ascedning order so we can check).
    //
    if (nums[Mid] < nums[End]) {
      //
      // Large side is ascending order and rotate pointer is at small side
      //
      if (nums[Mid] < target && nums[End] >= target) {
        //
        // skip small side and Mid if target in large side
        //
        Start = Mid + 1;
      } else {
        //
        // skip large side and Mid if target in small side
        //
        End = Mid - 1;
      }
    } else {
      //
      // Small side is ascending order and rotate pointer is at large side
      //
      if (nums[Mid] > target && nums[Start] <= target) {
        //
        // skip large side and Mid if target in small side
        //
        End = Mid - 1;
      } else {
        //
        // skip small side and Mid if target in large side
        //
        Start = Mid + 1;
      }
    }
  }

  return -1;

}

void
main (
  void
  )
{
  int   nums1[] = {4,5,6,7,0,1,2};
  int   nums2[] = {1,2,3,4,5,6,7,0};

  printf ("The Index is %d \n", search (nums1, sizeof (nums1) / sizeof (int), 1));
  printf ("The Index is %d \n", search (nums1, sizeof (nums1) / sizeof (int), 3));
  printf ("The Index is %d \n", search (nums2, sizeof (nums2) / sizeof (int), 0));
//  printf ("The Index is %d \n", search (nums2, sizeof (nums2) / sizeof (int), 3));
}