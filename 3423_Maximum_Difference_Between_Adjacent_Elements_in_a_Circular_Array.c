#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

PrintTwoDimensionalArray (int ** matrix, int matrixSize, int matrixColSize) {

  int Row;
  int Col;

  printf ("\n ");
  for (Row = 0; Row < matrixSize; Row++) {
     printf ("    %c", Row + 'a');
  }
  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    printf ("%c", Row + 'a');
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
    printf ("  %d", matrix[Row]);
  }
  printf ("\n");
}
//
// Given a circular array nums, find the maximum absolute difference between adjacent elements.
//
// Note: In a circular array, the first and last elements are adjacent.
//
// Constraints:
//
// 2 <= nums.length <= 100
// -100 <= nums[i] <= 100
//
// Runtime 0    ms   Beats  100.00%
// Memory  9.08 MB   Beats  73.81%
//
int maxAdjacentDistance(int* nums, int numsSize) {
  int  Result;
  int  Index;

  Result = -1;
  for (Index = 0; Index < numsSize - 1; Index++) {
    if (Result < abs (nums[Index] - nums[Index + 1])) {
      Result = abs (nums[Index] - nums[Index + 1]);
    }
  }

  if (Result < abs (nums[0] - nums[numsSize  - 1])) {
    Result = abs (nums[0] - nums[numsSize  - 1]);
  }

  return Result;
}


int
main (
  void
  )
{
  int  nums1[] = {1,2,4};
  int  nums2[] = {-5,-10,-5};
  int  Result;
  //
  // Example 1:
  //
  // Input: nums = [1,2,4]
  //
  // Output: 3
  //
  // Explanation:
  //
  // Because nums is circular, nums[0] and nums[2] are adjacent. They have the maximum absolute difference of |4 - 1| = 3.
  //
  // Example 2:
  //
  // Input: nums = [-5,-10,-5]
  //
  // Output: 5
  //
  // Explanation:
  //
  // The adjacent elements nums[0] and nums[1] have the maximum absolute difference of |-5 - (-10)| = 5.
  //
  printf ("\n\n");

  Result = maxAdjacentDistance (nums1, sizeof(nums1) / sizeof(int));
  if (Result == 3) {
    printf ("The test result is passed and the maxAdjacentDistance () is %d\n", Result);
  } else {
    printf ("The test result is failed. the expected result of maxAdjacentDistance () is %d but the result is %d\n", 3, Result);
  }

  Result = maxAdjacentDistance (nums2, sizeof(nums1) / sizeof(int));
  if (Result == 5) {
    printf ("The test result is passed and the maxAdjacentDistance () is %d\n", Result);
  } else {
    printf ("The test result is failed. the expected result of maxAdjacentDistance () is %d but the result is %d\n", 5, Result);
  }


  return 0;
}