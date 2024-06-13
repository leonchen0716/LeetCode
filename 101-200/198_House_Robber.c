#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>


#define MAX(a,b) ((a) > (b) ? (a): (b))
//
// You are a professional robber planning to rob houses along a street. Each house has a certain
// amount of money stashed, the only constraint stopping you from robbing each of them is that
// adjacent houses have security systems connected and it will automatically contact the police
// if two adjacent houses were broken into on the same night.
//
// Given an integer array nums representing the amount of money of each house, return the maximum
// amount of money you can rob tonight without alerting the police.
//
// Input: nums = [1,2,3,1]
// Output: 4
// Explanation: Rob house 1 (money = 1) and then rob house 3 (money = 3).
// Total amount you can rob = 1 + 3 = 4.
//
// Input: nums = [2,7,9,3,1]
// Output: 12
// Explanation: Rob house 1 (money = 2), rob house 3 (money = 9) and rob house 5 (money = 1).
// Total amount you can rob = 2 + 9 + 1 = 12.
//
// Runtime: 0 ms
// Memory Usage: 6.1 MB
//
int rob(int* nums, int numsSize){
#if 0
  int  *Dp;
  int  Result;
  int  Index;

  if (numsSize <= 1) {
    return nums[0];
  }

  Dp = malloc (numsSize * sizeof (int));
  Dp[0] = nums[0];
  Dp[1] = MAX (nums[0], nums[1]);

  for (Index = 2; Index < numsSize; Index++) {
    Dp[Index] = MAX (Dp[Index - 1], nums[Index] + Dp[Index - 2]);
  }

  Result = Dp[numsSize - 1];
  free (Dp);
  return Result;
#endif
  //
  // Practice on 2024/06/13
  //
  int    *Dp;
  int    Index;

  //
  // Reserve 2 extra elements to store the value which can be used for original
  // Index 0 and Index 1.
  //
  Dp = (int *)calloc (numsSize + 2, sizeof (int));
  for (Index = 2; Index < numsSize + 2; Index++) {
    Dp[Index] = MAX (Dp[Index - 1], nums[Index - 2] + Dp[Index - 2]);
  }
  return Dp[numsSize + 1];
}


int
main (
  void
  )
{
  int nums1[4] = {1,2,3,1};
  int nums2[5] = {2,7,9,3,1};

  printf ("The max vlaue is %d\n", rob (nums1, 4));
  printf ("The max vlaue is %d\n", rob (nums2, 5));
}