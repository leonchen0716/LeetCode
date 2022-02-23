#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

int GetPalindromic (char *s, int Mid, int End) {
  int Count;
  int Left;
  int Right;

  //
  // Get odd numbers palindrome first
  //
  Count = 1;
  for (Left = Mid - 1, Right = Mid + 1;
       Left >= 0 && Right <= End && s[Left] == s[Right];
       Left--, Right++) {
    Count++;
  }
  //
  // And then Get even numbers palindrome first
  //
  for (Left = Mid - 1, Right = Mid;
       Left >= 0 && Right <= End && s[Left] == s[Right];
       Left--, Right++) {
    Count++;
  }

  return Count;
}

//
// Given a string s, return the number of palindromic substrings in it.
//
// A string is a palindrome when it reads the same backward as forward.
//
// A substring is a contiguous sequence of characters within the string.
//
// Runtime: 4 ms
// Memory Usage: 5.5 MB
//
int countSubstrings(char * s){
  int  Len;
  int  Index;
  int  Count;

  Len = strlen (s);
  Count = 0;
  for (Index = 0; Index < Len; Index++) {
    Count += GetPalindromic (s, Index, Len - 1);
  }
  return Count;

}
//
// Example 1:
//
// Input: s = "abc"
// Output: 3
// Explanation: Three palindromic strings: "a", "b", "c".
// Example 2:
//
// Input: s = "aaa"
// Output: 6
// Explanation: Six palindromic strings: "a", "a", "a", "aa", "aa", "aaa".
//
void
main (
  void
  )
{
  printf ("The count of palindrome is %d\n", countSubstrings ("abc"));
  printf ("The count of palindrome is %d\n", countSubstrings ("aaa"));
}

