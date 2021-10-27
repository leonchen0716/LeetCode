#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

//
// Given a sorted integer array nums and an integer n, add/patch elements to the array
// such that any number in the range [1, n] inclusive can be formed by the sum of
// some elements in the array.
//
// Return the minimum number of patches required.
//
// Input: nums = [1,3], n = 6
// Output: 1
// Explanation:
// Combinations of nums are [1], [3], [1,3], which form possible sums of: 1, 3, 4.
// Now if we add/patch 2 to nums, the combinations are: [1], [2], [3], [1,3], [2,3], [1,2,3].
// Possible sums are 1, 2, 3, 4, 5, 6, which now covers the range [1, 6].
// So we only need 1 patch.
//
// Input: nums = [1,5,10], n = 20
// Output: 2
// Explanation: The two patches can be [2, 4].
//
// Input: nums = [1,2,2], n = 5
// Output: 0
//
// Runtime: 4 ms
// Memory Usage: 6.5 MB
//
int minPatches(int* nums, int numsSize, int n){
  int         Count;
  long long   Miss;
  int         Index;
//
//  Great explantion copied from LeetCode......
//  https://leetcode.com/problems/patching-array/discuss/78488/Solution-%2B-explanation
//  Explanation
//  Let miss be the smallest sum in [0,n] that we might be missing. Meaning we
//  already know we can build all sums in [0,miss). Then if we have a number
//  num <= miss in the given array, we can add it to those smaller sums to build all
//  sums in [0,miss+num). If we don't, then we must add such a number to the array,
//   and it's best to add miss itself, to maximize the reach.
//
//  Example:
//  Let's say the input is nums = [1, 2, 4, 13, 43] and n = 100. We need to ensure that
//  all sums in the range [1,100] are possible.Using the given numbers 1, 2 and 4, we can
//  already build all sums from 0 to 7, i.e., the range [0,8). But we can't build the sum 8,
//  and the next given number (13) is too large. So we insert 8 into the array. Then we can
//  build all sums in [0,16).Do we need to insert 16 into the array? No! We can already build the
//  sum 3, and adding the given 13 gives us sum 16. We can also add the 13 to the other sums,
//  extending our range to [0,29). And so on. The given 43 is too large to help with sum 29,
//  so we must insert 29 into our array. This extends our range to [0,58). But then the 43
//  becomes useful and expands our range to [0,101). At which point we're done.
//
  Miss = 1;
  Count = 0;
  Index = 0;
  while (Miss <= n) {
    if (Index < numsSize && nums[Index] <= Miss) {
      Miss += nums[Index++];
    } else {
//      printf ("Patch %lld\n", Miss);
      Miss += Miss;
      Count++;
    }
  }
  return Count;
}

int
main (
  void
  )
{
  int Nums1[2] = {1,3};
  int Nums2[3] = {1, 5, 10};
  int Nums3[3] = {1, 2, 2};
  int Nums4[5] = {1, 2, 4, 13, 43};


  printf ("The minimum patch numbers is %d\n", minPatches (Nums1, 2, 6));
  printf ("The minimum patch numbers is %d\n", minPatches (Nums2, 3, 20));
  printf ("The minimum patch numbers is %d\n", minPatches (Nums3, 3, 5));
  printf ("The minimum patch numbers is %d\n", minPatches (Nums4, 5, 100));
}








