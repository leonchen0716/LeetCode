#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

PrintTwoDimensionalArray (int ** matrix, int matrixSize, int matrixColSize) {

  int Row;
  int Col;

  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixColSize; Col++) {
       printf ("  %3d", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");

}

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

void
PrintlldArray (long long  *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3lld", matrix[Row]);
  }
  printf ("\n");
}

#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))
//
// Given an array nums of n integers, your task is to find the maximum value of k for which there exist two adjacent
// subarrays of length k each, such that both subarrays are strictly increasing. Specifically, check if there are two
//  subarrays of length k starting at indices a and b (a < b), where:
//
// Both subarrays nums[a..a + k - 1] and nums[b..b + k - 1] are strictly increasing.
// The subarrays must be adjacent, meaning b = a + k.
// Return the maximum possible value of k.
//
// A subarray is a contiguous non-empty sequence of elements within an array.
// Constraints:
//
// 2 <= nums.length <= 2 * 10^5
// -10^9 <= nums[i] <= 109
//
//
// Runtime  219   ms  Beats  -%
// Memory   24.53 MB  Beats  -%
//
int maxIncreasingSubarrays(int* nums, int numsSize) {
  int  Inc;
  int  PreInc;
  int  Res;

  Inc    = 1;
  PreInc = 0;
  Res    = 1;
  for (int i = 1; i < numsSize; i++) {
    if (nums[i] > nums[i - 1]) {
      Inc++;
    } else {
      PreInc = Inc;
      Inc    = 1;
    }
    if (Inc / 2 > Res) {
      Res = Inc / 2;
    }
    if (Inc > Res && PreInc > Res) {
      Res = MIN (Inc, PreInc);
    }
  }
  return Res;
}

int
main (
  void
  )
{
  int    Result;
  int    nums1[] = {2,5,7,8,9,2,3,4,3,1};
  int    nums2[] = {1,2,3,4,4,4,4,5,6,7};
  // Example 1:
  //
  // Input: nums = [2,5,7,8,9,2,3,4,3,1], k = 3
  //
  // Output: true
  //
  // Explanation:
  //
  // The subarray starting at index 2 is [7, 8, 9], which is strictly increasing.
  // The subarray starting at index 5 is [2, 3, 4], which is also strictly increasing.
  // These two subarrays are adjacent, so the result is true.
  // Example 2:
  //
  // Input: nums = [1,2,3,4,4,4,4,5,6,7], k = 5
  //
  // Output: false
  //
  printf ("\n\n");
  Result = maxIncreasingSubarrays (nums1, sizeof (nums1) / sizeof (int));
  if (Result == 3) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 3, Result);
  }

  Result = maxIncreasingSubarrays (nums2, sizeof (nums2) / sizeof (int));
  if (Result == 2) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 2, Result);
  }

  return 0;
}