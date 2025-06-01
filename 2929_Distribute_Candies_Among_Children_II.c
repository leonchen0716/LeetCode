#include <stdio.h>
#include <stdLib.h>
#include <stdbool.h>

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
// You are given two positive integers n and limit.
//
// Return the total number of ways to distribute n candies among 3 children such that no child gets more than limit candies.
//
// Constraints:
//
// 1 <= n <= 106
// 1 <= limit <= 106
//
// Runtime 31   ms  Beats  22.22%
// Memory  8.53 MB  Beats  11.11%
//
long long distributeCandies(int n, int limit) {
  int        MinA;
  int        MaxA;
  int        MaxB;
  int        MinB;
  int        Index;
  long long  Result;

  //
  // Distribute to 3 children so we only need consider first 2 children and third will be distributed naturally.
  //
  MinA = MAX (0, n - 2 * limit);
  MaxA = MIN (limit, n);
  Result = 0;
  for (Index = MinA; Index <= MaxA; Index++) {
    MaxB = MIN (n - Index, limit);
    MinB = MAX (0, n - Index - limit);
    Result += (MaxB - MinB + 1);
  }

  return Result;

}

void
main (
  void
  )
{
  long long  Result;

  //
  // Example 1:
  //
  // Input: n = 5, limit = 2
  // Output: 3
  // Explanation: There are 3 ways to distribute 5 candies such that no child gets more than 2 candies: (1, 2, 2), (2, 1, 2) and (2, 2, 1).
  // Example 2:
  //
  // Input: n = 3, limit = 3
  // Output: 10
  // Explanation: There are 10 ways to distribute 3 candies such that no child gets more than 3 candies: (0, 0, 3), (0, 1, 2), (0, 2, 1), (0, 3, 0), (1, 0, 2), (1, 1, 1), (1, 2, 0), (2, 0, 1), (2, 1, 0) and (3, 0, 0).
  //

  Result = distributeCandies (5, 2);
  if (Result == 3) {
    printf ("The distributeCandies () is %lld and the test result is passed\n", Result);
  } else {
    printf ("The expected distributeCandies () is %lld  but it is %lld. The test result is failed\n", 4LL, Result);
  }

  Result = distributeCandies (3, 3);
  if (Result == 10) {
    printf ("The distributeCandies () is %lld and the test result is passed\n", Result);
  } else {
    printf ("The expected distributeCandies () is %lld  but it is %lld. The test result is failed\n", 10LL, Result);
  }

}