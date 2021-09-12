#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
//
//Given a non-empty array of integers nums, every element appears twice except
//for one. Find that single one.
//
//You must implement a solution with a linear runtime complexity and use only
//constant extra space.
//
//Input: nums = [2,2,1]
//Output: 1
//
//Input: nums = [4,1,2,1,2]
//Output: 4
//
//Input: nums = [1]
//Output: 1
//

int singleNumber(int* nums, int numsSize){
  int  Result;
  int  Index;
  //
  // A^A is 0.  ^ all of the vlaues in the array, the result.
  // is the result.
  //
  Result = 0;
  for (Index = 0; Index < numsSize; Index++) {
    Result ^= nums[Index];
  }

  return Result;

}
int
main (
  void
  )
{
  int  Num1[3] = {2,2,1};
  int  Num2[5] = {4,1,2,1,2};
  int  Num3[1] = {1};
  int  Num4[9] = {3,6,7,8,9,3,6,7,8};


  printf ("The candy sum is %d\n", singleNumber (Num1, sizeof(Num1) /sizeof(int)));
  printf ("The candy sum is %d\n", singleNumber (Num2, sizeof(Num2) / sizeof(int)));
  printf ("The candy sum is %d\n", singleNumber (Num3, sizeof(Num3) / sizeof(int)));
  printf ("The candy sum is %d\n", singleNumber (Num4, sizeof(Num4) / sizeof(int)));
}