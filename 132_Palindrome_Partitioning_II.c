#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))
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
    for (int IndexCol = Index; IndexCol < Len; IndexCol++) {
      if (s[Index] == s[IndexCol] && (IndexCol - Index <= 1 || PalDp[Index + 1][IndexCol - 1])) {
        PalDp[Index][IndexCol] = true;
        MinDp[Index] = (IndexCol == Len - 1) ? 0 : MIN(MinDp[Index], MinDp[IndexCol + 1] + 1);
      }
    }
  }
  return MinDp[0];
}

void
main (
  void
  )
{
  printf ("The minCut(\"aab\") is %d\n", minCut("aab"));
  printf ("The minCut(\"a\") is %d\n", minCut("a"));
  printf ("The minCut(\"ab\") is %d\n", minCut("ab"));
}