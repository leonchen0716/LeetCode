#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

int cmp (const void *a, const void *b) {
  return *(int *)a - *(int *)b;
}
//
// Given an integer array nums, you need to find one continuous subarray that
// if you only sort this subarray in ascending order, then the whole array
//   will be sorted in ascending order.
//
// Return the shortest such subarray and output its length.
//
// Runtime: 60 ms
// Memory Usage: 8.5 MB
//
int findUnsortedSubarray(int* nums, int numsSize){
  int  *Sorted;
  int  Left;
  int  Right;

  //
  // sorting solution is easy to understand. but the time complexity is
  // O(nlogn), need to think how to improve to O (n)
  //
  Sorted = malloc (numsSize * sizeof (int));
  memcpy (Sorted, nums, numsSize * sizeof (int));
  qsort (Sorted, numsSize, sizeof (int), cmp);

  Left = 0;

  while (Left < numsSize && nums[Left] == Sorted[Left]) {
    Left++;
  }

  Right = numsSize - 1;
  while (Right > Left && nums[Right] == Sorted[Right]) {
    Right--;
  }
  free (Sorted);

 return Right - Left + 1;

}
//
// Input: nums = [2,6,4,8,10,9,15]
// Output: 5
// Explanation: You need to sort [6, 4, 8, 10, 9] in ascending order to make the whole array sorted in ascending order.
// Example 2:
//
// Input: nums = [1,2,3,4]
// Output: 0
// Example 3:
//
// Input: nums = [1]
// Output: 0
//
void
main (
  void
  )
{
  int  Nums1[7] = {2,6,4,8,10,9,15};
  int  Nums2[4] = {1,2,3,4};
  int  Nums3[1] = {1};

  printf ("The findUnsortedSubarray is %d\n", findUnsortedSubarray (Nums1, 7));
  printf ("The findUnsortedSubarray is %d\n", findUnsortedSubarray (Nums2, 4));
  printf ("The findUnsortedSubarray is %d\n", findUnsortedSubarray (Nums3, 1));
}
