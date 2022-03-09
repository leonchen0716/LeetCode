#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <limits.h>
#include "uthash.h"

//
// Given an unsorted array of integers nums, return the length of the longest
// continuous increasing subsequence (i.e. subarray). The subsequence must be
// strictly increasing.
//
// A continuous increasing subsequence is defined by two indices l and r (l < r)
// such that it is [nums[l], nums[l + 1], ..., nums[r - 1], nums[r]] and for
// each l <= i < r, nums[i] < nums[i + 1].
//
// Runtime: 11 ms
// Memory Usage: 6.4 MB
//
int findLengthOfLCIS(int* nums, int numsSize){
  int Longest;
  int Cur;
  int Index;

  Cur     = 1;
  Longest = 1;
  for (Index = 1; Index < numsSize; Index++) {
    if (nums[Index] >  nums[Index - 1]) {
      Cur++;
    } else {
      if (Cur > Longest) {
        Longest = Cur;
      }
      Cur = 1;
    }
  }
  if (Cur > Longest) {
    Longest = Cur;
  }
  return Longest;
}
//
//Example 1:
//Input: nums = [1,3,5,4,7]
//Output: 3
//Explanation: The longest continuous increasing subsequence is [1,3,5] with length 3.
//Even though [1,3,5,7] is an increasing subsequence, it is not continuous as elements 5 and 7 are separated by element
//4.
//
//Example 2:
//Input: nums = [2,2,2,2,2]
//Output: 1
//Explanation: The longest continuous increasing subsequence is [2] with length 1. Note that it must be strictly
//increasing.

void
main (
  void
  )
{
  int Nums1[] = {1,3,5,4,7};
  int Nums2[] = {2,2,2,2,2};
  int Nums3[] = {1, 3, 5, 7};

  printf ("findLengthOfLCIS is %d\n", findLengthOfLCIS (Nums1, 5));
  printf ("findLengthOfLCIS is %d\n", findLengthOfLCIS (Nums2, 5));
  printf ("findLengthOfLCIS is %d\n", findLengthOfLCIS (Nums3, 4));

}


