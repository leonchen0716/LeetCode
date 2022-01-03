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
// You are given a sorted array consisting of only integers where every
// element appears exactly twice, except for one element which appears exactly once.
//
// Return the single element that appears only once.
//
// Your solution must run in O(log n) time and O(1) space.
//
// Runtime: 20 ms
// Memory Usage: 10.5 MB
//
int singleNonDuplicate(int* nums, int numsSize){
  int  Left;
  int  Right;
  int  Mid;

  if (numsSize == 1) {
    return nums[0];
  }

  Left  = 0;
  Right = numsSize - 1;

  while (Left <= Right) {
    Mid = (Left + Right) / 2;
    if (Mid == 0) {
      if (nums[1] != nums[0]) {
        break;
      }
    } else if (Mid == numsSize - 1) {
      if (nums[Mid] != nums[Mid - 1]) {
        break;
      }
    }
    if (nums[Mid] != nums[Mid - 1] && nums[Mid] != nums[Mid + 1]) {
      break;
    }
    if (nums[Mid] == nums[Mid - 1]) {
      Mid++;
    }

    if (Mid % 2 == 0) {
      Left = Mid;
    } else {
      Right = Mid;
    }
  }
  return nums[Mid];
}
//
// Example 1:
//
// Input: nums = [1,1,2,3,3,4,4,8,8]
// Output: 2
// Example 2:
//
// Input: nums = [3,3,7,7,10,11,11]
// Output: 10
//
void
main (
  void
  )
{
  int  Nums1[9] = {1,1,2,3,3,4,4,8,8};
  int  Nums2[7] = {3,3,7,7,10,11,11};
  int  Nums3[7] = {3,7,7,10,10,11,11};
  int  Nums4[9] = {1,1,2,2,3,3,4,4,8};
  int  Nums4[9] = {1,1,2,2,3,3,4,4,8};

  printf ("singleNonDuplicate is %d\n", singleNonDuplicate (Nums1, 9));
  printf ("singleNonDuplicate is %d\n", singleNonDuplicate (Nums2, 7));
  printf ("singleNonDuplicate is %d\n", singleNonDuplicate (Nums3, 7));
  printf ("singleNonDuplicate is %d\n", singleNonDuplicate (Nums4, 9));
}



