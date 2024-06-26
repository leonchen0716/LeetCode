#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

#if 1
bool isPalindrome(char * s, int Len){
  int   Index;

  for (Index = 0; Index < Len / 2; Index++) {
    if (s[Index] != s[Len - Index - 1]) {
      return false;
    }
  }
  return true;
}

//
// You are given a string s. You can convert s to a palindrome by adding
// characters in front of it.
//
// Return the shortest palindrome you can find by performing this transformation.
//
// Input: s = "aacecaaa"
// Output: "aaacecaaa"
//
// Input: s = "abcd"
// Output: "dcbabcd"
//
// Runtime: 830 ms
// Memory Usage: 6.4 MB
//

char * shortestPalindrome(char * s){
  int   Len;
  char  *ReturnStr;
  int   Index;
  int   NeedAdd;

  //
  // The idea is find the longest Palindrome from first characer.
  // Once, we found it, we can revert the remaing part and add them to
  // the start of string.
  //
  Len = strlen (s);
  for (Index = Len ; Index > 1; Index--) {
    if (isPalindrome (s, Index)) {
      break;
    }
  }

  NeedAdd = Len - Index;
  ReturnStr = malloc (Len + NeedAdd + 1);
  for (Index = 0 ; Index < NeedAdd; Index++) {
    ReturnStr[Index] = s[Len - Index - 1];
  }
  strcpy (&ReturnStr[Index], s);
  return ReturnStr;
}
#endif
#if 0
bool isPalindrome(char * s, int Len){
  int   Index;

  for (Index = 0; Index < Len / 2; Index++) {
    if (s[Index] != s[Len - Index - 1]) {
      return false;
    }
  }
  return true;
}

//
// You are given a string s. You can convert s to a palindrome by adding
// characters in front of it.
//
// Return the shortest palindrome you can find by performing this transformation.
//
// Input: s = "aacecaaa"
// Output: "aaacecaaa"
//
// Input: s = "abcd"
// Output: "dcbabcd"
//
// Runtime: 830 ms
// Memory Usage: 6.4 MB
//

char * shortestPalindrome(char * s){
  int   Len;
  char  *ReturnStr;
  int   Index;
  int   Index2;

  //
  // Time Limit Exceeded.
  // This algorithm is worse than original one.
  // keep this solution to remind myself.
  //
  Len = strlen (s);
  if (isPalindrome (s, Len)) {
    return s;
  }
  ReturnStr = malloc (Len * 2 + 1);
  strcpy (ReturnStr + Len, s);
  for (Index = Len - 1; Index >= 0; Index--) {
    for (Index2 = 0; Index2 < Len - Index; Index2++) {
      ReturnStr[Index + Index2] = ReturnStr[2 * Len - Index2 - 1];
    }
    if (isPalindrome (ReturnStr + Index, Len + Len - Index)) {
      return ReturnStr + Index;
    }
  }
  return ReturnStr;

}
#endif
int
main (
  void
  )
{



  printf ("The shorted palindrome is %s\n", shortestPalindrome ("aacecaaa"));
  printf ("The shorted palindrome is %s\n", shortestPalindrome ("abcd"));
  //
  // Expected result is "dcabbacd"
  //
  printf ("The shorted palindrome is %s\n", shortestPalindrome ("abbacd"));
}