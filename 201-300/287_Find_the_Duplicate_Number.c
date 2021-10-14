#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

//
// Given an array of integers nums containing n + 1 integers where each integer
// is in the range [1, n] inclusive.
//
// There is only one repeated number in nums, return this repeated number.
//
// You must solve the problem without modifying the array nums and uses only
// constant extra space.
//
// Input: nums = [1,3,4,2,2]
// Output: 2
//
// Input: nums = [3,1,3,4,2]
// Output: 3
//
// Input: nums = [1,1]
// Output: 1
//
// Input: nums = [1,1,2]
// Output: 1
//
// Runtime: 80 ms
// Memory Usage: 12.2 MB
//
int findDuplicate(int* nums, int numsSize){
  int  Slow;
  int  Fast;

  //
  // Refer to the algorithm from 142_Linked_List_Cycle_II
  //
  Slow = nums[0];
  Fast = nums[0];
  while (true) {
    Slow = nums[Slow];
    Fast = nums[nums[Fast]];
    if (Slow == Fast) {
      break;
    }
  }
  Slow = nums[0];

  while (Slow != Fast) {
    Slow = nums[Slow];
    Fast = nums[Fast];
  }
  return Fast;
}


int
main (
  void
  )
{
  int  Nums1[5] = {1,3,4,2,2};
  int  Nums2[5] = {3,1,3,4,2};
  int  Nums3[2] = {1,1};
  int  Nums4[3] = {1,1,2};
  int  Nums5[5] = {2,2,2,2,2};

  printf ("The duplicated number is %d\n", findDuplicate (Nums1, 5));
  printf ("The duplicated number is %d\n", findDuplicate (Nums2, 5));
  printf ("The duplicated number is %d\n", findDuplicate (Nums3, 2));
  printf ("The duplicated number is %d\n", findDuplicate (Nums4, 3));
  printf ("The duplicated number is %d\n", findDuplicate (Nums5, 5));
}



