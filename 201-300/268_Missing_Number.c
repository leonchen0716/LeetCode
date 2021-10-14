#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

//
// Given an array nums containing n distinct numbers in the range [0, n],
// return the only number in the range that is missing from the array.
//
// Input: nums = [3,0,1]
// Output: 2
// Explanation: n = 3 since there are 3 numbers, so all numbers are in the range [0,3].
// 2 is the missing number in the range since it does not appear in nums.
//
// Input: nums = [0,1]
// Output: 2
// Explanation: n = 2 since there are 2 numbers, so all numbers are in the range [0,2].
// 2 is the missing number in the range since it does not appear in nums.
//
// Input: nums = [9,6,4,2,3,5,7,0,1]
// Output: 8
// Explanation: n = 9 since there are 9 numbers, so all numbers are in the range [0,9].
// 8 is the missing number in the range since it does not appear in nums.
//
// Input: nums = [0]
// Output: 1
// Explanation: n = 1 since there is 1 number, so all numbers are in the range [0,1].
// 1 is the missing number in the range since it does not appear in nums.
//
// Runtime: 21 ms
// Memory Usage: 6.7 MB
//
int missingNumber(int* nums, int numsSize){
#if 0
  bool  *Record;
  int   Index;

  //
  // My orginal idea is allocate a pool to record the value is whether
  // appear. and check the buffer to find which one is missing.
  //
  Record =  calloc (numsSize + 1, sizeof (bool));
  for (Index = 0; Index < numsSize; Index++) {
    Record[nums[Index]] = true;
  }
  for (Index = 0; Index < numsSize + 1; Index++) {
    if (!Record[Index]) {
      break;
    }
  }
  free (Record);
  return Index;
#endif
  //
  //Runtime: 20 ms
  //Memory Usage: 6.5 MB
  //
  //
  // Sum of 1 to numsSize - sum of array and resulst is the missing value.
  //
//  int   Result;
//  int   Index;
//
//  Result = 0;
//  for (Index = 0; Index < numsSize; Index++) {
//    Result += (Index + 1 - nums[Index]);
//  }
//  return Result;

  int   Total;
  int   Index;

  Total = 0;
  for (Index = 0; Index < numsSize; Index++) {
    Total += nums[Index];
  }
  return ((1 + numsSize) * numsSize) / 2 - Total;

}


int
main (
  void
  )
{
  int Nums  [3] = {3,0,1};
  int Nums1 [2] = {0,1};
  int Nums2 [9] = {9,6,4,2,3,5,7,0,1};
  int Nums3 [1] = {0};

  printf ("The missing number is %d\n", missingNumber(Nums,  3));
  printf ("The missing number is %d\n", missingNumber(Nums1, 2));
  printf ("The missing number is %d\n", missingNumber(Nums2, 9));
  printf ("The missing number is %d\n", missingNumber(Nums3, 1));

}



