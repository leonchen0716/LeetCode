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
// Given an array nums with n integers, your task is to check if
// it could become non-decreasing by modifying at most one element.
//
// We define an array is non-decreasing if nums[i] <= nums[i + 1]
// holds for every i (0-based) such that (0 <= i <= n - 2).
//
// Runtime: 24 ms
// Memory Usage: 6.9 MB
//
bool checkPossibility(int* nums, int numsSize){
  int  Count;
  int  Index;
  int  Temp;

  Count = 0;
  for (Index = 0; Index < numsSize - 1; Index++) {
    if (nums[Index] > nums[Index + 1]) {
      if (Count != 0) {
        return false;
      }
      Count++;
      Temp = nums[Index];
      nums[Index] = nums[Index + 1];
      if (Index != 0 && nums[Index - 1] > nums[Index]) {
        if (nums[Index - 1] > Temp) {
          return false;
        }
        nums[Index] = Temp;
        nums[Index + 1] = Temp;
      }
    }
  }

  return true;
#if 0
  int  Count;
  int  Index;

  //
  // Using greedy method to resolve this
  //
  Count = 0;
  for (Index = 0; Index < numsSize - 1; Index++) {
    if (nums[Index] > nums[Index + 1]) {
      if (Count != 0) {
        return false;
      }
      Count++;
      if (Index != 0 && nums[Index - 1] > nums[Index + 1]) {
        if (nums[Index - 1] > nums[Index]) {
          return false;
        }
        nums[Index + 1] = nums[Index];
      } else {
        nums[Index] = nums[Index + 1];
      }
    }
  }

  return true;
#endif
}
//
// Example 1:
//
// Input: nums = [4,2,3]
// Output: true
// Explanation: You could modify the first 4 to 1 to get a non-decreasing array.
// Example 2:
//
// Input: nums = [4,2,1]
// Output: false
// Explanation: You can't get a non-decreasing array by modify at most one element.
//
void
main (
  void
  )
{
  int Nums1[] = {4,2,3};
  int Nums2[] = {4,2,1};
  int Nums3[] = {5, 7, 1, 8};
  int Nums4[] = {-1, 4, 2, 3};
  int Nums5[] = {3, 4, 2, 3};

  printf ("checkPossibility is %s\n", checkPossibility (Nums1, 3) ? "True" : "False") ; // true
  printf ("checkPossibility is %s\n", checkPossibility (Nums2, 3) ? "True" : "False") ; // false
  printf ("checkPossibility is %s\n", checkPossibility (Nums3, 4) ? "True" : "False") ; // true
  printf ("checkPossibility is %s\n", checkPossibility (Nums4, 4) ? "True" : "False") ; // true
  printf ("checkPossibility is %s\n", checkPossibility (Nums5, 4) ? "True" : "False") ; // false
}


