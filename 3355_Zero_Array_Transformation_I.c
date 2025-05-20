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
#if 0
bool isZeroArray(int* nums, int numsSize, int** queries, int queriesSize, int* queriesColSize) {
  int   Row;
  int   Index;


  for (Row = 0; Row < queriesSize; Row++) {
    for (Index = queries[Row][0]; Index <= queries[Row][1]; Index++) {
      if (nums[Index] > 0) {
        nums[Index]--;
      }
    }
  }

  for (Index = 0; Index < numsSize; Index++) {
    if (nums[Index] != 0) {
      return false;
    }
  }

  return true;
}
#endif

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
    Record[queries[Row][0]]++;
    Record[queries[Row][1] + 1]--;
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

int
main (
  void
  )
{
  int  Nums1[] = {1,0,1};
  int  Queries1[1][2] = {{0, 2}};
  int  Nums2[] = {4,3,2,1};
  int  Queries2[2][2] = {{1,3}, {0, 2}};
  int  **Queries;
  int  Col;
  bool Result;
  int  Row;

  //
  // Example 1:
  //
  // Input: nums = [1,0,1], queries = [[0,2]]
  //
  // Output: true
  //
  // Explanation:
  //
  // For i = 0:
  // Select the subset of indices as [0, 2] and decrement the values at these indices by 1.
  // The array will become [0, 0, 0], which is a Zero Array.
  // Example 2:
  //
  // Input: nums = [4,3,2,1], queries = [[1,3],[0,2]]
  //
  // Output: false
  //
  // Explanation:
  //
  // For i = 0:
  // Select the subset of indices as [1, 2, 3] and decrement the values at these indices by 1.
  // The array will become [4, 2, 1, 0].
  // For i = 1:
  // Select the subset of indices as [0, 1, 2] and decrement the values at these indices by 1.
  // The array will become [3, 1, 0, 0], which is not a Zero Array.
  //
  printf ("\n\n");

  Queries = malloc (sizeof (int *));
  Queries[0] = malloc (2 * sizeof (int));
  memcpy (Queries[0], Queries1[0], sizeof(int) * 2);

  Col = 2;
  Result = isZeroArray (Nums1, sizeof(Nums1) / sizeof(int), Queries, 1, &Col);
  if (Result) {
    printf ("isZeroArray () is \"%s\" and result is passed\n", Result ? "TRUE" : "FASLE");
  } else {
    printf ("The isZeroArray ()  expected string is \"TRUE\". But it is \"%s\" and result is failed\n", Result ? "TRUE" : "FASLE");
  }

  Queries = malloc (sizeof (int *));
  for (Row = 0; Row < 2; Row++) {
    Queries[Row] = malloc (2 * sizeof (int));
    memcpy (Queries[Row], Queries2[Row], sizeof(int) * 2);
  }

  Col = 2;
  Result = isZeroArray (Nums2, sizeof(Nums2) / sizeof(int), Queries, 2, &Col);
  if (!Result) {
    printf ("isZeroArray () is \"%s\" and result is passed\n", Result ? "TRUE" : "FASLE");
  } else {
    printf ("The isZeroArray ()  expected string is \"FALSE\". But it is \"%s\" and result is failed\n", Result ? "TRUE" : "FASLE");
  }

}