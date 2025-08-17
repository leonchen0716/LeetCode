#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

#if 0
//
// Alice plays the following game, loosely based on the card game "21".
//
// Alice starts with 0 points and draws numbers while she has less than k points.
// During each draw, she gains an integer number of points randomly from the range
// [1, maxPts], where maxPts is an integer. Each draw is independent and the outcomes
// have equal probabilities.
//
// Alice stops drawing numbers when she gets k or more points.
//
// Return the probability that Alice has n or fewer points.
//
// Answers within 10-5 of the actual answer are considered accepted.
//
// Constraints:
//
// 0 <= k <= n <= 10^4
// 1 <= maxPts <= 10^4
//
double new21Game(int n, int k, int maxPts) {
  int      Index;
  double   *Record;
  double   Prob;
  double   Prev;
  double   Result;

  //
  // Refer to https://leetcode.com/problems/new-21-game/solutions/132503/my-take-on-how-to-reach-at-solution-by-c-erld/
  // Using sliding window to resolve this problem.
  //
  if (n >= k + maxPts - 1) {
    return 1.0;
  }
  Prob = 1.0 / (maxPts + 0.0);
  Record = malloc ((n + 1) * sizeof (double));
  Record[0] = 1.0;
  Prev = 0;
  for (Index = 1; Index <= k; Index++) {
    Prev = Prev - (Index - maxPts - 1 >= 0 ? Record[Index - maxPts - 1] : 0)  + Record[Index - 1];
    Record[Index] = Prev * Prob;
  }
  Result = Record[k];
  for (Index = k + 1; Index <= n; Index++) {
    Prev = Prev - (Index - maxPts - 1 >= 0 ? Record[Index - maxPts - 1] : 0);
    Record[Index] = Prev * Prob;
    Result += Record[Index];
  }
  free (Record);
  return Result;
}
#endif
//
// Alice plays the following game, loosely based on the card game "21".
//
// Alice starts with 0 points and draws numbers while she has less than k points.
// During each draw, she gains an integer number of points randomly from the range
// [1, maxPts], where maxPts is an integer. Each draw is independent and the outcomes
// have equal probabilities.
//
// Alice stops drawing numbers when she gets k or more points.
//
// Return the probability that Alice has n or fewer points.
//
// Answers within 10-5 of the actual answer are considered accepted.
//
// Constraints:
//
// 0 <= k <= n <= 10^4
// 1 <= maxPts <= 10^4
//
// Runtime  0      ms  Beats  100.00%
// Memory   11.34  MB  Beats  0.00%
//
double new21Game(int n, int k, int maxPts) {
  int      Index;
  double   *Record;
  double   Prob;
  double   Prev;
  double   Result;

  //
  // reach to k will stop so the largest value is k - 1 to add maxPts.
  // if n >= k - 1 + maxPts, the probability is 1.
  //
  if (n >= k - 1 + maxPts || k == 0) {
    return 1.0;
  }
  Record = malloc ((n + 1) * sizeof (double));
  Record[0] = 1.0;
  Prob = 1.0 / (maxPts + 0.0);
  Prev = 0;
  Result = 0;
  //
  // p (x) = (P(x - maxPts) + P(x - maxPts + 1) + ....... + p (x - 2) + p (x - 1)) / maxPts
  //
  for (Index = 1; Index <= n; Index++) {
    if (Index >= maxPts + 1) {
      Prev -= Record[Index - maxPts - 1];
    }
    if (Index <= k) {
      Prev += Record[Index - 1];
    }
    Record[Index] = Prev * Prob;
    if (Index >= k) {
      Result += Record[Index];
    }
  }
  free (Record);
  return Result;
}

int
main (
  void
  )
{

  double          Result;
  //
  // Example 1:
  //
  // Input: n = 10, k = 1, maxPts = 10
  // Output: 1.00000
  // Explanation: Alice gets a single card, then stops.
  // Example 2:
  //
  // Input: n = 6, k = 1, maxPts = 10
  // Output: 0.60000
  // Explanation: Alice gets a single card, then stops.
  // In 6 out of 10 possibilities, she is at or below 6 points.
  // Example 3:
  //
  // Input: n = 21, k = 17, maxPts = 10
  // Output: 0.73278
  //
  printf ("\n\n");

  Result = new21Game (10, 1, 10);
  if (Result >= 1 - 0.00001 && Result <= 1 + 0.00001 ) {
    printf ("new21Game (10, 1, 10) tset result is passed and value is %llf\n", Result);
  } else {
    printf ("new21Game (10, 1, 10) tset result is failed and value is %llf\n", Result);
  }

  Result = new21Game (6, 1, 10);
  if (Result >= 0.6 - 0.00001 && Result <= 0.6 + 0.00001 ) {
    printf ("new21Game (6, 1, 10) tset result is passed and value is %llf\n", Result);
  } else {
    printf ("new21Game (6, 1, 10) tset result is failed and value is %llf\n", Result);
  }

  Result = new21Game (21, 17, 10);
  if (Result >= 0.73278 - 0.00001 && Result <= 0.73278 + 0.00001 ) {
    printf ("new21Game (21, 17, 10) tset result is passed and value is %llf\n", Result);
  } else {
    printf ("new21Game (21, 17, 10) tset result is failed and value is %llf\n", Result);
  }

  Result = new21Game (0, 0, 2);
  if (Result >= 1.0 - 0.00001 && Result <= 1.0 + 0.00001 ) {
    printf ("new21Game (0, 0, 2) tset result is passed and value is %llf\n", Result);
  } else {
    printf ("new21Game (0, 0, 2) tset result is failed and value is %llf\n", Result);
  }
}