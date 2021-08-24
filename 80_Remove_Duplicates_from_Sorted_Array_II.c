#include <stdio.h>
#include <stdLib.h>
#include <stdbool.h>

//
// Given an integer array nums sorted in non-decreasing order, remove some duplicates in-place such that each unique element
// appears at most twice. The relative order of the elements should be kept the same.
//
// Since it is impossible to change the length of the array in some languages, you must instead have the result be placed in the
// first part of the array nums. More formally, if there are k elements after removing the duplicates, then the first k elements
// of nums should hold the final result. It does not matter what you leave beyond the first k elements.
//
// Return k after placing the final result in the first k slots of nums.
//
// Do not allocate extra space for another array. You must do this by modifying the input array in-place with O(1) extra memory.
//
//Input: nums = [1,1,1,2,2,3]
//Output: 5, nums = [1,1,2,2,3,_]
//
int removeDuplicates(int* nums, int numsSize){
  int Index;
  int Last;
  int DupCount;

  if (numsSize <= 2) {
    return numsSize;
  }

  Last   = 1;
  for (Index = 1, DupCount = 1; Index < numsSize; Index++) {
    DupCount = nums[Index] == nums[Index - 1] ? DupCount + 1 : 1;
    if (DupCount <= 2) {
      nums[Last++] = nums[Index];
    }
  }
  return Last;
}


void
main (
  void
  )
{
  int Nums[9] = {0,0,1,1,1,1,2,3,3};
  int Nums2[6] = {1,1,1,2,2,3};
  int Count;
  int Index;

  Count = removeDuplicates (Nums, sizeof (Nums) / sizeof (int));

  printf ("\n");
  for (Index = 0; Index < Count; Index++) {
    printf ("  %d\n", Nums[Index]);
  }
  printf ("\n");

  Count = removeDuplicates (Nums2, sizeof (Nums2) / sizeof (int));

  printf ("\n");
  for (Index = 0; Index < Count; Index++) {
    printf ("  %d\n", Nums2[Index]);
  }
  printf ("\n");
}