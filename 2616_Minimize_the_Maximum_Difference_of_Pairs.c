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




typedef struct {
  int Diff;
  int Start;
  int End;
} DIFF;


void
PrintArray2 (DIFF *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  Diff=%d, Start=%d, End=%d\n", matrix[Row].Diff, matrix[Row].Start, matrix[Row].End);
  }
  printf ("\n");
}

int cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}


//
// You are given a 0-indexed integer array nums and an integer p. Find p pairs of indices of nums such
// that the maximum difference amongst all the pairs is minimized. Also, ensure no index appears more
// than once amongst the p pairs.
//
// Note that for a pair of elements at the index i and j, the difference of this pair is |nums[i] - nums[j]|,
// where |x| represents the absolute value of x.
//
// Return the minimum maximum difference among all p pairs. We define the maximum of an empty set to be zero.
//
// Constraints:
//
// 1 <= nums.length <= 10^5
// 0 <= nums[i] <= 10^9
// 0 <= p <= (nums.length)/2
//
// Runtime  35    ms  Beats  100.00%
// Memory   18.75 MB  Beats  -%
//
int minimizeMax(int* nums, int numsSize, int p) {
  int   Index;
  int   Min;
  int   Max;
  int   Pairs;
  int   Mid;
  if (p == 0) {
    return 0;
  }
  //
  // I don't aware the solution should use binar search + greedy.
  // refer to https://leetcode.com/problems/minimize-the-maximum-difference-of-pairs/solutions/3395952/in-case-you-are-wondering-why-greedy-works-for-this-problem/?envType=daily-question&envId=2025-06-13
  //
  qsort(nums, numsSize, sizeof(int), cmp);
  Min = 0;
  Max = nums[numsSize - 1] - nums[0];
  while (Min < Max) {
    Mid = (Max + Min) / 2;
    Pairs = 0;
    for (Index = 1; Index < numsSize; Index++) {
      if (nums[Index] - nums[Index - 1] <= Mid) {
        Pairs++;
        Index++;
      }
    }
    if (Pairs >= p) {
      Max = Mid;
    } else {
      Min = Mid + 1;
    }
  }
  return Min;
}


int
main (
  void
  )
{
  int  nums1[] = {10,1,2,7,1,3};
  int  nums2[] = {-4,2,1,2};
  int  nums3[] = {3,4,2,3,2,1,2};
  int  nums4[] = {2,1,2,2,5};
  int  Result;
  //
  // Example 1:
  //
  // Input: nums = [10,1,2,7,1,3], p = 2
  // Output: 1
  // Explanation: The first pair is formed from the indices 1 and 4, and the second pair is formed from the indices 2 and 5.
  // The maximum difference is max(|nums[1] - nums[4]|, |nums[2] - nums[5]|) = max(0, 1) = 1. Therefore, we return 1.
  // Example 2:
  //
  // Input: nums = [4,2,1,2], p = 1
  // Output: 0
  // Explanation: Let the indices 1 and 3 form a pair. The difference of that pair is |2 - 2| = 0, which is the minimum we can attain.
  //
  printf ("\n\n");

  Result = minimizeMax (nums1, sizeof(nums1) / sizeof(int), 2);
  if (Result == 1) {
    printf ("The test result is passed and the minimizeMax () is %d\n", Result);
  } else {
    printf ("The test result is failed. the expected result of minimizeMax () is %d but the result is %d\n", 1, Result);
  }

  Result = minimizeMax (nums2, sizeof(nums2) / sizeof(int), 1);
  if (Result == 0) {
    printf ("The test result is passed and the minimizeMax () is %d\n", Result);
  } else {
    printf ("The test result is failed. the expected result of minimizeMax () is %d but the result is %d\n", 0, Result);
  }

  Result = minimizeMax (nums3, sizeof(nums3) / sizeof(int), 3);
  if (Result == 1) {
    printf ("The test result is passed and the minimizeMax () is %d\n", Result);
  } else {
    printf ("The test result is failed. the expected result of minimizeMax () is %d but the result is %d\n", 1, Result);
  }

  Result = minimizeMax (nums4, sizeof(nums4) / sizeof(int), 2);
  if (Result == 1) {
    printf ("The test result is passed and the minimizeMax () is %d\n", Result);
  } else {
    printf ("The test result is failed. the expected result of minimizeMax () is %d but the result is %d\n", 1, Result);
  }

  return 0;
}