#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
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
// Given a circular integer array nums (i.e., the next element of nums[nums.length - 1] is nums[0]),
// return the next greater number for every element in nums.
//
// The next greater number of a number x is the first greater number to its traversing-order next in
// the array, which means you could search circularly to find its next greater number. If it doesn't exist, return -1 for this number.
//
// Runtime: 84 ms
// Memory Usage: 16.7 MB
//
int* nextGreaterElements(int* nums, int numsSize, int* returnSize){
  int       *ReturnBuffer;
  int       *Stack;
  int       Top;
  int       Index;
  int       Num;

  *returnSize = numsSize;
  ReturnBuffer = malloc (numsSize * sizeof (int));
  for (Index = 0; Index < numsSize; Index++) {
    ReturnBuffer[Index] = -1;
  }
  Stack        = malloc (numsSize * sizeof (int));
  Top = 0;
  for (Index = 0; Index < numsSize * 2; Index++) {
    Num = nums[Index % numsSize];
    while (Top != 0 && nums[Stack[Top - 1]] < Num) {
      Top--;
      ReturnBuffer[Stack[Top]] = Num;
    }
    if (Index < numsSize) {
      Stack[Top++] = Index;
    }
  }
  free (Stack);
  return ReturnBuffer;
}
//
// Example 1:
//
// Input: nums = [1,2,1]
// Output: [2,-1,2]
// Explanation: The first 1's next greater number is 2;
// The number 2 can't find next greater number.
// The second 1's next greater number needs to search circularly, which is also 2.
// Example 2:
//
// Input: nums = [1,2,3,4,3]
// Output: [2,3,4,-1,4]
//
void
main (
  void
  )
{
  int Nums1[3] = {1,2,1};
  int Nums2[5] = {1,2,3,4,3};
  int ReturnSize;
  int *ReturnBuffer;

  ReturnBuffer = nextGreaterElements (Nums1, 3, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = nextGreaterElements (Nums2, 5, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
}



