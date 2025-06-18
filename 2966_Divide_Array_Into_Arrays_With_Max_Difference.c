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
// You are given an integer array nums of size n where n is a multiple of 3 and a positive integer k.
//
// Divide the array nums into n / 3 arrays of size 3 satisfying the following condition:
//
// The difference between any two elements in one array is less than or equal to k.
// Return a 2D array containing the arrays. If it is impossible to satisfy the conditions, return an empty array. And
// if there are multiple answers, return any of them.
//
// Constraints:
//
// n == nums.length
// 1 <= n <= 10^5
// n is a multiple of 3
// 1 <= nums[i] <= 10^5
// 1 <= k <= 105
//
// Runtime 50    ms   Beats  81.25%
// Memory  94.70 MB   Beats  25.00%
//
/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
int** divideArray(int* nums, int numsSize, int k, int* returnSize, int** returnColumnSizes) {
  int  Index;
  int  Cnt;
  int  **Buffer;
  int  Row;
  int  *ColBuffer;

  *returnSize = 0;
  *returnColumnSizes = NULL;
  qsort (nums, numsSize, sizeof(int), cmp);
  for (Index = 0; Index < numsSize; Index += 3) {
    if (nums[Index + 2] - nums[Index] > k) {
      return NULL;
    }
  }

  Row = numsSize / 3;
  Buffer    = malloc (Row * sizeof(int *));
  ColBuffer = malloc (Row * sizeof(int));
  for (Row = 0; Row < numsSize / 3; Row++) {
    Buffer[Row] = malloc (3 * sizeof(int));
    memcpy (Buffer[Row], &nums[Row * 3], sizeof (int) * 3);
    ColBuffer[Row] = 3;
  }
  *returnSize        = numsSize / 3;
  *returnColumnSizes = ColBuffer;
  return Buffer;
}


int
main (
  void
  )
{
  int  nums1[] = {1,3,4,8,7,9,3,5,1};
  int  nums2[] = {2,4,2,2,5,2};
  int  nums3[] = {4,2,9,8,2,12,7,12,10,5,8,5,5,7,9,2,5,11};
  int  ReturnSize;
  int  *ReturnColSize;
  int  **Buffer;
  //
  // Example 1:
  //
  // Input: nums = [1,3,4,8,7,9,3,5,1], k = 2
  //
  // Output: [[1,1,3],[3,4,5],[7,8,9]]
  //
  // Explanation:
  //
  // The difference between any two elements in each array is less than or equal to 2.
  //
  // Example 2:
  //
  // Input: nums = [2,4,2,2,5,2], k = 2
  //
  // Output: []
  //
  // Explanation:
  //
  // Different ways to divide nums into 2 arrays of size 3 are:
  //
  // [[2,2,2],[2,4,5]] (and its permutations)
  // [[2,2,4],[2,2,5]] (and its permutations)
  // Because there are four 2s there will be an array with the elements 2 and 5 no matter how we divide it. since 5 - 2 = 3 > k, the condition is not satisfied and so there is no valid division.
  //
  // Example 3:
  //
  // Input: nums = [4,2,9,8,2,12,7,12,10,5,8,5,5,7,9,2,5,11], k = 14
  //
  // Output: [[2,2,12],[4,8,5],[5,9,7],[7,8,5],[5,9,10],[11,12,2]]
  //
  // Explanation:
  //
  // The difference between any two elements in each array is less than or equal to 14.
  //
  printf ("\n\n");

  Buffer = divideArray (nums1, sizeof(nums1) / sizeof(int), 2, &ReturnSize, &ReturnColSize);
  if (ReturnSize == 3) {
    printf ("The test result is passed and the divideArray () ReturnSize is %d\n", ReturnSize);
  } else {
    printf ("The test result is failed. the expected ReturnSize of divideArray () is %d but the result is %d\n",3, ReturnSize);
  }

  Buffer = divideArray (nums2, sizeof(nums2) / sizeof(int), 2, &ReturnSize, &ReturnColSize);
  if (ReturnSize == 0) {
    printf ("The test result is passed and the divideArray () ReturnSize is %d\n", ReturnSize);
  } else {
    printf ("The test result is failed. the expected ReturnSize of divideArray () is %d but the result is %d\n", 0, ReturnSize);
  }

  Buffer = divideArray (nums3, sizeof(nums3) / sizeof(int), 14, &ReturnSize, &ReturnColSize);
  if (ReturnSize ==6) {
    printf ("The test result is passed and the divideArray () ReturnSize is %d\n", ReturnSize);
  } else {
    printf ("The test result is failed. the expected ReturnSize of divideArray () is %d but the result is %d\n", 6, ReturnSize);
  }

  return 0;
}