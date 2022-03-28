#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <limits.h>
#include "uthash.h"


#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))
//
// Given two strings s1 and s2, return the lowest ASCII sum of deleted characters to make two strings equal.
//
// Runtime: 32 ms
// Memory Usage: 14.2 MB
//
int minimumDeleteSum(char * s1, char * s2){
  int   Len1;
  int   Len2;
  int   Row;
  int   Col;
  int   **Dp;
  int   Result;

  //
  // This is a classic DP question so using DP method to resolve it directly.
  //
  Len1 = strlen (s1);
  Len2 = strlen (s2);

  Dp = malloc ((Len1 + 1) * sizeof (int *));
  for (Row = 0; Row <= Len1; Row++) {
    Dp[Row] = malloc ((Len2 + 1) * sizeof (int));
  }
  Dp[0][0] = 0;
  for (Col = 1; Col <= Len2; Col++) {
    Dp[0][Col] = Dp[0][Col - 1] + s2[Col - 1];
  }
  for (Row = 1; Row <= Len1; Row++) {
    Dp[Row][0] = Dp[Row - 1][0] + s1[Row - 1];
  }
  for (Row = 1; Row <= Len1; Row++) {
    for (Col = 1; Col <= Len2; Col++) {
      if (s1[Row - 1] == s2[Col - 1]) {
        Dp[Row][Col] = Dp[Row - 1][Col - 1];
      } else {
        Dp[Row][Col] = MIN (Dp[Row - 1][Col] + s1[Row - 1], Dp[Row][Col - 1] + s2[Col - 1]);
      }
    }
  }

  Result = Dp[Len1][Len2];
  for (Row = 0; Row <= Len1; Row++) {
    free (Dp[Row]);
  }
  free (Dp);
  return Result;


}
//
// Example 1:
//
// Input: s1 = "sea", s2 = "eat"
// Output: 231
// Explanation: Deleting "s" from "sea" adds the ASCII value of "s" (115) to the sum.
// Deleting "t" from "eat" adds 116 to the sum.
// At the end, both strings are equal, and 115 + 116 = 231 is the minimum sum possible to achieve this.
// Example 2:
//
// Input: s1 = "delete", s2 = "leet"
// Output: 403
// Explanation: Deleting "dee" from "delete" to turn the string into "let",
// adds 100[d] + 101[e] + 101[e] to the sum.
// Deleting "e" from "leet" adds 101[e] to the sum.
// At the end, both strings are equal to "let", and the answer is 100+101+101+101 = 403.
// If instead we turned both strings into "lee" or "eet", we would get answers of 433 or 417, which are higher.
//
void
main (
  void
  )
{

  printf ("minimumDeleteSum is %d\n", minimumDeleteSum ("sea", "eat"));
  printf ("minimumDeleteSum is %d\n", minimumDeleteSum ("delete", "leet"));

}


