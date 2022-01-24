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
// You are given an integer array nums of length n where nums is a
// permutation of the numbers in the range [0, n - 1].
//
// You should build a set s[k] = {nums[k], nums[nums[k]], nums[nums[nums[k]]], ... }
// subjected to the following rule:
//
// The first element in s[k] starts with the selection of the element nums[k] of index = k.
// The next element in s[k] should be nums[nums[k]], and then nums[nums[nums[k]]], and so on.
// We stop adding right before a duplicate element occurs in s[k].
// Return the longest length of a set s[k].
//
//int arrayNesting(int* nums, int numsSize){
//  int FitValue;
//  int MaxSize;
//  int Size;
//  int Nest;
//  int Prev;
//  int Index;
//
//  FitValue = (numsSize + 1) / 2;
//  MaxSize = 0;
//  for (Index = 0; Index < numsSize; Index++) {
//    if (nums[Index] == -1) {
//      continue;
//    }
//    Size = 0;
//    Nest = Index;
//    while (nums[Nest] != -1) {
//      Prev = Nest;
//      Nest = nums[Nest];
//      nums[Prev] = -1;
//      Size++;
//    }
//    if (Size >= FitValue) {
//      return Size;
//    }
//    if (MaxSize < Size) {
//      MaxSize = Size;
//    }
//  }
//  return MaxSize;
//}

//
// You are given an integer array nums of length n where nums is a
// permutation of the numbers in the range [0, n - 1].
//
// You should build a set s[k] = {nums[k], nums[nums[k]], nums[nums[nums[k]]], ... }
// subjected to the following rule:
//
// The first element in s[k] starts with the selection of the element nums[k] of index = k.
// The next element in s[k] should be nums[nums[k]], and then nums[nums[nums[k]]], and so on.
// We stop adding right before a duplicate element occurs in s[k].
// Return the longest length of a set s[k].
//
// Runtime: 192 ms
// Memory Usage: 12.4 MB
//
int arrayNesting(int* nums, int numsSize){
  int MaxSize;
  int Size;
  int Nest;
  int Prev;
  int Index;

  MaxSize = 0;
  for (Index = 0; Index < numsSize; Index++) {
    if (nums[Index] == -1) {
      continue;
    }
    Size = 0;
    Nest = Index;
    while (nums[Nest] != -1) {
      Prev = Nest;
      Nest = nums[Nest];
      nums[Prev] = -1;
      Size++;
    }
    if (MaxSize < Size) {
      MaxSize = Size;
    }
  }
  return MaxSize;
}

//
// Input: nums = [5,4,0,3,1,6,2]
// Output: 4
// Explanation:
// nums[0] = 5, nums[1] = 4, nums[2] = 0, nums[3] = 3, nums[4] = 1, nums[5] = 6, nums[6] = 2.
// One of the longest sets s[k]:
// s[0] = {nums[0], nums[5], nums[6], nums[2]} = {5, 6, 2, 0}
// Example 2:
//
// Input: nums = [0,1,2]
// Output: 1
//
void
main (
  void
  )
{
  int Nums1[7] = {5,4,0,3,1,6,2};
  int Nums2[3]  = {0,1,2};

  printf ("arrayNesting is %d\n", arrayNesting (Nums1, 7));
  printf ("arrayNesting is %d\n", arrayNesting (Nums2, 3));

}