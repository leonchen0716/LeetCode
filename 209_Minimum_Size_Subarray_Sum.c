#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
//
// Given an array of positive integers nums and a positive integer target, return
// the minimal length of a contiguous subarray [numsl, numsl+1, ..., numsr-1, numsr]
// of which the sum is greater than or equal to target. If there is no such subarray,
// return 0 instead.
//
// Input: target = 7, nums = [2,3,1,2,4,3]
// Output: 2
// Explanation: The subarray [4,3] has the minimal length
// under the problem constraint.
//
// Input: target = 4, nums = [1,4,4]
// Output: 1
//
// Input: target = 11, nums = [1,1,1,1,1,1,1,1]
// Output: 0
//
// Runtime: 4 ms
// Memory Usage: 7.3 MB
//
int minSubArrayLen(int target, int* nums, int numsSize){
  int  Start;
  int  End;
  int  Total;
  int  MinLen;

  Start  = 0;
  MinLen = 0;
  Total  = 0;
  End    = 0;

  while (End < numsSize) {
    Total += nums[End];
    End++;
    while (Total >= target) {
      if (MinLen == 0 || MinLen > End - Start) {
        MinLen = End - Start;
        if (MinLen == 1) {
          return 1;
        }
      }
      Total -= nums[Start];
      Start++;
    }
  }
  return MinLen;

}
void
main (
  void
  )
{
  int   Nums1[6] = {2,3,1,2,4,3};
  int   Nums2[3] = {1,4,4};
  int   Nums3[8] = {1,1,1,1,1,1,1,1};
  int   Nums4[5] = {1,2,3,4,5};

  printf ("the min subarray length is %d\n", minSubArrayLen (7,  Nums1, 6));
  printf ("the min subarray length is %d\n", minSubArrayLen (4,  Nums2, 3));
  printf ("the min subarray length is %d\n", minSubArrayLen (11, Nums3, 8));
  printf ("the min subarray length is %d\n", minSubArrayLen (11, Nums4, 5));
}