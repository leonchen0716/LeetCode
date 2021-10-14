#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

//
// using binary search to find the distinct values
//
bool search(int* nums, int numsSize, int target){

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

    if (nums[Mid] == target || nums[Start] == target || nums[End] == target) {
      return true;
    }

    //
    // 0. Need handle the equal qeustion first. can skip tehse two equal item directly.
    // 1. Find which is rotated part.
    // 2. Check the taret is whether in NOT rotated part (is ascedning order so we can check).
    //
    if (nums[Start] == nums[End]) {
      Start++;
      End--;

    } else if (nums[Mid] <= nums[End]) {
      //
      // Large side is ascending order and rotate pointer is at small side
      //
      if (nums[Mid] < target && nums[End] > target) {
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

  return false;

}

void
main (
  void
  )
{
  int   nums1[] = {2,5,6,0,0,1,2};
  int   nums2[] = {2,2,3,4,2,2,2,2,2,2,2,2};
  int   nums3[] = {3,1,2,2,2};

  printf ("The Index is %s \n", search (nums1, sizeof (nums1) / sizeof (int), 0) ? "True" : "False");
  printf ("The Index is %s \n", search (nums1, sizeof (nums1) / sizeof (int), 3) ? "True" : "False");
  printf ("The Index is %s \n", search (nums2, sizeof (nums2) / sizeof (int), 3) ? "True" : "False");
  printf ("The Index is %s \n", search (nums3, sizeof (nums3) / sizeof (int), 1) ? "True" : "False");
//  printf ("The Index is %d \n", search (nums2, sizeof (nums2) / sizeof (int), 3));
}