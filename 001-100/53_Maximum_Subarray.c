#include <stdio.h>
//#include <stdbool.h>
#include <stdlib.h>

#include <stdio.h>


//
// My solution is very slow, need check why.
//
//
// Given an integer array nums, find the contiguous subarray (containing at least one number) which has the largest
// sum and return its sum. A subarray is a contiguous part of an array.
// ex:
// Input: nums = [-2,1,-3,4,-1,2,1,-5,4]
// Output: 6
// Explanation: [4,-1,2,1] has the largest sum = 6.
//
//int maxSubArray(int* nums, int numsSize){
//
//  int  MaxValue;
//  int  *Record;
//  int  Index;
//  int  Index2;
//
//  Record = (int *)calloc (numsSize, sizeof (int));
//  for (Index = 0; Index < numsSize; Index++) {
//    Record[0] += nums[Index];
//  }
//  MaxValue = Record[0];
//
//  for (Index = numsSize - 1; Index > 0; Index--) {
//    Record [numsSize - Index] = Record [numsSize - Index - 1] - nums[numsSize - Index - 1];
//    if (Record [numsSize - Index] > MaxValue) {
//      MaxValue = Record [numsSize - Index];
//    }
//    for (Index2 = numsSize - Index - 1; Index2 >= 0; Index2--) {
//      Record [Index2] = Record [Index2] -  nums[Index2 + Index];
//      if (Record [Index2] > MaxValue) {
//        MaxValue = Record [Index2];
//      }
//    }
//  }
//
//
//  free (Record);
//
//  return MaxValue;
//}


//
// solution from LeetCode. Need Check why
// The solution is better than mine
//
int maxSubArray(int* nums, int numsSize){
    int max = nums[0];
    int currentMax = nums[0];
    //
    // This is Kadane's algorithm
    // 1. Using current max and best max to store different purpose max value.
    // 2. Because the value can be negative value so the current max will not be the best value.
    // 3. current max value should be updated is the newly found array item is larger than current max value (current
    //    Cumulative value.
    // 4. Check if any current value is larger than best max value in very loop. Once found, update best max value.
    //
    for (int i = 1; i < numsSize; i++) {
        currentMax += nums[i];
        if (currentMax < nums[i]) {
            currentMax = nums[i];
        }
        if (max < currentMax) {
            max = currentMax;
        }
    }
    return max;
}
//
// Using dynamic programming algorithm to record the result to improve
// performance.
//
int main(void) {

  int nums[] = {-2,1,-3,4,-1,2,1,-5,4};
  int nums1[] = {1, -3, 4, 2};
  int nums2[] = {1};
  int nums3[] = {5,4,-1,7,8};
  printf ("The max value is %d\n", maxSubArray (nums, sizeof (nums) / sizeof (int) ));
  printf ("The max value is %d\n", maxSubArray (nums1, sizeof (nums1) / sizeof (int) ));
  printf ("The max value is %d\n", maxSubArray (nums2, sizeof (nums2) / sizeof (int) ));
  printf ("The max value is %d\n", maxSubArray (nums3, sizeof (nums3) / sizeof (int) ));
}

