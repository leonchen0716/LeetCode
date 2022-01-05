#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))

#if 0
//
// Using backtracking method will cause "Time Limit Exceeded".
// Looks like we should use dynamic progrmaing method to provide
// this functionality.
// Need use to table to record the result.
// 1. PalDp Two-dimensional array table to record the palindrome result.
// 2. MinDp to result the minimum cut times.
//
int minCut(char * s){
  int  Min;
  int  Len;
  bool **PalDp;
  int  *MinDp;
  int  Index;
  int  IndexCol;

  if (s == NULL || s[0] == 0) {
    return 0;
  }
  Len = strlen (s);
  //
  // First table to store the palindrome record.
  //
  PalDp = (bool **)malloc (Len * sizeof (bool *));
  for (Index = 0; Index < Len; Index++) {
    PalDp[Index] = (bool *)malloc (Len * sizeof (bool));
    memset (PalDp[Index], 0, Len * sizeof (bool));
  }
  //
  // Second table to store the Minimum cut value.
  //
  MinDp = (int *)malloc (Len * sizeof (int));

  for (Index = Len - 1; Index >= 0; Index--) {
    MinDp[Index] = Len - Index - 1;
//    printf ("Init: Set MinDp[%d] to %d\n", Index, MinDp[Index]);
    for (int IndexCol = Index; IndexCol < Len; IndexCol++) {
      //
      // The condition to check if it is palindrome.
      // 1. The two characters are the same.
      // 2. The distance between these two character is smaller than 2. (ex "a" or "aa") or
      //    the less 1 is palindrome. (ex: c--aba--c, aba is palindrome (PalDp[Index + 1][IndexCol - 1]),
      //    and c == c (s[Index] == s[IndexCol])
      //
      if (s[Index] == s[IndexCol] && (IndexCol - Index <= 1 || PalDp[Index + 1][IndexCol - 1])) {
        PalDp[Index][IndexCol] = true;
        //
        // How to determine the minimum cut value.
        // 1. initial the minimum cut as len - 1 (assume no palindrome in the string)
        // 2. If we found a palindrome, the minimum cut can be the original one or
        //    Previous mincut  + 1 (ex: "abaxxxxx" init 7 as minimum cut, we found aba is palindrome,
        //    The minimum cut also could be the minCut of "xxxxx" + 1 (for "aba" )
        //
        MinDp[Index] = (IndexCol == Len - 1) ? 0 : MIN(MinDp[Index], MinDp[IndexCol + 1] + 1);

//        printf ("Set: IndexCol = %d, Set MinDp[%d] to %d\n", IndexCol, Index, MinDp[Index]);
      }
    }
  }
  return MinDp[0];
}
#endif

int minCut(char * s){
  int  Min;
  int  Len;
  bool **PalDp;
  int  *MinDp;
  int  Index;
  int  Start;
  int  End;

  if (s == NULL || s[0] == 0) {
    return 0;
  }
  Len = strlen (s);
  //
  // First table to store the palindrome record.
  //
  PalDp = (bool **)malloc (Len * sizeof (bool *));
  for (Index = 0; Index < Len; Index++) {
    PalDp[Index] = (bool *)malloc (Len * sizeof (bool));
    memset (PalDp[Index], 0, Len * sizeof (bool));
  }
  //
  // Second table to store the Minimum cut value.
  //
  MinDp = (int *)malloc (Len * sizeof (int));

  for (Start = Len - 1; Start >= 0; Start--) {
    MinDp[Start] = Len - Start - 1;
    for (End = Start; End < Len; End++) {
      //
      // The condition to check if it is palindrome.
      // 1. The two characters are the same.
      // 2. The distance between these two character is smaller than 2. (ex "a" or "aa") or
      //    the less 1 is palindrome. (ex: c--aba--c, aba is palindrome (PalDp[Index + 1][IndexCol - 1]),
      //    and c == c (s[Index] == s[IndexCol])
      //
      if (s[Start] == s[End] && (End - Start <= 1 || PalDp[Start + 1][End - 1])) {
        PalDp[Start][End] = true;
        //
        // How to determine the minimum cut value.
        // 1. initial the minimum cut as len - 1 (assume no palindrome in the string)
        // 2. If we found a palindrome, the minimum cut can be the original one or
        //    Previous mincut  + 1 (ex: "abaxxxxx" init 7 as minimum cut, we found aba is palindrome,
        //    The minimum cut also could be the minCut of "xxxxx" + 1 (for "aba" )
        //
        MinDp[Start] = (End == Len - 1) ? 0 : MIN(MinDp[Start], MinDp[End + 1] + 1);
      }
    }
  }
  return MinDp[0];
}

//
// sample code from leet code.
// find minimum cut from two sides to center.
// Need study more for this issue.
//
int minCut2(char * s) {
  int  n;
  int  *dp;
  int  Index;

  if (s == NULL || s[0] == 0) {
    return 0;
  }
  n = strlen (s);
  dp = (int *)malloc ((n + 1) * sizeof (int));
  for (Index = 0; Index < n + 1; Index++) {
    dp[Index] = 0x7FFFFFFF;
  }
  dp[0] = -1;
  for (int i = 0; i < n; ++i) {
      for (int len = 0; i - len >= 0 && i + len < n && s[i - len] == s[i + len]; ++len) {
          dp[i + len + 1] = MIN(dp[i + len + 1], 1 + dp[i - len]);
      }
      for (int len = 0; i - len >= 0 && i + len + 1 < n && s[i - len] == s[i + len + 1]; ++len) {
          dp[i + len + 2] = MIN(dp[i + len + 2], 1 + dp[i - len]);
      }
  }
  return dp[n];
}

void
main (
  void
  )
{
  printf ("The minCut(\"aab\") is %d\n", minCut("aab"));
  printf ("The minCut(\"a\") is %d\n", minCut("a"));
  printf ("The minCut(\"ab\") is %d\n", minCut("ab"));
  printf ("The minCut(\"aa\") is %d\n", minCut("aa"));
  printf ("The minCut(\"aaa\") is %d\n", minCut("aaa"));
    printf ("The minCut(\"aaacbaa\") is %d\n", minCut("aaacbaa"));
    printf ("The minCut2(\"aaacbaa\") is %d\n", minCut2("aaacbaa"));
}