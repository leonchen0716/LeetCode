#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

void
PrintMatrix (int **matrix, int matrixSize) {

  int Col;
  int Row;

  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixSize; Col++) {
       printf ("  %3d", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");
}

#if 0
#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
//
// Given a string s, find the longest palindromic subsequence's length in s.
//
// A subsequence is a sequence that can be derived from another sequence by deleting
// some or no elements without changing the order of the remaining elements.
//
// Runtime: 40 ms
// Memory Usage: 71.8 MB
//
int longestPalindromeSubseq(char * s){
  int  Row;
  int  Col;
  int  Len;
  int  **Dp;
  int  Result;

  //
  // Step by Step, using "axbdba" and result is 5 as example.
  // Step 1:
  //  a  x  b  d  b  a
  //  1  0  0  0  0  0
  //  0  1  0  0  0  0
  //  0  0  1  0  0  0
  //  0  0  0  1  0  0
  //  0  0  0  0  1  0
  //  0  0  0  0  0  1
  //
  // Step 2:
  //  a  x  b  d  b  a
  //  1  0  0  0  0  0
  //  1  1  0  0  0  0
  //  0  0  1  0  0  0
  //  0  0  0  1  0  0
  //  0  0  0  0  1  0
  //  0  0  0  0  0  1
  //
  // Step 3:
  //  a  x  b  d  b  a
  //  1  0  0  0  0  0
  //  1  1  0  0  0  0
  //  1  1  1  0  0  0
  //  0  0  0  1  0  0
  //  0  0  0  0  1  0
  //  0  0  0  0  0  1
  //
  // Step 4:
  //  a  x  b  d  b  a
  //  1  0  0  0  0  0
  //  1  1  0  0  0  0
  //  1  1  1  0  0  0
  //  1  1  1  1  0  0
  //  0  0  0  0  1  0
  //  0  0  0  0  0  1
  //
  // Step 5:
  //  a  x  b  d  b  a
  //  1  0  0  0  0  0
  //  1  1  0  0  0  0
  //  1  1  1  0  0  0
  //  1  1  1  1  0  0
  //  3  3  3  1  1  0
  //  0  0  0  0  0  1
  //
  // Step 6:
  //  a  x  b  d  b  a
  //  1  0  0  0  0  0
  //  1  1  0  0  0  0
  //  1  1  1  0  0  0
  //  1  1  1  1  0  0
  //  3  3  3  1  1  0
  //  5  3  3  1  1  1
  //

  Len = strlen (s);
  Dp = malloc (Len * sizeof (int *));
  for (Row = 0; Row < Len; Row++) {
    Dp[Row] = calloc (Len, sizeof (int));
    Dp[Row][Row] = 1;
  }

  for (Row = 1; Row < Len; Row++) {
    for (Col = Row - 1; Col >= 0; Col--) {
      if (s[Row] == s[Col]) {
         Dp[Row][Col] = Dp[Row - 1][Col + 1] + 2;
      } else {
        Dp[Row][Col] = MAX (Dp[Row - 1][Col], Dp[Row][Col + 1]);
      }
    }
  }
//  PrintMatrix (Dp, Len);
  Result = Dp[Len - 1][0];
  for (Row = 0; Row < Len; Row++) {
    free (Dp[Row]);
  }
  free (Dp);

  return Result;
}
#endif

#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
//
// Given a string s, find the longest palindromic subsequence's length in s.
//
// A subsequence is a sequence that can be derived from another sequence by deleting
// some or no elements without changing the order of the remaining elements.
//
// Runtime: 40 ms
// Memory Usage: 71.8 MB
//
int longestPalindromeSubseq(char * s){
  int  Start;
  int  End;
  int  Len;
  int  **Dp;
  int  Result;

  //
  // Step by Step, using "axbdba" and result is 5 as example.
  // Step 1:
  //  a  x  b  d  b  a
  //  1  0  0  0  0  0
  //  0  1  0  0  0  0
  //  0  0  1  0  0  0
  //  0  0  0  1  0  0
  //  0  0  0  0  1  0
  //  0  0  0  0  0  1
  //
  // Step 2:
  //  a  x  b  d  b  a
  //  1  1  0  0  0  0
  //  0  1  0  0  0  0
  //  0  0  1  0  0  0
  //  0  0  0  1  0  0
  //  0  0  0  0  1  0
  //  0  0  0  0  0  1
  //
  // Step 3:
  //  a  x  b  d  b  a
  //  1  1  1  0  0  0
  //  0  1  1  0  0  0
  //  0  0  1  0  0  0
  //  0  0  0  1  0  0
  //  0  0  0  0  1  0
  //  0  0  0  0  0  1
  //
  // Step 4:
  //  a  x  b  d  b  a
  //  1  1  1  1  0  0
  //  0  1  1  1  0  0
  //  0  0  1  1  0  0
  //  0  0  0  1  0  0
  //  0  0  0  0  1  0
  //  0  0  0  0  0  1
  //
  // Step 5:
  //  a  x  b  d  b  a
  //  1  1  1  1  3  0
  //  0  1  1  1  3  0
  //  0  0  1  1  3  0
  //  0  0  0  1  1  0
  //  0  0  0  0  1  0
  //  0  0  0  0  0  1
  //
  // Step 6:
  //  a  x  b  d  b  a
  //  1  1  1  1  3  5
  //  0  1  1  1  3  3
  //  0  0  1  1  3  3
  //  0  0  0  1  1  1
  //  0  0  0  0  1  1
  //  0  0  0  0  0  1
  //

  Len = strlen (s);
  Dp = malloc (Len * sizeof (int *));
  for (Start = 0; Start < Len; Start++) {
    Dp[Start] = calloc (Len, sizeof (int));
    Dp[Start][Start] = 1;
  }
  for (End = 1; End < Len; End++) {
    for (Start = End - 1; Start >= 0; Start--) {
      if (s[Start] == s[End]) {
        Dp[Start][End] = Dp[Start + 1][End - 1] + 2;
      } else {
        Dp[Start][End] = MAX (Dp[Start][End - 1], Dp[Start + 1][End]);
      }
    }
  }
//  PrintMatrix (Dp, Len);
  Result = Dp[0][Len - 1];
  for (Start = 0; Start < Len; Start++) {
    free (Dp[Start]);
  }
  free (Dp);

  return Result;
}
//
// Example 1:
//
// Input: s = "bbbab"
// Output: 4
// Explanation: One possible longest palindromic subsequence is "bbbb".
// Example 2:
//
// Input: s = "cbbd"
// Output: 2
// Explanation: One possible longest palindromic subsequence is "bb".
//

void
main (
  void
  )
{
    printf ("longestPalindromeSubseq (\"axbdba\") is %d\n", longestPalindromeSubseq ("axbdba"));
  printf ("longestPalindromeSubseq (\"bbbab\") is %d\n", longestPalindromeSubseq ("bbbab"));
  printf ("longestPalindromeSubseq (\"cbbd\") is %d\n", longestPalindromeSubseq ("cbbd"));
}


