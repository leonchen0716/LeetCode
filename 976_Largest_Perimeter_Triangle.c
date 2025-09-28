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
PrintStrings (char **matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %s", matrix[Row]);
  }
  printf ("\n");
}

int Cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}

//
// Given an integer array nums, return the largest perimeter of a triangle with a non-zero area, formed
// from three of these lengths. If it is impossible to form any triangle of a non-zero area, return 0.
//
// Constraints:
//
// 3 <= nums.length <= 10^4
// 1 <= nums[i] <= 10^6
//
//
// Runtime 15   ms  Beats  56.80%
// Memory  9.94 MB  Beats  31.20%
//
int largestPerimeter(int* nums, int numsSize) {
  qsort (nums, numsSize, sizeof (int), Cmp);

  for (int i = numsSize - 1; i > 1; i--) {
    if (nums[i] < nums[i - 1] + nums[i - 2]) {
      return nums[i] + nums[i - 1] + nums[i - 2];
    }

  }
  return 0;
}


int
main (
  void
  )
{
  int    Result;
  int    nums1[] = {2,1,2};
  int    nums2[] = {1,2,1,10};
  //
  // Example 1:
  //
  // Input: nums = [2,1,2]
  // Output: 5
  // Explanation: You can form a triangle with three side lengths: 1, 2, and 2.
  // Example 2:
  //
  // Input: nums = [1,2,1,10]
  // Output: 0
  // Explanation:
  // You cannot use the side lengths 1, 1, and 2 to form a triangle.
  // You cannot use the side lengths 1, 1, and 10 to form a triangle.
  // You cannot use the side lengths 1, 2, and 10 to form a triangle.
  // As we cannot use any three side lengths to form a triangle of non-zero area, we return 0.
  //

  printf ("\n\n");

  Result = largestPerimeter (nums1, sizeof (nums1) / sizeof (int));
  if (Result == 5) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but it is %d\n", 5, Result);
  }

  Result = largestPerimeter (nums2, sizeof (nums2) / sizeof (int));
  if (Result == 0) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but it is %d\n", 0, Result);
  }

  return 0;
}