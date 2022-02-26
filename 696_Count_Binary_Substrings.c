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
//
// Give a binary string s, return the number of non-empty substrings
// that have the same number of 0's and 1's, and all the 0's and all
// the 1's in these substrings are grouped consecutively.
//
// Substrings that occur multiple times are counted the number of times they occur.
//
// Runtime: 12 ms
// Memory Usage: 6.6 MB
//
int countBinarySubstrings(char * s){
  //
  // 001110010011 is
  // 00111 <- 2
  // 11100 <- 2
  // 001   <- 1
  // 100   <- 1
  // 0011  <- 2
  // so result is 8
  //
  int  Pre;
  int  Cur;
  int  Result;
  int  Index;

  Pre = 0;
  Cur = 1;
  Result = 0;
  for (Index = 1; s[Index] != 0; Index++) {
    if (s[Index] == s[Index - 1]) {
      Cur++;
    } else {
      Result += MIN (Pre, Cur);
      Pre = Cur;
      Cur = 1;
    }
  }
  Result += MIN (Pre, Cur);
  return Result;
}
//
// Example 1:
//
// Input: s = "00110011"
// Output: 6
// Explanation: There are 6 substrings that have equal number of consecutive 1's and 0's: "0011", "01", "1100", "10", "0011", and "01".
// Notice that some of these substrings repeat and are counted the number of times they occur.
// Also, "00110011" is not a valid substring because all the 0's (and 1's) are not grouped together.
//
// Example 2:
//
// Input: s = "10101"
// Output: 4
// Explanation: There are 4 substrings: "10", "01", "10", "01" that have equal number of consecutive 1's and 0's.
//
void
main (
  void
  )
{
  printf ("countBinarySubstrings is %d\n", countBinarySubstrings ("00110011"));
  printf ("countBinarySubstrings is %d\n", countBinarySubstrings ("10101"));
  printf ("countBinarySubstrings is %d\n", countBinarySubstrings ("001110010011"));
}

