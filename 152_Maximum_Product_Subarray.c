#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

//
// Given an integer array nums, find a contiguous non-empty subarray within the array that has the largest product, and return the product.
//
// It is guaranteed that the answer will fit in a 32-bit integer.
//
// A subarray is a contiguous subsequence of the array.
//
// Input: nums = [2,3,-2,4]
// Output: 6
// Explanation: [2,3] has the largest product 6.
//
// Input: nums = [-2,0,-1]
// Output: 0
// Explanation: The result cannot be 2, because [-2,-1] is not a subarray.
//
// Runtime: 4 ms
//
// Conclusion: My first solution is better than newer one. I think it should be the original
///            Solutoin only run loop once and the newer solution need run loop twice.
//             Result: 4ms vs 13ms
//
//
int maxProduct(int* nums, int numsSize){
  int   Index;
  int   MinTemp;
  int   MaxTemp;
  int   Max;
  int   Temp;

  if (numsSize == 1) {
    return nums[0];
  }
  MinTemp = nums[0];
  MaxTemp = nums[0];
  Max = MinTemp;

  //
  // The idea is handling 0, positive value and negative value to calculate maximum product value.
  // The final maximum value is what we want. After submissing code, I found the better solution from
  // Leetcode.
  // Runtime: 4 ms
  //
  for (Index = 1; Index < numsSize; Index++) {
//    printf ("Index is %d and value is %d\n", Index, nums[Index]);
    if (nums[Index] == 0) {
      if (Max < 0) {
        Max = 0;
      }
      if (Index < numsSize - 1) {
        MinTemp = nums[Index + 1];
        MaxTemp = nums[Index + 1];
      }
      Index++;
    } else if (nums[Index] > 0) {
      if (MaxTemp > 0) {
        MaxTemp *= nums[Index];
      } else {
        MaxTemp = nums[Index];
      }
      if (MinTemp < 0) {
        MinTemp *= nums[Index];
      } else {
        MinTemp = nums[Index];
      }
    } else {
      Temp = MaxTemp;
      if (MinTemp < 0) {
        MaxTemp = MinTemp * nums[Index];
      } else {
        MaxTemp = nums[Index];
      }
      if (Temp > 0) {
        MinTemp = Temp * nums[Index];
      } else {
        MinTemp = nums[Index];
      }
    }
    if (Max < MaxTemp) {
//      printf ("set max value to %d\n", MaxTemp);
      Max = MaxTemp;
    }
  }
  return Max;

#if 0
  int   Index;
  int   Value;
  int   Max;

  //
  // The max product value must be in the range of two 0. It can be read from
  // left or right. Therefore, parsing from left and right and get the
  // the max product value.
  // Runtime: 13 ms
  //
  Max = nums[0];
  Value = 1;
  for (Index = 0; Index < numsSize; Index++) {
    Value *= nums[Index];
    if (Value == 0) {
      Value = nums[Index];
    }
    if (Max < Value) {
      Max = Value;
    }
  }
  Value = 1;
  for (Index = numsSize - 1; Index >= 0; Index--) {
    Value *= nums[Index];
    if (Value == 0) {
      Value = nums[Index];
    }
    if (Max < Value) {
      Max = Value;
    }
  }

  return Max;
#endif
}


int
main (
  void
)
{
  int nums1[4] = {2,3,-2,4};
  int nums2[3] = {-2,0,-1};
  int nums3[5] = {6, -3, -10, 0, 2};
  int nums4[5] = {-1, -3, -10, 0, 60};
  int nums5[5] =  {-2, -40, 0, -2, -3};
  int nums6[5] =  {0, 0, 0, 0, 0};
  int nums7[5] =  {0, 0, 0, -20, 0};
  int nums8[2] =  {0, -20};
  int nums9[2] =  {-20, 0};
  int nums10[2] =  {-20, 20};

  printf ("The value is %d\n", maxProduct (nums1, 4));
  printf ("The value is %d\n", maxProduct (nums2, 3));
  printf ("The value is %d\n", maxProduct (nums3, 5));
  printf ("The value is %d\n", maxProduct (nums4, 5));
  printf ("The value is %d\n", maxProduct (nums5, 5));
  printf ("The value is %d\n", maxProduct (nums6, 5));
  printf ("The value is %d\n", maxProduct (nums7, 5));
  printf ("The value is %d\n", maxProduct (nums8, 2));
  printf ("The value is %d\n", maxProduct (nums9, 2));
  printf ("The value is %d\n", maxProduct (nums10, 2));
}