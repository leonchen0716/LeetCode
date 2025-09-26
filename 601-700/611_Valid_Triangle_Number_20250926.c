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

int Cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}

//
// Given an integer array nums, return the number of triplets chosen from the array that
// can make triangles if we take them as side lengths of a triangle.
//
// Constraints:
//
// 1 <= nums.length <= 1000
// 0 <= nums[i] <= 1000
//
//
int triangleNumber(int* nums, int numsSize) {
  int   Res;
  int   Left;
  int   Right;
  int   Cur;

  qsort (nums, numsSize, sizeof (int), Cmp);
  Res = 0;

  for (Cur = numsSize - 1; Cur >= 2; Cur--) {
    Left = 0;
    Right = Cur - 1;
    while (Left < Right) {
      if (nums[Right] + nums[Left] > nums[Cur]) {
        Res += Right - Left;
        Right--;
      } else {
        Left++;
      }
    }
  }
  return Res;
}

#if 0
//
// Given an integer array nums, return the number of triplets chosen from the array that
// can make triangles if we take them as side lengths of a triangle.
//
// Constraints:
//
// 1 <= nums.length <= 1000
// 0 <= nums[i] <= 1000
//
// Runtime  55   ms  Beats  14.29%
// Memory   8.35 MB  Beats  52.38%
//
   int triangleNumber(int* nums, int numsSize) {
  int   Res;
  int   Left;
  int   Right;
  int   Cur;

  //
  // Using Brute force to resolve this problem, but
  // 1. Sort the array from low to high first.
  // 2. Using Left, Right, cur to get check if is is a valid triangle.
  //    the value in Right is largest value so we need check value Left + Cur > Right.
  // 3. using loop to calculate all of possible situation.
  // TODO: Using two pointer to resolve this problem.
  //
  //

  qsort (nums, numsSize, sizeof (int), Cmp);
  PrintArray (nums, numsSize);
  Res = 0;
  for (Left = 0; Left < numsSize - 2; Left++) {
    for (Right = numsSize - 1, Cur = numsSize - 2; Right > Left + 1; Right--) {
      if (Cur >= Right) {
        Cur = Right - 1;
      }
      while (Cur > Left && nums[Right] < nums[Cur] + nums[Left]) {
        Cur--;
      }
      Res += (Right - Cur - 1);
    }
  }

  return Res;
}
#endif

int
main (
  void
  )
{
  int  Result;
  int  Nums1[] = {2,2,3,4};
  int  Nums2[] = {4,2,3,4};
  int  Nums3[] = {0,0,7,0};

  //
  //Example 1:
  //
  //Input: nums = [2,2,3,4]
  //Output: 3
  //Explanation: Valid combinations are:
  //2,3,4 (using the first 2)
  //2,3,4 (using the second 2)
  //2,2,3
  //Example 2:
  //
  //Input: nums = [4,2,3,4]
  //Output: 4
  //
  printf ("\n\n");
  Result = triangleNumber (Nums1, sizeof (Nums1) / sizeof (int));
  if (Result == 3) {
    printf ("The test reuslt is passed and the value is %d\n", Result);
  } else {
    printf ("The test reuslt is failed, The expected result is %d but the value is %d\n",3, Result);
  }

  Result = triangleNumber (Nums2, sizeof (Nums2) / sizeof (int));
  if (Result == 4) {
    printf ("The test reuslt is passed and the value is %d\n", Result);
  } else {
    printf ("The test reuslt is failed, The expected result is %d but the value is %d\n",4, Result);
  }
  Result = triangleNumber (Nums3, sizeof (Nums3) / sizeof (int));
  if (Result == 0) {
    printf ("The test reuslt is passed and the value is %d\n", Result);
  } else {
    printf ("The test reuslt is failed, The expected result is %d but the value is %d\n",0, Result);
  }

  return 0;
}