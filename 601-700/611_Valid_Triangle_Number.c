#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"
int Cmp (const void *a, const void *b) {
  return *(int *)a - *(int *)b;
}
//
// Given an integer array nums, return the number of triplets
// chosen from the array that can make triangles if we take them
// as side lengths of a triangle.
//
// Runtime: 40 ms
// Memory Usage: 5.8 MB
//
int triangleNumber(int* nums, int numsSize){
  int Right;
  int Left;
  int Index;
  int Count;
  //
  // For my intuitive idea is sort + binrary search.
  // Finally, I realize the binary search is unnecessary.
  // the better method is sort + two pointer
  //
  qsort (nums, numsSize, sizeof (int), Cmp);
  Count = 0;
  for (Index = numsSize - 1; Index >= 2; Index--) {
    Right = Index - 1;
    Left = 0;
    while (Right > Left) {
      if (nums[Left] + nums[Right] > nums[Index]) {
        Count += Right - Left;
        Right--;
      } else {
        Left++;
      }
    }
  }
  return Count;
}
//
// Example 1:
// Input: nums = [2,2,3,4]
// Output: 3
// Explanation: Valid combinations are:
// 2,3,4 (using the first 2)
// 2,3,4 (using the second 2)
// 2,2,3
//
// Example 2:
// Input: nums = [4,2,3,4]
// Output: 4
//
void
main (
  void
  )
{
  int Nums1[4] = {2,2,3,4};
  int Nums2[4] = {4,2,3,4};

  printf ("triangleNumber is %d\n", triangleNumber (Nums1, 4));
  printf ("triangleNumber is %d\n", triangleNumber (Nums2, 4));
}