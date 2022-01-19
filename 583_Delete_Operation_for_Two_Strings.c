#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#if 0
#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
//
// Given two strings word1 and word2, return the minimum number of steps
// required to make word1 and word2 the same.
//
// In one step, you can delete exactly one character in either string.
//
// Runtime: 7 ms
// Memory Usage: 11.1 MB
//
int minDistance(char * word1, char * word2){
  int  Len1;
  int  Len2;
  int  Row;
  int  Result;
  int  Offset1;
  int  Offset2;
  int  **Dp;

  Len1 = strlen (word1);
  Len2 = strlen (word2);

  Dp = malloc ((Len1 + 1) * sizeof (int *));
  for (Row = 0; Row <= Len1; Row++) {
    Dp[Row] = calloc ((Len2 + 1), sizeof (int));
  }
  //
  // Dp records the longest common subsequence.
  //
  for (Offset1 = 1; Offset1 <= Len1; Offset1++) {
    for (Offset2 = 1; Offset2 <= Len2; Offset2++) {
      if (word1[Offset1 - 1] == word2[Offset2 - 1]) {
        //
        // increase 1 character for longest common subsequence.
        //
        Dp[Offset1][Offset2] = 1 + Dp[Offset1 - 1][Offset2 - 1];
      } else {
        //
        // Get the preivous characters for longest common subsequence.
        //
        Dp[Offset1][Offset2] = MAX (Dp[Offset1][Offset2 - 1], Dp[Offset1 - 1][Offset2]);
      }
    }
  }
  Result = Len1 + Len2 - 2 * Dp[Len1][Len2];
  for (Row = 0; Row <= Len1; Row++) {
    free (Dp[Row]);
  }
  free (Dp);
  return Result;
}
#endif

#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))
//
// Given two strings word1 and word2, return the minimum number of steps
// required to make word1 and word2 the same.
//
// In one step, you can delete exactly one character in either string.
//
// Runtime: 28 ms
// Memory Usage: 11.1 MB
//
int minDistance(char * word1, char * word2){
  int  Len1;
  int  Len2;
  int  Row;
  int  Col;
  int  Result;
  int  Offset1;
  int  Offset2;
  int  **Dp;

  //
  // Method 2: using 72_Edit_Distance.c algorithm to resolve this problem.
  //
  Len1 = strlen (word1);
  Len2 = strlen (word2);

  Dp = malloc ((Len1 + 1) * sizeof (int *));
  for (Row = 0; Row <= Len1; Row++) {
    Dp[Row] = calloc ((Len2 + 1), sizeof (int));
  }
  for (Col = 1; Col <= Len2; Col++) {
    Dp[0][Col] = Col;
  }
  for (Row = 1; Row <= Len1; Row++) {
    Dp[Row][0] = Row;
  }
  //
  // Dp records the longest common subsequence.
  //
  for (Offset1 = 1; Offset1 <= Len1; Offset1++) {
    for (Offset2 = 1; Offset2 <= Len2; Offset2++) {
      if (word1[Offset1 - 1] == word2[Offset2 - 1]) {
        Dp[Offset1][Offset2] = Dp[Offset1 - 1][Offset2 - 1];
      } else {
        Dp[Offset1][Offset2] = 1 + MIN (Dp[Offset1][Offset2 - 1], Dp[Offset1 - 1][Offset2]);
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
// Input: word1 = "sea", word2 = "eat"
// Output: 2
// Explanation: You need one step to make "sea" to "ea" and another step to make "eat" to "ea".
// Example 2:
//
// Input: word1 = "leetcode", word2 = "etco"
// Output: 4
//
void
main (
  void
  )
{
  printf ("minDistance is %d\n", minDistance ("sea", "eat"));
  printf ("minDistance is %d\n", minDistance ("leetcode", "etco"));
}
