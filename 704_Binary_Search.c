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
// Given an array of integers nums which is sorted in ascending order, and an integer target, write a
// function to search target in nums. If target exists, then return its index. Otherwise, return -1.
//
// You must write an algorithm with O(log n) runtime complexity.
//
// Runtime: 38 ms
// Memory Usage: 7.1 MB
//
int search(int* nums, int numsSize, int target){
  int  Left;
  int  Right;
  int  Mid;

  Left = 0;
  Right = numsSize - 1;
  while (Left <= Right) {
    Mid = (Left + Right) / 2;
    if (nums[Mid] == target) {
      return Mid;
    }
    if (target > nums[Mid]) {
      Left = Mid + 1;
    } else {
      Right = Mid - 1;
    }
  }

  return -1;
}

//
// Example 1:
//
// Input: nums = [-1,0,3,5,9,12], target = 9
// Output: 4
// Explanation: 9 exists in nums and its index is 4
// Example 2:
//
// Input: nums = [-1,0,3,5,9,12], target = 2
// Output: -1
// Explanation: 2 does not exist in nums so return -1
//
void
main (
  void
  )
{
  int  Nums1[] = {-1,0,3,5,9,12};

  printf ("search is %d\n", search (Nums1, 7, 9));
  printf ("search is %d\n", search (Nums1, 7, 2));

}


