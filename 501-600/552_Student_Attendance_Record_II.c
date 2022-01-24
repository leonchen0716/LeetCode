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
// An attendance record for a student can be represented as a string where each
// character signifies whether the student was absent, late, or present on that
// day. The record only contains the following three characters:
//
// 'A': Absent.
// 'L': Late.
// 'P': Present.
// Any student is eligible for an attendance award if they meet both of the following criteria:
//
// The student was absent ('A') for strictly fewer than 2 days total.
// The student was never late ('L') for 3 or more consecutive days.
// Given an integer n, return the number of possible attendance records of length n that make a
// student eligible for an attendance award. The answer may be very large, so return it modulo 10^9 + 7.
//
// Runtime: 63 ms
// Memory Usage: 32.6 MB
//
int checkRecord(int n){
  //
  //  Refer the great explanation from
  //  https://leetcode.com/problems/student-attendance-record-ii/discuss/101643/Share-my-O(n)-C%2B%2B-DP-solution-with-thinking-process-and-explanation
  //  Finally, the recursive formula group becomes
  //
  //  P(n) = A(n - 1) + P(n - 1) + L(n - 1), n >= 2.
  //  L(n) = A(n - 1) + P(n - 1) + A(n - 2) + P(n - 2), n >= 3.
  //  A(n) = A(n - 1) + A(n - 2) + A(n - 3), n >= 4.
  //  Here, noAP(n) and noAL(n) disappeared.
  //
  //  with Initial value
  //
  //  P(1) = 1.
  //  L(1) = 1, L(2) = 3.
  //  A(1) = 1, A(2) = 2, A(3) = 4.
  //
  int   *P;
  int   *L;
  int   *A;
  int   Total;
  int   Index;

  if (n == 1) {
    return 3;
  }
  if (n == 2) {
    return 8;
  }

  P = malloc ((n + 1) * sizeof (int));
  L = malloc ((n + 1) * sizeof (int));
  A = malloc ((n + 1) * sizeof (int));
  P[1] = 1;
  P[2] = 3;
  L[1] = 1;
  L[2] = 3;
  A[1] = 1;
  A[2] = 2;
  A[3] = 4;

  for (Index = 3; Index <= n; Index++) {
    P[Index] = ((P[Index - 1] + L[Index - 1]) % MODULE_VALUE + A[Index - 1]) % MODULE_VALUE;
    L[Index] = ((P[Index - 1] + A[Index - 1]) % MODULE_VALUE + (A[Index - 2] + P[Index - 2]) % MODULE_VALUE) % MODULE_VALUE;
    if (Index > 3) {
      A[Index] = ((A[Index - 1] + A[Index - 2]) % MODULE_VALUE + A[Index - 3]) % MODULE_VALUE;
    }
  }
  Total = ((P[n] + L[n]) % MODULE_VALUE + A[n]) % MODULE_VALUE;
  free (P);
  free (L);
  free (A);
  return Total;
}
//
// Example 1:
//
// Input: n = 2
// Output: 8
// Explanation: There are 8 records with length 2 that are eligible for an award:
// "PP", "AP", "PA", "LP", "PL", "AL", "LA", "LL"
// Only "AA" is not eligible because there are 2 absences (there need to be fewer than 2).
// Example 2:
//
// Input: n = 1
// Output: 3
// Example 3:
//
// Input: n = 10101
// Output: 183236316
//
void
main (
  void
  )
{
  printf ("checkRecord is %d\n", checkRecord (2));
  printf ("checkRecord is %d\n", checkRecord (1));
  printf ("checkRecord is %d\n", checkRecord (3));
  printf ("checkRecord is %d\n", checkRecord (10101));
}



