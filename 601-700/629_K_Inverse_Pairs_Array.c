#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"


#define  MODULE_VALUE  1000000007
//
// For an integer array nums, an inverse pair is a pair of
// integers [i, j] where 0 <= i < j < nums.length and
// nums[i] > nums[j].
//
// Given two integers n and k, return the number of different
// arrays consist of numbers from 1 to n such that there are
// exactly k inverse pairs. Since the answer can be huge, return
// it modulo 10^9 + 7.
//
int kInversePairs(int n, int k){
  //
  //  refer to https://leetcode.com/problems/k-inverse-pairs-array/discuss/104815/Java-DP-O(nk)-solution
  //           https://leetcode.com/problems/k-inverse-pairs-array/discuss/104822/Python-Straightforward-with-Explanation
  //
  //  Using Dp to resolve this problem
  //  Dp[n][k] denotes the number of arrays that have k inverse pairs for array composed of 1 to n
  //  Using n = 4 and try to increase to 5 as an example.
  //  Dp[5][k]
  //  xxxx5  <--- Dp[4][k]
  //  xxx5x  <--- Dp[4][k - 1]   <--- 5x    will have one   new pair so it is k - 1
  //  xx5xx  <--- Dp[4][k - 2]   <--- 5xx   will have two   new pair so it is k - 2
  //  x5xxx  <--- Dp[4][k - 3]   <--- 5xxx  will have three new pair so it is k - 3
  //  5xxxx  <--- Dp[4][k - 4]   <--- 5xxxx will have four  new pair so it is k - 4
  //  Dp[5][k] = Dp[4][k] + Dp[4][k - 1] + Dp[4][k - 2] +Dp[4][k - 3] + Dp[4][k - 4]
  //  so Dp[n][k]     = Dp[n - 1][k] +     Dp[n - 1][k - 1] + Dp[n - 1][k - 2]... + Dp[n - 1][k - n + 1]
  //     Dp[n][k + 1] = Dp[n - 1][k + 1] + Dp[n - 1][k]     + Dp[n - 1][k - 1]... + Dp[n - 1][k - n + 2]
  //  Combine above 2 functios
  //  Dp[n][k + 1] = Dp[n - 1][k + 1] + Dp[n][k] - Dp[n - 1][k - n + 1]
  //  Using k to replace k + 1
  //  Dp[n][k] = Dp[n - 1][k] + Dp[n][k - 1] - Dp[n - 1][k - n]
  //
  //  How many pairs will have ?
  //  The max pairs for n is (n * (n - 1)) / 2 so if k is larger than this value this result is 0.
  //  if K is 0 then result must be 1. if k == (n * (n - 1)) / 2 the result must be 1.
  //
  //  n is 2 and k is 0 the reuslt is 1 and n is 2 and k is 1 the result is 1.
  //  n is any value and k is 0 the result must be 1.
  //
  //  Based on the this, we can come up the solution.
  //
  long long   **Dp;
  int         Result;
  int         Index;
  int         Count;

  if (k > (n * (n - 1)) / 2) {
    return 0;
  }
  if (k == 0 || k == (n * (n - 1)) / 2) {
    return 1;
  }

  Dp = malloc ((n + 1) * sizeof (long long *));
  for (Index = 0; Index < n + 1; Index++) {
    Dp[Index] = calloc ((k + 1), sizeof (long long));
  }

  Dp[2][0] = 1;
  Dp[2][1] = 1;

  for (Index = 3; Index <= n; Index++) {
    Dp[Index][0] = 1;
    for (Count = 1; Count <= k; Count++) {
      Dp[Index][Count] = Dp[Index - 1][Count] + Dp[Index][Count - 1];
      if (Count >= Index) {
        Dp[Index][Count] -= Dp[Index - 1][Count - Index];
      }
      Dp[Index][Count] = (Dp[Index][Count] + MODULE_VALUE) % MODULE_VALUE;
    }
  }


  Result = Dp[n][k];
  for (Index = 0; Index < n + 1; Index++) {
    free (Dp[Index]);
  }
  free (Dp);
  return Result;
}
//
// Example 1:
// Input: n = 3, k = 0
// Output: 1
// Explanation: Only the array [1,2,3] which consists of numbers from 1 to 3 has exactly 0 inverse pairs.
//
// Example 2:
// Input: n = 3, k = 1
// Output: 2
// Explanation: The array [1,3,2] and [2,1,3] have exactly 1 inverse pair.
//
void
main (
  void
  )
{

  printf ("kInversePairs is %d\n", kInversePairs (3, 0));
  printf ("kInversePairs is %d\n", kInversePairs (3, 1));
  printf ("kInversePairs is %d\n", kInversePairs (50, 7));
}
