#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

int Cmp (const void *a, const void *b) {

  return *(int *)a - *(int *)b;
}
//
// We define a harmonious array as an array where the difference between
// its maximum value and its minimum value is exactly 1.
//
// Given an integer array nums, return the length of its longest harmonious
// subsequence among all its possible subsequences.
//
// A subsequence of array is a sequence that can be derived from the array
// by deleting some or no elements without changing the order of the remaining elements.
//
// Runtime: 115 ms
// Memory Usage: 8.6 MB
//
int findLHS(int* nums, int numsSize){
  int  Index;
  int  Max;
  int  Count1;
  int  Count2;

  qsort (nums, numsSize, sizeof (int), Cmp);
  PrintArray (nums, numsSize);
  Max = 0;
  Count1 = 1;
  Count2 = 0;
  for (Index = 1; Index < numsSize; Index++) {
    if (nums[Index] == nums[Index - 1]) {
      Count1++;
    } else {
      if (Count2 != 0 && Max < Count1 + Count2) {
        Max = Count1 + Count2;
      }
      if (nums[Index] - nums[Index - 1] == 1) {
        Count2 = Count1;
      } else {
        Count2 = 0;
      }
      Count1 = 1;

    }
  }
  if (Count2 != 0 && Max < Count1 + Count2) {
    Max = Count1 + Count2;
  }

  return Max;
}
//
// Example 1:
// Input: nums = [1,3,2,2,5,2,3,7]
// Output: 5
// Explanation: The longest harmonious subsequence is [3,2,2,2,3].
//
// Example 2:
// Input: nums = [1,2,3,4]
// Output: 2
//
// Example 3:
// Input: nums = [1,1,1,1]
// Output: 0
//
void
main (
  void
  )
{
  int Nums1[8] = {1,3,2,2,5,2,3,7};
  int Nums2[4] = {1,2,3,4};
  int Nums3[5] = {1,1,1,1};
  int Nums4[9] = {1,3,2,2,-3,2,3,-2,2};

  printf ("findLHS is %d\n", findLHS (Nums1, 8));
  printf ("findLHS is %d\n", findLHS (Nums2, 4));
  printf ("findLHS is %d\n", findLHS (Nums3, 4));
  printf ("findLHS is %d\n", findLHS (Nums4, 9));

}
