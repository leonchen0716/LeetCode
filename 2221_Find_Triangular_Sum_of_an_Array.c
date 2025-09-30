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
//
// You are given a 0-indexed integer array nums, where nums[i] is a digit between 0 and 9 (inclusive).
//
// The triangular sum of nums is the value of the only element present in nums after the following process terminates:
//
// Let nums comprise of n elements. If n == 1, end the process. Otherwise, create a new 0-indexed integer array newNums of length n - 1.
// For each index i, where 0 <= i < n - 1, assign the value of newNums[i] as (nums[i] + nums[i+1]) % 10, where % denotes modulo operator.
// Replace the array nums with newNums.
// Repeat the entire process starting from step 1.
// Return the triangular sum of nums.
//
// Constraints:
//
// 1 <= nums.length <= 1000
// 0 <= nums[i] <= 9
//
// Runtime  55   ms  Beats  63.64%
// Memory   8.90 MB  Beats  96.97%
//
int triangularSum(int* nums, int numsSize) {

  for (int i = 0; i < numsSize; i++) {
    for (int j = 0; j < numsSize - i - 1; j++) {
       nums[j] = (nums[j] + nums[j + 1]) % 10;
    }
  }

  return nums[0];
}


int
main (
  void
  )
{
  int  Result;
  int  Nums1[] = {1,2,3,4,5};
  int  Nums2[] = {5};
  //
  // Example 1:
  //
  //
  // Input: nums = [1,2,3,4,5]
  // Output: 8
  // Explanation:
  // The above diagram depicts the process from which we obtain the triangular sum of the array.
  // Example 2:
  //
  // Input: nums = [5]
  // Output: 5
  // Explanation:
  // Since there is only one element in nums, the triangular sum is the value of that element itself.
  //
  printf ("\n\n");
  Result = triangularSum (Nums1, sizeof (Nums1) / sizeof (int));
  if (Result == 8) {
    printf ("The test reuslt is passed and the value is %d\n", Result);
  } else {
    printf ("The test reuslt is failed, The expected result is %d but the value is %d\n",8, Result);
  }

  Result = triangularSum (Nums2, sizeof (Nums2) / sizeof (int));
  if (Result == 5) {
    printf ("The test reuslt is passed and the value is %d\n", Result);
  } else {
    printf ("The test reuslt is failed, The expected result is %d but the value is %d\n",5, Result);
  }



  return 0;
}