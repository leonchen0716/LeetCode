#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

//
//Given an integer array nums, return the third distinct maximum number in
//this array. If the third maximum does not exist, return the maximum number.
//
// Runtime: 4 ms
// Memory Usage: 6.2 MB
//
int thirdMax(int* nums, int numsSize){
  int FirstMax;
  int SecondMax;
  int ThirdMax;
  int Count;
  int Index;

  FirstMax = nums[0];
  Count = 1;
  for (Index = 1; Index < numsSize; Index++) {
    if (Count == 1) {
      if (nums[Index] == FirstMax) {
        continue;
      } else if (nums[Index] > FirstMax) {
        SecondMax = FirstMax;
        FirstMax = nums[Index];
      } else {
        SecondMax = nums[Index];
      }
      Count++;
    } else {
      if (nums[Index] == FirstMax || nums[Index] == SecondMax) {
        continue;
      } else if (nums[Index] > FirstMax) {
        ThirdMax = SecondMax;
        SecondMax = FirstMax;
        FirstMax   = nums[Index];
      } else if (nums[Index] > SecondMax) {
        ThirdMax = SecondMax;
        SecondMax = nums[Index];
      } else {
        ThirdMax = nums[Index];
      }
      Count++;
      break;
    }
  }
//  printf ("The FirstMax is %d and SecondMax is %d and ThirdMax is %d\n", FirstMax, SecondMax, ThirdMax);
  Index++;
  for (;Index < numsSize; Index++) {
    if (nums[Index] == FirstMax || nums[Index] == SecondMax || nums[Index] == ThirdMax) {
      continue;
    }
    if (nums[Index] > FirstMax) {
      ThirdMax = SecondMax;
      SecondMax = FirstMax;
      FirstMax = nums[Index];
    } else if (nums[Index] > SecondMax) {
      ThirdMax = SecondMax;
      SecondMax = nums[Index];
    } else if (nums[Index] > ThirdMax) {
      ThirdMax = nums[Index];
    }
  }
  return Count == 3 ? ThirdMax : FirstMax;
}
//
// Example 1:
//
// Input: nums = [3,2,1]
// Output: 1
// Explanation:
// The first distinct maximum is 3.
// The second distinct maximum is 2.
// The third distinct maximum is 1.
// Example 2:
//
// Input: nums = [1,2]
// Output: 2
// Explanation:
// The first distinct maximum is 2.
// The second distinct maximum is 1.
// The third distinct maximum does not exist, so the maximum (2) is returned instead.
// Example 3:
//
// Input: nums = [2,2,3,1]
// Output: 1
// Explanation:
// The first distinct maximum is 3.
// The second distinct maximum is 2 (both 2's are counted together since they have the same value).
// The third distinct maximum is 1.
//
void
main (
  void
  )
{
  int Num1[3] = {3, 2, 1};
  int Num2[2] = {1, 2};
  int Num3[4] = {2, 2, 3, 1};
  int Num4[6] = {1,2,2,5,3,5};

//  printf ("thirdMax is %d\n", thirdMax (Num1, 3));
//  printf ("thirdMax is %d\n", thirdMax (Num2, 2));
//  printf ("thirdMax is %d\n", thirdMax (Num3, 4));
  printf ("thirdMax is %d\n", thirdMax (Num4, 6));

}



