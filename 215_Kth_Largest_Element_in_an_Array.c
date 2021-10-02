#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>


int cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}

//
// Given an integer array nums and an integer k, return
// the kth largest element in the array.
//
// Note that it is the kth largest element in the sorted
// order, not the kth distinct element.
//
// Input: nums = [3,2,1,5,6,4], k = 2
// Output: 5
//
// Input: nums = [3,2,3,1,2,4,5,5,6], k = 4
// Output: 4
//
// Runtime: 12 ms
// Memory Usage: 6.5 MB
//
int findKthLargest(int* nums, int numsSize, int k){

  //
  // Just using quick sort to sort the array and pick the numsSize - k as the solution.
  //
  qsort(nums, numsSize, sizeof(int), cmp);

  return nums[numsSize - k];

}

int
main (
  void
  )
{
 int num1s[6] = {3,2,1,5,6,4};
 int num2s[9] = {3,2,3,1,2,4,5,5,6};


  printf ("the 2th largest number is %d\n", findKthLargest (num1s, 6, 2));
  printf ("The 4th largest number is %d\n", findKthLargest (num2s, 9, 4));
}