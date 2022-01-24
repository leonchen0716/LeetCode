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
// Given an integer array nums, find three numbers whose product
// is maximum and return the maximum product.
//
// Runtime: 86 ms
// Memory Usage: 7.1 MB
//
int maximumProduct(int* nums, int numsSize){
  int Max1;
  int Max2;
  int Max3;

  int Min1;
  int Min2;
  int Index;
  int Res;

  Max1 = INT_MIN;
  Max2 = INT_MIN;
  Max3 = INT_MIN;

  Min1 = INT_MAX;
  Min2 = INT_MAX;

  for (Index = 0; Index < numsSize; Index++) {
    if (nums[Index] > Max1) {
      Max3 = Max2;
      Max2 = Max1;
      Max1 = nums[Index];
    } else if (nums[Index] > Max2) {
      Max3 = Max2;
      Max2 = nums[Index];
    } else if (nums[Index] > Max3) {
      Max3 = nums[Index];
    }

    if (nums[Index] < Min1) {
      Min2 = Min1;
      Min1 = nums[Index];
    } else if (nums[Index] < Min2) {
      Min2 = nums[Index];
    }
  }
  return Max1 * Max2 * Max3 > Max1 * Min1 * Min2 ? Max1 * Max2 * Max3 : Max1 * Min1 * Min2;

}
//
// Example 1:
//
// Input: nums = [1,2,3]
// Output: 6
// Example 2:
//
// Input: nums = [1,2,3,4]
// Output: 24
// Example 3:
//
// Input: nums = [-1,-2,-3]
// Output: -6
//
void
main (
  void
  )
{
  int  Nums1[3] = {1, 2, 3};
  int  Nums2[4] = {1,2,3,4};
  int  Nums3[3] = {-1,-2,-3};
  int  Nums4[4] = {-1,-2,-3, 5};

  printf ("maximumProduct is %d\n", maximumProduct (Nums1, 3));
  printf ("maximumProduct is %d\n", maximumProduct (Nums2, 4));
  printf ("maximumProduct is %d\n", maximumProduct (Nums3, 3));
  printf ("maximumProduct is %d\n", maximumProduct (Nums4, 4));
}