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

#define SWAP(x, y) \
    int tmp = x;\
    x = y;\
    y = tmp;

void ReverseNums (int* nums, int numsSize) {
  int Index;
  //
  // Not find nextPermutation so revert it.
  //
  for (Index = 0; Index < numsSize / 2; Index++) {
    SWAP (nums[Index], nums[numsSize - 1 - Index]);
  }

}

void nextPermutation(int* nums, int numsSize){
  int Index;
  int Index1;

  if (nums == NULL || numsSize == 1) {
    return;
  }
  //
  // From End to find first item Index is larger than Item Index - 1
  //
  for (Index = numsSize - 1; Index > 0; Index--) {
    if (nums[Index] > nums[Index - 1]) {
      break;
    }
  }

  //
  // If find any nextPermutation
  //
  if (Index != 0) {
    //
    // Find the latest max vlaue and latest max Index in [Index - (numsSize - 1)]
    //
    for (Index1 = Index + 1; Index1 < numsSize; Index1++) {
      if (nums[Index1] <= nums[Index - 1]) {
        break;
      }
    }

    SWAP (nums[Index1 - 1], nums[Index - 1]);
    ReverseNums (&nums[Index], numsSize - Index);
    return;
  }
  ReverseNums (nums, numsSize);
  return;
}

//
//Given a positive integer n, find the smallest integer which has exactly the same digits
//existing in the integer n and is greater in value than n. If no such positive integer
//  exists, return -1.
//
//Note that the returned integer should fit in 32-bit integer, if there is a valid answer
//but it does not fit in 32-bit integer, return -1.
//
// Runtime: 0 ms
// Memory Usage: 5.5 MB
//
int nextGreaterElement(int n){
  int Buffer[20];
  int  Size;
  long long Value;
  int  Index;
  int  CurrentValue;

  //
  // Using 31_Next_Permutation.c solution to implement this.
  //
  CurrentValue = n;
  for (Index = 0; CurrentValue != 0; Index++) {
    Buffer[Index] = CurrentValue % 10;
    CurrentValue /= 10;
  }
  Size = Index;
  ReverseNums (Buffer, Size);
  nextPermutation (Buffer, Size);
  Value = 0;
  for (Index = 0; Index < Size; Index++) {
    Value = Value * 10 + Buffer[Index];
  }


  if (Value <= n || Value > INT_MAX) {
    return -1;
  }
  return Value;
}


//
// Example 1:
//
// Input: n = 12
// Output: 21
// Example 2:
//
// Input: n = 21
// Output: -1
//
void
main (
  void
  )
{
  printf ("nextGreaterElement is %d\n",  nextGreaterElement (12));
  printf ("nextGreaterElement is %d\n",  nextGreaterElement (21));
  printf ("nextGreaterElement is %d\n",  nextGreaterElement (125330));
}



