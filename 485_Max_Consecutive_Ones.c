#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
//
// Given a binary array nums, return the maximum number of consecutive 1's in the array.
//
// Runtime: 75 ms
// Memory Usage: 7.3 MB
//
int findMaxConsecutiveOnes(int* nums, int numsSize){
  int  TempMax;
  int  Max;
  int  Index;

  Max = 0;
  TempMax = 0;
  for (Index = 0; Index < numsSize; Index++) {
    if (nums[Index] == 1) {
      TempMax++;
      if (Max < TempMax) {
        Max = TempMax;
      }
    } else {
      TempMax = 0;
    }
  }

  return Max;
}
//
// Example 1:
//
// Input: nums = [1,1,0,1,1,1]
// Output: 3
// Explanation: The first two digits or the last three digits are consecutive 1s. The maximum number of consecutive 1s is 3.
// Example 2:
//
// Input: nums = [1,0,1,1,0,1]
// Output: 2
//
void
main (
  void
  )
{
  int Nums1[6] = {1,1,0,1,1,1};
  int Nums2[6] = {1,0,1,1,0,1};
  int Nums3[6] = {1,1,1,1,0,1};
  int Nums4[6] = {0,0,0,0,0,0};
  int Nums5[6] = {1,1,1,1,1,1};

  printf ("The findMaxConsecutiveOnes is %d\n", findMaxConsecutiveOnes (Nums1, 6));
  printf ("The findMaxConsecutiveOnes is %d\n", findMaxConsecutiveOnes (Nums2, 6));
  printf ("The findMaxConsecutiveOnes is %d\n", findMaxConsecutiveOnes (Nums3, 6));
  printf ("The findMaxConsecutiveOnes is %d\n", findMaxConsecutiveOnes (Nums4, 6));
  printf ("The findMaxConsecutiveOnes is %d\n", findMaxConsecutiveOnes (Nums5, 6));
}



