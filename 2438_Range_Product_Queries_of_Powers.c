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

#define  MOD     1000000007
//
// Given a positive integer n, there exists a 0-indexed array called powers, composed of the minimum number of powers of 2 that sum to n.
// The array is sorted in non-decreasing order, and there is only one way to form the array.
//
// You are also given a 0-indexed 2D integer array queries, where queries[i] = [lefti, righti]. Each queries[i] represents a query where
// you have to find the product of all powers[j] with lefti <= j <= righti.
//
// Return an array answers, equal in length to queries, where answers[i] is the answer to the ith query. Since the answer to the ith query
// may be too large, each answers[i] should be returned modulo 10^9 + 7.
//
// Constraints:
//
// 1 <= n <= 10^9
// 1 <= queries.length <= 10^5
// 0 <= starti <= endi < powers.length
//
// Runtime  14    ms  Beats  33.33%
// Memory   81.53 MB  Beats  8.33%
//
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* productQueries(int n, int** queries, int queriesSize, int* queriesColSize, int* returnSize) {
  int         Record[32] = {0};
  int         Cnt;
  int         TotalCnt;
  int         *Result;
  long long   Current;
  int         Index;

  TotalCnt = 0;
  for (Index = 0; n != 0; Index++) {
    if ((n & 1) == 1) {
      Record[TotalCnt++] = Index;
    }
    n >>= 1;
  }
  Result = malloc (queriesSize * sizeof (int));

  for (Index = 0; Index < queriesSize; Index++) {
    Current = 0;
    for (Cnt = queries[Index][0]; Cnt < TotalCnt && Cnt <= queries[Index][1]; Cnt++) {
      if (Current == 0) {
        Current = 1 << Record[Cnt];
      } else {
        Current *= 1 << Record[Cnt];
        Current %= MOD;
      }
    }
    Result[Index] = (int)Current;
  }

  * returnSize = queriesSize;
  return Result;
}



int
main (
  void
  )
{
  int queries1[3][2] = {{0,1},{2,2},{0,3}};
  int queries2[1][2] = {{0,0}};
  int **queries;
  int Result1[] = {2,4,64};
  int Result2[] = {2};
  int Row;
  int Col;
  int RetSize;
  int *Result;
  int Index;
  //
  // Example 1:
  //
  // Input: n = 15, queries = [[0,1],[2,2],[0,3]]
  // Output: [2,4,64]
  // Explanation:
  // For n = 15, powers = [1,2,4,8]. It can be shown that powers cannot be a smaller size.
  // Answer to 1st query: powers[0] * powers[1] = 1 * 2 = 2.
  // Answer to 2nd query: powers[2] = 4.
  // Answer to 3rd query: powers[0] * powers[1] * powers[2] * powers[3] = 1 * 2 * 4 * 8 = 64.
  // Each answer modulo 109 + 7 yields the same answer, so [2,4,64] is returned.
  // Example 2:
  //
  // Input: n = 2, queries = [[0,0]]
  // Output: [2]
  // Explanation:
  // For n = 2, powers = [2].
  // The answer to the only query is powers[0] = 2. The answer modulo 109 + 7 is the same, so [2] is returned.
  //
  printf ("\n\n");

  Row = 3;
  queries = malloc (Row * sizeof (int *));
  for (Index = 0; Index < Row; Index++) {
    queries[Index] = malloc (2 * sizeof (int));
    memcpy (queries[Index], queries1[Index], 2 * sizeof (int));
  }
  Col = 2;
  Result = productQueries (15, queries, Row, &Col, &RetSize);
  if (RetSize == 3 && memcmp (Result, Result1, RetSize * sizeof(int)) == 0) {
    printf ("The test reuslt is passed and the result is :\n");
    PrintArray (Result1, sizeof (Result1) / sizeof (int));
  } else {
    printf ("The test reuslt is failed. The expected result is :\n");
    PrintArray (Result1, sizeof (Result1) / sizeof (int));
    printf ("But the result is :\n");
    PrintArray (Result, RetSize);
  }
  Row = 1;
  queries = malloc (Row * sizeof (int *));
  for (Index = 0; Index < Row; Index++) {
    queries[Index] = malloc (2 * sizeof (int));
    memcpy (queries[Index], queries2[Index], 2 * sizeof (int));
  }
  Col = 2;
  Result = productQueries (2, queries, Row, &Col, &RetSize);
  if (RetSize == 1 && memcmp (Result, Result2, RetSize * sizeof(int)) == 0) {
    printf ("The test reuslt is passed and the result is :\n");
    PrintArray (Result2, sizeof (Result2) / sizeof (int));
  } else {
    printf ("The test reuslt is failed. The expected result is :\n");
    PrintArray (Result2, sizeof (Result2) / sizeof (int));
    printf ("But the result is :\n");
    PrintArray (Result, RetSize);
  }

  return 0;
}