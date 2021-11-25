#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>



typedef struct {
  int  NumsSize;
  int  *Totals;
} NumArray;


NumArray* numArrayCreate(int* nums, int numsSize) {
  NumArray    *Array;
  int         Index;

  Array = (NumArray *)malloc (sizeof (NumArray));
  Array->NumsSize = numsSize;
  Array->Totals = (int *)malloc (numsSize * sizeof (int));
  Array->Totals[0] = nums[0];
  for (Index = 1; Index < numsSize; Index++) {
    Array->Totals[Index] = Array->Totals[Index - 1] + nums[Index];
  }

  return Array;
}

int numArraySumRange(NumArray* obj, int left, int right) {
  if (left == 0) {
    return obj->Totals[right];
  }
  return obj->Totals[right] - obj->Totals[left -1];
}

void numArrayFree(NumArray* obj) {
  free (obj->Totals);
  free (obj);
}

//
//Given an integer array nums, handle multiple queries of the following type:
//
//Calculate the sum of the elements of nums between indices left and right inclusive where left <= right.
//Implement the NumArray class:
//
//NumArray(int[] nums) Initializes the object with the integer array nums.
//int sumRange(int left, int right) Returns the sum of the elements of nums between indices left and right inclusive
//(i.e. nums[left] + nums[left + 1] + ... + nums[right]).
//
// Input
// ["NumArray", "sumRange", "sumRange", "sumRange"]
// [[[-2, 0, 3, -5, 2, -1]], [0, 2], [2, 5], [0, 5]]
// Output
// [null, 1, -1, -3]
//
// Explanation
// NumArray numArray = new NumArray([-2, 0, 3, -5, 2, -1]);
// numArray.sumRange(0, 2); // return (-2) + 0 + 3 = 1
// numArray.sumRange(2, 5); // return 3 + (-5) + 2 + (-1) = -1
// numArray.sumRange(0, 5); // return (-2) + 0 + 3 + (-5) + 2 + (-1) = -3
//
// Runtime: 25 ms
// Memory Usage: 11.2 MB
//
int
main (
  void
  )
{
  int Nums[6] = {-2, 0, 3, -5, 2, -1};
  NumArray    *Array;

  Array = numArrayCreate (Nums, 6);

  printf ("The range is %d\n", numArraySumRange (Array, 0, 2));
  printf ("The range is %d\n", numArraySumRange (Array, 2, 5));
  printf ("The range is %d\n", numArraySumRange (Array, 0, 5));

}



