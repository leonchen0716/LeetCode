#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

bool IsPalindrome (char *Str, int Start, int End) {

  while (Start < End) {
    if (Str[Start++] != Str[End--]) {
      return false;
    }
  }
  return true;
}
//
// Given a string s, return true if the s can be palindrome after deleting
// at most one character from it.
//
// Runtime: 24 ms
// Memory Usage: 9 MB
//
bool validPalindrome(char * s){
  int  Len;
  int  Start;
  int  End;

  Len = strlen (s);
  Start = 0;
  End = Len - 1;
  while (Start < End) {
   if (s[Start] != s[End]) {
     return IsPalindrome (s, Start + 1, End) || IsPalindrome (s, Start, End - 1);
   }
   Start++;
   End--;
  }
  return true;
}
//
// Example 1:
//
// Input: s = "aba"
// Output: true
// Example 2:
//
// Input: s = "abca"
// Output: true
// Explanation: You could delete the character 'c'.
// Example 3:
//
// Input: s = "abc"
// Output: false
//
void
main (
  void
  )
{
  printf ("validPalindrome ? %s\n",  validPalindrome ("aba") ? "True" : "False");
  printf ("validPalindrome ? %s\n",  validPalindrome ("abca") ? "True" : "False");
  printf ("validPalindrome ? %s\n",  validPalindrome ("abc") ? "True" : "False");
}
