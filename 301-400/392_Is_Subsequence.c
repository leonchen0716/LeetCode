#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "uthash.h"

//
// Given two strings s and t, return true if s is a subsequence of t,
//   or false otherwise.
//
// A subsequence of a string is a new string that is formed from the
// original string by deleting some (can be none) of the characters without
// disturbing the relative positions of the remaining characters.
// (i.e., "ace" is a subsequence of "abcde" while "aec" is not).
//
// Runtime: 0 ms
// Memory Usage: 5.8 MB
//
bool isSubsequence(char * s, char * t){
  while (*s != 0) {
    while (*t != *s && *t != 0) {
      t++;
    }
    if (*t == 0) {
      return false;
    }
    t++;
    s++;
  }
  return true;
}
//
// Example 1:
//
// Input: s = "abc", t = "ahbgdc"
// Output: true
// Example 2:
//
// Input: s = "axc", t = "ahbgdc"
// Output: false
//
void
main (
  void
  )
{
  printf ("isSubsequence ? %d\n", isSubsequence ("abc", "ahbgdc"));
  printf ("isSubsequence ? %d\n", isSubsequence ("axc", "ahbgdc"));
}