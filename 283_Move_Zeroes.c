#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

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
// Given an integer array nums, move all 0's to the end of it while
// maintaining the relative order of the non-zero elements.
//
// Note that you must do this in-place without making a copy of the array.
//
// Input: nums = [0,1,0,3,12]
// Output: [1,3,12,0,0]
//
// Input: nums = [0]
// Output: [0]
//
// Runtime: 68 ms
// Memory Usage: 15.3 MB
//
void moveZeroes(int* nums, int numsSize){
  int  Index;
  int  NonZero;

  //
  // Only put non-zero value to array. the remaining part
  // fills 0.
  //
  NonZero = 0;
  for (Index = 0; Index < numsSize; Index++) {
    if (nums[Index] != 0) {
      nums[NonZero++] = nums[Index];
    }
  }
  for (Index = NonZero ;Index < numsSize; Index++) {
    nums[Index] = 0;
  }
}

int
main (
  void
  )
{
  int Nums1[5] = {0,1,0,3,12};
  int Nums2[1] = {0};

  PrintArray (Nums1, 5);
  moveZeroes (Nums1, 5);
  PrintArray (Nums1, 5);

  PrintArray (Nums2, 1);
  moveZeroes (Nums2, 1);
  PrintArray (Nums2, 1);
}



