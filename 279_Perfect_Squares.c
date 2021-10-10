#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

#define  MAX_NUM 100000
//
// Given an integer n, return the least number of perfect square numbers that sum to n.
//
// A perfect square is an integer that is the square of an integer; in other words, it is
// the product of some integer with itself. For example, 1, 4, 9, and 16 are perfect
// squares while 3 and 11 are not.
//
// Input: n = 12
// Output: 3
// Explanation: 12 = 4 + 4 + 4.
//
// Input: n = 13
// Output: 2
// Explanation: 13 = 4 + 9.
//
// Runtime: 64 ms
// Memory Usage: 8.6 MB
//
int numSquares(int n){
  int  *Dp;
  int  Index;
  int  PowIndex;
  int  Result;


  //
  // Using dp to reolve this issue.
  // 1. allocate DP array with n + 1 size.
  // 2. set index 0 of Dp array to 0.
  // 3. set ohter members to a value which is larger than max numSqaures (I use 100000 but 4 is large enough.)
  // 4. Any value if it can be n == p * P + index, the min value in Dp[Index] + 1 and Dp[Index + PowIndex * PowIndex]
  //    should be update to Dp[Index + PowIndex * PowIndex].
  //
  Dp = (int *)malloc (sizeof (int) * (n + 1));
  Dp[0] = 0;
  for (Index = 1; Index < n + 1; Index++) {
    Dp[Index] = MAX_NUM;
  }
  for (Index = 0; Index <= n; Index++) {
    for (PowIndex = 1; Index + PowIndex * PowIndex <= n; PowIndex++) {
      if (Dp[Index] + 1 < Dp[Index + PowIndex * PowIndex]) {
        Dp[Index + PowIndex * PowIndex] = Dp[Index] + 1;
      }
    }
  }
  PrintArray (Dp, n + 1);
  Result = Dp[n];
  free (Dp);
  return Result;
}

#if 0
//
//Runtime: 0 ms
//Memory Usage: 5.6 MB
//
int numSquares(int n){
  int Num1;
  int Num2;

  //
  // refer https://leetcode.com/problems/perfect-squares/discuss/71533/O(sqrt(n))-in-Ruby-C%2B%2B-C article.
  // and it is based on Lagrange's four-square theorem and can refer to https://en.wikipedia.org/wiki/Lagrange%27s_four-square_theorem
  // math theory is very powerful and it can enhance the time from O(nlogn) or O(n^2) to O(n). But it is not easy to understand so I just
  // add the code for the future reference.
  //
  while (n % 4 == 0) {
    n /= 4;
  }
  if (n % 8 == 7) {
    return 4;
  }

  for (int Num1 = 0; Num1 * Num1 <= n; Num1++) {
    Num2 = sqrt(n - Num1 * Num1);
    if (Num1 * Num1 + Num2 * Num2 == n) {
        return !!Num1 + 1;
    }
  }
  return 3;
}
#endif

int
main (
  void
  )
{
  printf ("numSquares is %d\n", numSquares (12));
  printf ("numSquares is %d\n", numSquares (13));
}



