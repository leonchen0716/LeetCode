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

  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixColSize; Col++) {
       printf ("  %3d", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");

}

//
// You are given an integer array nums of length n and a 2D array queries, where queries[i] = [li, ri].
//
// For each queries[i]:
//
// Select a subset of indices within the range [li, ri] in nums.
// Decrement the values at the selected indices by 1.
// A Zero Array is an array where all elements are equal to 0.
//
// Return true if it is possible to transform nums into a Zero Array after processing all the queries sequentially, otherwise return false.
//
// Constraints:
//
// 1 <= nums.length <= 10^5
// 0 <= nums[i] <= 10^5
// 1 <= queries.length <= 10^5
// queries[i].length == 2
// 0 <= li <= ri < nums.length
//
//
// Time Limit Exceeded on case 664 / 668
//
// Runtime  8 ms      Beats 8.33%
// Memory   59.68 MB  Beats 41.67%
//
bool isZeroArray(int* nums, int numsSize, int** queries, int queriesSize, int* queriesColSize) {
  int  Row;
  int  *Record;
  int  Cnt;

  //
  // Using line sweep algorithm to do this.
  // 1. Add 1 at the start point and decrease 1 at "end point + 1"
  // 2. Sweep it from left to right and use a Count to record current value.
  // Note: In includes end point so need decrease at "end point + 1".
  //
  Record = calloc (numsSize + 1, sizeof(int));
  for (Row = 0; Row < queriesSize; Row++) {
    Record[queries[Row][0]] += queries[Row][2];
    Record[queries[Row][1] + 1] -= queries[Row][2];
  }
  Cnt = 0;
  for (Row = 0; Row < numsSize; Row++) {
    Cnt += Record[Row];
    if (Cnt < nums[Row]) {
      return false;
    }
  }
  return true;
}

//
// You are given an integer array nums of length n and a 2D array queries where queries[i] = [li, ri, vali].
//
// Each queries[i] represents the following action on nums:
//
// Decrement the value at each index in the range [li, ri] in nums by at most vali.
// The amount by which each value is decremented can be chosen independently for each index.
// A Zero Array is an array with all its elements equal to 0.
//
// Return the minimum possible non-negative value of k, such that after processing the first k queries in sequence,
// nums becomes a Zero Array. If no such k exists, return -1.
//
//
// Constraints:
//
// 1 <= nums.length <= 10^5
// 0 <= nums[i] <= 5 * 10^5
// 1 <= queries.length <= 10^5
// queries[i].length == 3
// 0 <= li <= ri < nums.length
// 1 <= vali <= 5
//
// Runtime  25 ms     Beats  75.00%
// Memory   63.78 MB  Beats  50.00%
//
int minZeroArray(int* nums, int numsSize, int** queries, int queriesSize, int* queriesColSize) {
  int  Left;
  int  Right;
  int  Mid;


  //
  // 1. Based on solution for question 3355 to implement isZeroArray () first.
  // 2. Instead of using brute force, using binary search to improve performance.
  //
  if (!isZeroArray (nums, numsSize, queries, queriesSize, queriesColSize)) {
    return -1;
  }

  Left  = 0;
  Right = queriesSize;

  while (Left <= Right) {
    Mid = (Left + Right) / 2;
    if (isZeroArray (nums, numsSize, queries, Mid, queriesColSize)) {
      Right = Mid - 1;
    } else {
      Left = Mid + 1;
    }
  }
  return Left;
}


int
main (
  void
  )
{
  int  Nums1[] = {2,0,2};
  int  Queries1[3][3] = {{0,2,1},{0,2,1},{1,1,3}};
  int  Nums2[] = {4,3,2,1};
  int  Queries2[2][3] = {{1,3,2}, {0, 2, 1}};
  int  **Queries;
  int  Col;
  int  Result;
  int  Row;
  //
  // Example 1:
  //
  // Input: nums = [2,0,2], queries = [[0,2,1],[0,2,1],[1,1,3]]
  //
  // Output: 2
  //
  // Explanation:
  //
  // For i = 0 (l = 0, r = 2, val = 1):
  // Decrement values at indices [0, 1, 2] by [1, 0, 1] respectively.
  // The array will become [1, 0, 1].
  // For i = 1 (l = 0, r = 2, val = 1):
  // Decrement values at indices [0, 1, 2] by [1, 0, 1] respectively.
  // The array will become [0, 0, 0], which is a Zero Array. Therefore, the minimum value of k is 2.
  // Example 2:
  //
  // Input: nums = [4,3,2,1], queries = [[1,3,2],[0,2,1]]
  //
  // Output: -1
  //
  // Explanation:
  //
  // For i = 0 (l = 1, r = 3, val = 2):
  // Decrement values at indices [1, 2, 3] by [2, 2, 1] respectively.
  // The array will become [4, 1, 0, 0].
  // For i = 1 (l = 0, r = 2, val = 1):
  // Decrement values at indices [0, 1, 2] by [1, 1, 0] respectively.
  // The array will become [3, 0, 0, 0], which is not a Zero Array.
  //
  printf ("\n\n");

  Queries = malloc (3 * sizeof (int *));
  for (Row = 0; Row < 3; Row++) {
    Queries[Row] = malloc (3 * sizeof (int));
    memcpy (Queries[Row], Queries1[Row], sizeof(int) * 3);
  }

  Col = 3;
  Result = minZeroArray (Nums1, sizeof(Nums1) / sizeof(int), Queries, 3, &Col);
  if (Result == 2) {
    printf ("The minZeroArray () is %d and result is passed.\n", Result);
  } else {
    printf ("The minZeroArray () expected result is 2. But it is %d so the result is failed\n", Result);
  }

  Queries = malloc (2 *sizeof (int *));
  for (Row = 0; Row < 2; Row++) {
    Queries[Row] = malloc (3 * sizeof (int));
    memcpy (Queries[Row], Queries2[Row], sizeof(int) * 3);
  }

  Col = 3;
  Result = minZeroArray (Nums2, sizeof(Nums2) / sizeof(int), Queries, 2, &Col);
  if (Result == -1) {
    printf ("The minZeroArray () is %d and result is passed.\n", Result);
  } else {
    printf ("The minZeroArray () expected result is -1. But it is %d so the result is failed\n", Result);
  }

}