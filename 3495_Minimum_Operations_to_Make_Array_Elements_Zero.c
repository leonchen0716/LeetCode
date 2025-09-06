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

#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))
//
// You are given a 2D array queries, where queries[i] is of the form [l, r]. Each queries[i] defines an array of
// integers nums consisting of elements ranging from l to r, both inclusive.
//
// In one operation, you can:
//
// Select two integers a and b from the array.
// Replace them with floor(a / 4) and floor(b / 4).
// Your task is to determine the minimum number of operations required to reduce all elements of the array to zero
// for each query. Return the sum of the results for all queries.
//
// Constraints:
//
// 1 <= queries.length <= 10^5
// queries[i].length == 2
// queries[i] == [l, r]
// 1 <= l < r <= 10^9
//
long long minOperations(int** queries, int queriesSize, int* queriesColSize) {
  long long  Right;
  long long  Left;
  int        Step;
  long long  Sum;
  long long  Result;

  Result = 0LL;
  for (int i = 0; i < queriesSize; i++) {
    Step  = 1;
    Sum   = 0LL;
    Left  = queries[i][0];
    Right = queries[i][1];
    for (long long p = 1; p <= Right; p *= 4, Step++) {
      if (p * 4 <= Left) {
        continue;
      }
      long long PL = MAX (Left, p);
      long long PR = MIN (Right, p * 4 - 1);
      Sum += Step * (PR - PL + 1);
    }
    Result += (Sum + 1) / 2;
  }
  return Result;
}

int
main (
  void
  )
{
  long long    Result;
  int          nums1[2][2] = {{1,2}, {2,4}};
  int          nums2[1][2] = {{2,6}};
  int          **nums;
  int          Row;
  int          Col;
  //
  // Example 1:
  //
  // Input: queries = [[1,2],[2,4]]
  //
  // Output: 3
  //
  // Explanation:
  //
  // For queries[0]:
  //
  // The initial array is nums = [1, 2].
  // In the first operation, select nums[0] and nums[1]. The array becomes [0, 0].
  // The minimum number of operations required is 1.
  // For queries[1]:
  //
  // The initial array is nums = [2, 3, 4].
  // In the first operation, select nums[0] and nums[2]. The array becomes [0, 3, 1].
  // In the second operation, select nums[1] and nums[2]. The array becomes [0, 0, 0].
  // The minimum number of operations required is 2.
  // The output is 1 + 2 = 3.
  //
  // Example 2:
  //
  // Input: queries = [[2,6]]
  //
  // Output: 4
  //
  // Explanation:
  //
  // For queries[0]:
  //
  // The initial array is nums = [2, 3, 4, 5, 6].
  // In the first operation, select nums[0] and nums[3]. The array becomes [0, 3, 4, 1, 6].
  // In the second operation, select nums[2] and nums[4]. The array becomes [0, 3, 1, 1, 1].
  // In the third operation, select nums[1] and nums[2]. The array becomes [0, 0, 0, 1, 1].
  // In the fourth operation, select nums[3] and nums[4]. The array becomes [0, 0, 0, 0, 0].
  // The minimum number of operations required is 4.
  // The output is 4.
  //
  printf ("\n\n");

  nums = malloc (2 * sizeof (int *));
  for (Row = 0; Row < 2; Row++) {
    nums[Row] = malloc (2 * sizeof (int));
    memcpy (nums[Row], nums1[Row], 2 * sizeof (int));
  }
  Col = 2;
  Result = minOperations (nums, 2, &Col);
  if (Result == 3) {
    printf ("The test reuslt is passed and the result is %lld\n", Result);
  } else {
    printf ("The test reuslt is failed. The epected result is %lld but the result is %lld\n", 3LL, Result);
  }

  nums = malloc (1 * sizeof (int *));
  for (Row = 0; Row < 1; Row++) {
    nums[Row] = malloc (2 * sizeof (int));
    memcpy (nums[Row], nums2[Row], 2 * sizeof (int));
  }
  Col = 2;
  Result = minOperations (nums, 1, &Col);
  if (Result == 4) {
    printf ("The test reuslt is passed and the result is %lld\n", Result);
  } else {
    printf ("The test reuslt is failed. The epected result is %lld but the result is %lld\n", 4LL, Result);
  }

  return 0;
}