#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"
//
// You have two types of tiles: a 2 x 1 domino shape and a tromino shape. You may rotate
// these shapes.
//
// Given an integer n, return the number of ways to tile an 2 x n board. Since the answer
// may be very large, return it modulo 109 + 7.
//
// In a tiling, every square must be covered by a tile. Two tilings are different if and
// only if there are two 4-directionally adjacent cells on the board such that exactly one
// of the tilings has both squares occupied by a tile.
//
// Constraints:
//
// 1 <= n <= 1000
//
// Runtime 0    ms  Beats 100.00%
// Memory  8.17 MB  Beats 41.67%
//
int numTilings(int n) {
  int ModValue = 1000000007;
  int Record[1001] = {1, 1, 2, 5, 0};
  int Index;
  //
  // No idea about how to come out rule to implement DP solution.
  // Refer to https://leetcode.com/problems/domino-and-tromino-tiling/solutions/116581/detail-and-explanation-of-o-n-solution-why-dp-n-2-d-n-1-dp-n-3/?envType=daily-question&envId=2025-05-05
  // dp[n]=dp[n-1]+dp[n-2]+ 2*(dp[n-3]+...+d[0])
  // =dp[n-1]+dp[n-2]+dp[n-3]+dp[n-3]+2*(dp[n-4]+...+d[0])
  // =dp[n-1]+dp[n-3]+(dp[n-2]+dp[n-3]+2*(dp[n-4]+...+d[0]))
  // =dp[n-1]+dp[n-3]+dp[n-1]
  // =2*dp[n-1]+dp[n-3]
  //
  if (n < 4) {
    return Record[n];
  }
  for (Index = 4; Index <= n; Index++) {
   Record[Index] = ((2 * Record[Index - 1]) % ModValue  + Record[Index - 3]) % ModValue;
  }
  return Record[n];
}

int
main (
  void
  )
{
  int Result;
  //
  // Example 1:
  //
  //
  // Input: n = 3
  // Output: 5
  // Explanation: The five different ways are show above.
  // Example 2:
  //
  // Input: n = 1
  // Output: 1
  //
  printf ("\n\n");


  Result = numTilings (3);
  if (Result == 5) {
    printf ("The numTilings is 5 and result is passed.\n");
  } else {
    printf ("The numTilings expected result is 5 but the result is %d so it is failed.\n", Result);
  }

  Result = numTilings (1);
  if (Result == 1) {
    printf ("The numTilings is 1 and result is passed.\n");
  } else {
    printf ("The numTilings expected result is 1 but the result is %d so it is failed.\n", Result);
  }

}