#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "uthash.h"

int cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}
//
// Given an integer array nums of size n, return the minimum number of moves
// required to make all array elements equal.
//
// In one move, you can increment or decrement an element of the array by 1.
//
// Test cases are designed so that the answer will fit in a 32-bit integer.
//
// Runtime: 8 ms
// Memory Usage: 6.6 MB
//
int minMoves2(int* nums, int numsSize){

//
// Great explanation from https://leetcode.com/problems/minimum-moves-to-equal-array-elements-ii/discuss/94932/Why-median-is-better-than-average
//
// I have a simpler proof. The meet point must be somewhere between current min and max.
// No matter which point you pick, the total running length for min and max is the same,
// i.e. abs(min_point-meet_point)+abs(max_point-meet_point) = SOME_CONSTANT.
//
// So, we can effectively reduce the problem size from n to n-2 by discarding min and
// max points. Do you see it? That is the definition of median, isn't it?
//
// Let's have an example. suppose we have an array, [1,2,3,4,5,6,7]. The meet point must
// lie between 1 and 7. For any value in this range, the total running length for 1 and 7
// is the same. So, array => [2,3,4,5,6]...
//
  int Left;
  int Right;
  int Count;

  qsort(nums, numsSize, sizeof(int), cmp);

  Count = 0;
  Left = 0;
  Right = numsSize - 1;

  while (Left < Right) {
    Count += nums[Right] - nums[Left];
    Left++;
    Right--;
  }
  return Count;

}
//
// Example 1:
//
// Input: nums = [1,2,3]
// Output: 2
// Explanation:
// Only two moves are needed (remember each move increments or decrements one element):
// [1,2,3]  =>  [2,2,3]  =>  [2,2,2]
// Example 2:
//
// Input: nums = [1,10,2,9]
// Output: 16
//
void
main (
  void
  )
{
  int Nums1[3] = {1,2,3};
  int Nums2[4] = {1,10,2,9};

  printf ("minMoves2 is %d\n", minMoves2 (Nums1, 3));
  printf ("minMoves2 is %d\n", minMoves2 (Nums2, 4));

}
