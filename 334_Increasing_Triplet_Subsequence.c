#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

//
// Given an integer array nums, return true if there exists a triple of indices (i, j, k) such
// that i < j < k and nums[i] < nums[j] < nums[k]. If no such indices exists, return false.
//
// Input: nums = [1,2,3,4,5]
// Output: true
// Explanation: Any triplet where i < j < k is valid.
//
// Input: nums = [5,4,3,2,1]
// Output: false
// Explanation: No triplet exists.
//
// Input: nums = [2,1,5,0,4,6]
// Output: true
// Explanation: The triplet (3, 4, 5) is valid because nums[3] == 0 < nums[4] == 4 < nums[5] == 6.
//
// Runtime: 64 ms
// Memory Usage: 21.9 MB
//
bool increasingTriplet(int* nums, int numsSize){
  int  First;
  int  Second;
  int  Index;

  First = nums[0];
  Second = nums[0];
  for (Index = 1; Index < numsSize; Index++) {
    //
    // first < second < tirde is found so return true.
    //
    if (Second > First && nums[Index] > Second) {
      return true;
    }
    //
    // new found value is smaller than first.
    // update first.
    // If first and seoncd is the same, indicating the
    // second is initilaized so update it together.
    //
    if (nums[Index] <= First) {
      if (First == Second) {
        Second = nums[Index];
      }
      First = nums[Index];
    //
    // new found value is larger than First and smaller than
    // Second or second isn't initialized, update this value to second.
    //
    } else {
      Second = nums[Index];
    }
  }

  return false;
}


int
main (
  void
  )
{
  int Nums1[5] = {1,2,3,4,5};
  int Nums2[5] = {5,4,3,2,1};
  int Nums3[6] = {2,1,5,0,4,6};

  printf ("Is this a triplet? %s\n", increasingTriplet (Nums1, 5) ? "True" : "False");
  printf ("Is this a triplet? %s\n", increasingTriplet (Nums2, 5) ? "True" : "False");
  printf ("Is this a triplet? %s\n", increasingTriplet (Nums3, 6) ? "True" : "False");

}
