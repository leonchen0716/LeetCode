#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"


#if 0
double m [202][202] = {0};


double dfs (int a, int b) {
  int row;
  int col;
  if (a <= 0 && b <= 0) {
    return 0.5;
  }
  if (a <= 0) {
    return 1;
  }
  if (b <= 0) {
    return 0;
  }
  row = a % 25 != 0 ?  a / 25 + 1 : a / 25;
  col = b % 25 != 0 ?  b / 25 + 1 : b / 25;
  if (m[row][col] != 0) {
    return m[row][col];
  }
  m[row][col] = 0.25 * (dfs (a - 100, b) + dfs (a - 75, b - 25) + dfs (a - 50, b - 50) + dfs (a - 25, b - 75));
  return m[row][col];
}
//
// You have two soups, A and B, each starting with n mL. On every turn, one of the
// following four serving operations is chosen at random, each with probability 0.25
// independent of all previous turns:
//
// pour 100 mL from type A and 0 mL from type B
// pour 75 mL from type A and 25 mL from type B
// pour 50 mL from type A and 50 mL from type B
// pour 25 mL from type A and 75 mL from type B
// Note:
//
// There is no operation that pours 0 mL from A and 100 mL from B.
// The amounts from A and B are poured simultaneously during the turn.
// If an operation asks you to pour more than you have left of a soup, pour all that
// remains of that soup.
// The process stops immediately after any turn in which one of the soups is used up.
//
// Return the probability that A is used up before B, plus half the probability that both
// soups are used up in the same turn. Answers within 10^-5 of the actual answer will be accepted.
//
// Constraints:
//
// 0 <= n <= 10^9
//
// Runtime 0    ms  Beats  100.00%
// Memory  8.35 MB  Beats  14.29%
//
double soupServings(int n) {
  return n >= 5000 ? 1 : dfs (n, n);

}
#endif
double m [202][202] = {0};


double dfs (int a, int b) {
  int row;
  int col;
  if (a <= 0 && b <= 0) {
    return 0.5;
  }
  if (a <= 0) {
    return 1;
  }
  if (b <= 0) {
    return 0;
  }
  if (m[a][b] != 0) {
    return m[a][b];
  }
  m[a][b] = 0.25 * (dfs (a - 4, b) + dfs (a - 3, b - 1) + dfs (a - 2, b - 2) + dfs (a - 1, b - 3));
  return m[a][b];
}
//
// You have two soups, A and B, each starting with n mL. On every turn, one of the
// following four serving operations is chosen at random, each with probability 0.25
// independent of all previous turns:
//
// pour 100 mL from type A and 0 mL from type B
// pour 75 mL from type A and 25 mL from type B
// pour 50 mL from type A and 50 mL from type B
// pour 25 mL from type A and 75 mL from type B
// Note:
//
// There is no operation that pours 0 mL from A and 100 mL from B.
// The amounts from A and B are poured simultaneously during the turn.
// If an operation asks you to pour more than you have left of a soup, pour all that
// remains of that soup.
// The process stops immediately after any turn in which one of the soups is used up.
//
// Return the probability that A is used up before B, plus half the probability that both
// soups are used up in the same turn. Answers within 10^-5 of the actual answer will be accepted.
//
// Constraints:
//
// 0 <= n <= 10^9
//
// Runtime 0    ms  Beats  100.00%
// Memory  8.35 MB  Beats  14.29%
//
double soupServings(int n) {
  //
  // Simplify the 25ml as 1 service and then we can simplify the implementation
  // need calculate the col and number in m 2-dimension array.
  //
  return n >= 5000 ? 1 : dfs ((n + 24) / 25, (n + 24) / 25);

}


int
main (
  void
  )
{
  double  Result;
  int     Index;
  //
  // Example 1:
  //
  // Input: n = 50
  // Output: 0.62500
  // Explanation:
  // If we perform either of the first two serving operations, soup A will become empty first.
  // If we perform the third operation, A and B will become empty at the same time.
  // If we perform the fourth operation, B will become empty first.
  // So the total probability of A becoming empty first plus half the probability that A and B become empty at the same time, is 0.25 * (1 + 1 + 0.5 + 0) = 0.625.
  // Example 2:
  //
  // Input: n = 100
  // Output: 0.71875
  // Explanation:
  // If we perform the first serving operation, soup A will become empty first.
  // If we perform the second serving operations, A will become empty on performing operation [1, 2, 3], and both A and B become empty on performing operation 4.
  // If we perform the third operation, A will become empty on performing operation [1, 2], and both A and B become empty on performing operation 3.
  // If we perform the fourth operation, A will become empty on performing operation 1, and both A and B become empty on performing operation 2.
  // So the total probability of A becoming empty first plus half the probability that A and B become empty at the same time, is 0.71875.
  //
  printf ("\n\n");




  Result = soupServings (50);
  if (Result <= 0.625 + 0.00001 && Result >= 0.625 - 0.00001) {
    printf ("The test reuslt is passed and the result is %llf.\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %llf but the result is %llf\n", 0.625, Result);
  }

  Result = soupServings (100);
  if (Result <= 0.71875 + 0.00001 && Result >= 0.71875 - 0.00001) {
    printf ("The test reuslt is passed and the result is %llf.\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %llf but the result is %llf\n", 0.71875, Result);
  }

  Result = soupServings (51);
  if (Result <= 0.65625 + 0.00001 && Result >= 0.65625 - 0.00001) {
    printf ("The test reuslt is passed and the result is %llf.\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %llf but the result is %llf\n", 0.65625, Result);
  }
//  for (Index = 100; Index < 7000; Index += 25) {
//    printf ("Index=%d and the result is %llf\n", Index, soupServings (Index));
//  }
  return 0;
}