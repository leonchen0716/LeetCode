#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "uthash.h"
//
// Given a string s, check if it can be constructed by taking a substring of it
// and appending multiple copies of the substring together.
//
// Runtime: 4 ms
// Memory Usage: 6.4 MB
//
bool repeatedSubstringPattern(char * s){
  int  TotalLen;
  int  Len;
  int  TotalCount;
  int  Count;

  TotalLen = strlen (s);
  for (Len = TotalLen / 2; Len > 0; Len--) {
    if (TotalLen % Len != 0) {
      continue;
    }
    TotalCount = TotalLen / Len;
    for (Count = 1; Count < TotalCount; Count++) {
      if (strncmp (s, &s[Count * Len], Len)) {
        break;
      }
    }
    if (Count == TotalCount) {
      return true;
    }
  }
  return false;
}
//
// Example 1:
//
// Input: s = "abab"
// Output: true
// Explanation: It is the substring "ab" twice.
// Example 2:
//
// Input: s = "aba"
// Output: false
// Example 3:
//
// Input: s = "abcabcabcabc"
// Output: true
// Explanation: It is the substring "abc" four times or the substring "abcabc" twice.
//
void
main (
  void
  )
{


  printf ("repeatedSubstringPattern is %d\n", repeatedSubstringPattern ("abab"));
  printf ("repeatedSubstringPattern is %d\n", repeatedSubstringPattern ("aba"));
  printf ("repeatedSubstringPattern is %d\n", repeatedSubstringPattern ("abcabcabcabc"));
  printf ("repeatedSubstringPattern is %d\n", repeatedSubstringPattern ("abcabcabcabcabc"));
  printf ("repeatedSubstringPattern is %d\n", repeatedSubstringPattern ("a"));
  printf ("repeatedSubstringPattern is %d\n", repeatedSubstringPattern ("aa"));

}
