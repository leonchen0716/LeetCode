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

PrintTwoDimensionalBool (bool ** matrix, int matrixSize, int matrixColSize) {

  int Row;
  int Col;

  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixColSize; Col++) {
       printf ("  %3d", matrix [Row][Col] ? 1 : 0);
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

void
PrintlldArray (long long *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3lld", matrix[Row]);
  }
  printf ("\n");
}

//
// You are given an integer array nums.
//
// Start by selecting a starting position curr such that nums[curr] == 0, and choose a movement direction of either left or right.
//
// After that, you repeat the following process:
//
// If curr is out of the range [0, n - 1], this process ends.
// If nums[curr] == 0, move in the current direction by incrementing curr if you are moving right, or decrementing curr if you are moving left.
// Else if nums[curr] > 0:
// Decrement nums[curr] by 1.
// Reverse your movement direction (left becomes right and vice versa).
// Take a step in your new direction.
// A selection of the initial position curr and movement direction is considered valid if every element in nums becomes 0 by the end of the process.
//
// Return the number of possible valid selections.
//
// Constraints:
//
// 1 <= nums.length <= 100
// 0 <= nums[i] <= 100
// There is at least one element i where nums[i] == 0.
//
// Runtime  0    ms  Beats  100.00%
// Memory   8.59 MB  Beats  100.00%
//
//
int countValidSelections(int* nums, int numsSize) {
  int  Left;
  int  Right;
  int  Res;

  Left  = 0;
  Right = 0;
  Res   = 0;
  for (int i = 0; i < numsSize; i++) {
    Right += nums[i];
  }

  for (int i = 0; i < numsSize; i++) {
    if (nums[i] == 0) {
      if (Left == Right) {
        Res += 2;
      } else if (abs (Left - Right) == 1) {
        Res++;
      }
    } else {
      Left += nums[i];
      Right -=  nums[i];
    }
  }
  return Res;

}

int
main (
  void
  )
{
  int  Res;
  int  nums1[] = {1,0,2,0,3};
  int  nums2[] = {2,3,4,0,4,1,0};
  int  nums3[] = {16,13,10,0,0,0,10,6,7,8,7};
  //
  // Example 1:
  //
  // Input: nums = [1,0,2,0,3]
  //
  // Output: 2
  //
  // Explanation:
  //
  // The only possible valid selections are the following:
  //
  // Choose curr = 3, and a movement direction to the left.
  // [1,0,2,0,3] -> [1,0,2,0,3] -> [1,0,1,0,3] -> [1,0,1,0,3] -> [1,0,1,0,2] -> [1,0,1,0,2] -> [1,0,0,0,2] -> [1,0,0,0,2] -> [1,0,0,0,1] -> [1,0,0,0,1] -> [1,0,0,0,1] -> [1,0,0,0,1] -> [0,0,0,0,1] -> [0,0,0,0,1] -> [0,0,0,0,1] -> [0,0,0,0,1] -> [0,0,0,0,0].
  // Choose curr = 3, and a movement direction to the right.
  // [1,0,2,0,3] -> [1,0,2,0,3] -> [1,0,2,0,2] -> [1,0,2,0,2] -> [1,0,1,0,2] -> [1,0,1,0,2] -> [1,0,1,0,1] -> [1,0,1,0,1] -> [1,0,0,0,1] -> [1,0,0,0,1] -> [1,0,0,0,0] -> [1,0,0,0,0] -> [1,0,0,0,0] -> [1,0,0,0,0] -> [0,0,0,0,0].
  // Example 2:
  //
  // Input: nums = [2,3,4,0,4,1,0]
  //
  // Output: 0
  //
  // Explanation:
  //
  // There are no possible valid selections.
  //
  printf ("\n\n");
  Res = countValidSelections (nums1, sizeof (nums1) / sizeof (char *));
  if (Res == 2) {
    printf ("The test reuslt is passed and the result is %d\n", Res);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 2, Res);
  }

  Res = countValidSelections (nums2, sizeof (nums2) / sizeof (char *));
  if (Res == 0) {
    printf ("The test reuslt is passed and the result is %d\n", Res);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 0, Res);
  }

  Res = countValidSelections (nums3, sizeof (nums3) / sizeof (char *));
  if (Res == 3) {
    printf ("The test reuslt is passed and the result is %d\n", Res);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 3, Res);
  }

  return 0;
}