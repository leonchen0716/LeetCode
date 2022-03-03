#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))

int StrangePrinterHelper (char* Str, int Left, int Right, int Same, int ***Dp) {
  int LeftOrg;
  int SameOrg;
  int Result;
  int Select;

  if (Left > Right) {
    return 0;
  }
  if (Dp[Left][Right][Same] != 0) {
    return Dp[Left][Right][Same];
  }
  LeftOrg  = Left;
  SameOrg  = Same;
  for ( ; Left + 1 <= Right && Str[Left] == Str[Left + 1]; Left++, Same++);
  Result = StrangePrinterHelper (Str, Left + 1, Right, 0, Dp) + 1;
  for (Select = Left + 1; Select <= Right; Select++) {
    if (Str[Left] == Str[Select]) {
      Result = MIN (Result, StrangePrinterHelper (Str, Left + 1, Select - 1, 0, Dp) + StrangePrinterHelper (Str, Select, Right, Same + 1, Dp));
    }
  }
  Dp[LeftOrg][Right][SameOrg] = Result;
  return Result;
}

//
// There is a strange printer with the following two special properties:
//
// The printer can only print a sequence of the same character each time.
// At each turn, the printer can print new characters starting from and ending
// at any place and will cover the original existing characters.
// Given a string s, return the minimum number of turns the printer needed to print it.
//
int strangePrinter(char * s){
  //
  // The solution is similar with  546. Remove Boxes so modify the solution to resolve this problem.
  // the solution 546 is refered to https://discuss.leetcode.com/topic/84687/java-top-down-and-bottom-up-dp-solutions
  //
  int  ***Dp;
  int  Row;
  int  Col;
  int  Result;
  int  Len;

  Len = strlen (s);
  Dp = malloc (Len * sizeof (int **));
  for (Row = 0; Row < Len; Row++) {
    Dp[Row]  = malloc (Len * sizeof (int *));
  }
  for (Row = 0; Row < Len; Row++) {
    for (Col = 0; Col < Len; Col++) {
      Dp[Row][Col] = calloc (Len, sizeof (int));
    }
  }

  Result = StrangePrinterHelper (s, 0, Len - 1, 0, Dp);

  for (Row = 0; Row < Len; Row++) {
    for (Col = 0; Col < Len; Col++) {
      free (Dp[Row][Col]);
    }
  }
  for (Row = 0; Row < Len; Row++) {
    free (Dp[Row]);
  }
  free (Dp);
  return Result;

}
//
// Example 1:
//
// Input: s = "aaabbb"
// Output: 2
// Explanation: Print "aaa" first and then print "bbb".
// Example 2:
//
// Input: s = "aba"
// Output: 2
// Explanation: Print "aaa" first and then print "b" from the second place of the string, which will cover the existing character 'a'.
//
void
main (
  void
  )
{
  printf ("The strangePrinter is %d\n", strangePrinter ("aaabbb"));
  printf ("The strangePrinter is %d\n", strangePrinter ("aba"));
  printf ("The strangePrinter is %d\n", strangePrinter ("aaabab"));

}
