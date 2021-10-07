#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>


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
// Given an integer array nums, return an array answer such that answer[i] is
// equal to the product of all the elements of nums except nums[i].
//
// The product of any prefix or suffix of nums is guaranteed to fit in a 32-bit
// integer.
//
// You must write an algorithm that runs in O(n) time and without using the division
// operation.
//
// Follow up: Can you solve the problem in O(1) extra space complexity?
// (The output array does not count as extra space for space complexity analysis.)
//
// Input: nums = [1,2,3,4]
// Output: [24,12,8,6]
//
// Input: nums = [-1,1,0,-3,3]
// Output: [0,0,9,0,0]
//
// Runtime: 96 ms
// Memory Usage: 18.9 MB
//
int* productExceptSelf(int* nums, int numsSize, int* returnSize){
  //
  // Looks like it is very easy and we can calculate the production of all values first. and
  // divise the item to calculate the value. But it isn't allowed to use division operation.
  // the second idea is calculate teh forward production and backward production and use the
  // backward part * forward part to get solution.
  // Ex:
  //               1        2       3          4          5
  // Forward       1        2       6         24        120
  // Backward      120     120      60        20          5
  // Result        120     1*60   2*20        6*5        24
  //
  // Looks like it can work. But another resctriction is in O(1) extra space (does not count
  // as extra space for space complexity analysis.)
  //
  // Could we improve this?
  // We could sotre the forward result to result first (not include last item) and use a local
  // variable to store backward value to fill the item
  //

  int   *ReturnBuffer;
  int   BackwardValue;
  int   Index;

  ReturnBuffer = malloc (numsSize * sizeof (int));
  ReturnBuffer[0] = nums[0];
  for (Index = 1; Index < numsSize - 1; Index++) {
    ReturnBuffer[Index] = ReturnBuffer[Index - 1] * nums[Index];
  }
  ReturnBuffer[Index] = ReturnBuffer[Index - 1];

  BackwardValue = nums[numsSize - 1];
  for (Index = numsSize - 2; Index > 0; Index--) {
    ReturnBuffer[Index] = ReturnBuffer[Index - 1] * BackwardValue;
    BackwardValue *= nums[Index];
  }
  ReturnBuffer[0] = BackwardValue;
  *returnSize = numsSize;
  return ReturnBuffer;
}


void
main (
  void
  )
{
  int Nums1[4] = {1,2,3,4};
  int Nums2[5] = {-1,1,0,-3,3};
  int ReturnSize;
  int *ReturnBuffer;

  ReturnBuffer = productExceptSelf (Nums1, 4, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = productExceptSelf (Nums2, 5, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
}



