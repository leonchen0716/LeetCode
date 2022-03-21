#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <limits.h>
#include "uthash.h"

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
// Given an integer array nums and an integer k, find three non-overlapping subarrays
// of length k with maximum sum and return them.
//
// Return the result as a list of indices representing the starting position of each interval
// (0-indexed). If there are multiple answers, return the lexicographically smallest one.
//
// Runtime: 35 ms
// Memory Usage: 9.1 MB
//
int* maxSumOfThreeSubarrays(int* nums, int numsSize, int k, int* returnSize){
  int   *Sums;
  int   *LeftPos;
  int   *RightPos;
  int    Total;
  int    Index;
  int    *RetBuffer;
  int    Left;
  int    Right;
  int    Max;

  Sums      = calloc (numsSize + 1, sizeof (int));
  LeftPos   = calloc (numsSize, sizeof (int));
  RightPos  = calloc (numsSize, sizeof (int));
  RetBuffer = calloc (3, sizeof (int));
  *returnSize = 3;
  for (Index = 0; Index < numsSize; Index++) {
    Sums[Index + 1] = Sums[Index] + nums[Index];
  }
  Total = Sums[k] - Sums[0];
  for (Index = k; Index < numsSize; Index++) {
    if (Sums[Index + 1] - Sums[Index + 1 - k] > Total)  {
      LeftPos[Index] = Index + 1 - k;
      Total =  Sums[Index + 1] - Sums[Index + 1 - k];
    } else {
      LeftPos[Index] = LeftPos[Index - 1];
    }
  }

  Total    = Sums[numsSize] - Sums[numsSize - k];
  RightPos[numsSize - k] = numsSize - k;
  for (Index = numsSize - k - 1; Index >= 0; Index--) {
    if (Sums[Index + k] - Sums[Index] >= Total)  {
      RightPos[Index] = Index;
      Total =  Sums[Index + k] - Sums[Index];
    } else {
      RightPos[Index] = RightPos[Index + 1];
    }
  }
  Max = 0;
  for (Index = k; Index <= numsSize - 2 * k; Index++) {
    Left  = LeftPos[Index - 1];
    Right = RightPos[Index + k];
    Total = (Sums[Left + k] - Sums[Left]) + (Sums[Index + k] - Sums[Index]) + (Sums[Right + k] - Sums[Right]);
    if (Max < Total) {
      Max = Total;
      RetBuffer[0] = Left;
      RetBuffer[1] = Index;
      RetBuffer[2] = Right;
    }
  }

  free (Sums);
  free (LeftPos);
  free (RightPos);
  return RetBuffer;
}


//
// Example 1:
//
// Input: nums = [1,2,1,2,6,7,5,1], k = 2
// Output: [0,3,5]
// Explanation: Subarrays [1, 2], [2, 6], [7, 5] correspond to the starting indices [0, 3, 5].
// We could have also taken [2, 1], but an answer of [1, 3, 5] would be lexicographically larger.
// Example 2:
//
// Input: nums = [1,2,1,2,1,2,1,2,1], k = 2
//
// Output: [0,2,4]
//
void
main (
  void
  )
{
  int Nums1[] = {1,2,1,2,6,7,5,1};
  int Nums2[] = {1,2,1,2,1,2,1,2,1};
  int RetSize;
  int *RetBuffer;

  RetBuffer = maxSumOfThreeSubarrays (Nums1, 8, 2, &RetSize);
  PrintArray (RetBuffer, RetSize);
  RetBuffer = maxSumOfThreeSubarrays (Nums2, 9, 2, &RetSize);
  PrintArray (RetBuffer, RetSize);
}


