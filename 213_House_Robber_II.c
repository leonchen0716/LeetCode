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
int Myrob(int* nums, int numsSize){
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
}

//
// You are a professional robber planning to rob houses along a street.
// Each house has a certain amount of money stashed. All houses at this
// place are arranged in a circle. That means the first house is the
// neighbor of the last one. Meanwhile, adjacent houses have a security
// system connected, and it will automatically contact the police if two
//   adjacent houses were broken into on the same night.
//
// Given an integer array nums representing the amount of money of each house,
// return the maximum amount of money you can rob tonight without alerting the
// police.
//
// Input: nums = [2,3,2]
// Output: 3
// Explanation: You cannot rob house 1 (money = 2) and then rob house 3 (money = 2), because they are adjacent houses.
//
// Input: nums = [1,2,3,1]
// Output: 4
// Explanation: Rob house 1 (money = 1) and then rob house 3 (money = 3).
// Total amount you can rob = 1 + 3 = 4.
//
// Input: nums = [1,2,3]
// Output: 3
//
// Runtime: 0 ms
// Memory Usage: 6 MB
//
int rob(int* nums, int numsSize){
  if (numsSize == 0) {
    return 0;
  } else if (numsSize == 1) {
    return nums[0];
  }
  return MAX (Myrob (nums, numsSize - 1), Myrob (nums + 1, numsSize - 1));
}

int
main (
  void
  )
{
  int nums1[3] = {2,3,2};
  int nums2[4] = {1,2,3,1};
  int nums3[3] = {1,2,3};


  printf ("The max vlaue is %d\n", rob (nums1, 3));
  printf ("The max vlaue is %d\n", rob (nums2, 4));
  printf ("The max vlaue is %d\n", rob (nums3, 3));
}