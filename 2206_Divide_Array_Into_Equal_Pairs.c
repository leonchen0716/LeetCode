#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

//
// You are given an integer array nums consisting of 2 * n integers.
//
// You need to divide nums into n pairs such that:
//
// Each element belongs to exactly one pair.
// The elements present in a pair are equal.
// Return true if nums can be divided into n pairs, otherwise return false.
//
// Constraints:
//
// nums.length == 2 * n
// 1 <= n <= 500
// 1 <= nums[i] <= 500
//
// Runtime 0 ms       Beats 100.00%
// Memory  9.08 MB    Beats 53.73%
//
bool divideArray(int* nums, int numsSize) {
  int Records[501] = {0};
  int Count;
  int Index;

  Count = 0;
  for (Index = 0; Index < numsSize; Index++) {
    if (Records[nums[Index]] == 0) {
      Records[nums[Index]]++;
    } else {
      Records[nums[Index]]--;
      Count++;
    }
  }
  return Count == numsSize / 2;
}


int
main (
  void
  )
{
  int Nums1[6] = {3,2,3,2,2,2};
  int Nums2[4] = {1,2,3,4};
  bool Result;

  printf ("\n\n");
  Result = divideArray (Nums1,sizeof (Nums1) / sizeof (int));
  if (Result) {
    printf ("The array can be divided in two equal sub-array and result is passed.\n");
  } else {
    printf ("The array cannot be divided in two equal sub-array  and result is failed.\n");
  }

  printf ("\n\n");
  Result = divideArray (Nums2,sizeof (Nums2) / sizeof (int));
  if (!Result) {
    printf ("The array cannot be divided in two equal sub-array and result is passed.\n");
  } else {
    printf ("The array can be divided in two equal sub-array  and result is failed.\n");
  }

  return 0;
}