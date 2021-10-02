#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

bool isPalindrome(char * s, int Len){
  int   Index;

  for (Index = 0; Index < Len / 2; Index++) {
    if (s[Index] != s[Len - Index - 1]) {
      return false;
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

int
main (
  void
  )
{



  printf ("The shorted palindrome is %s\n", shortestPalindrome ("aacecaaa"));
  printf ("The shorted palindrome is %s\n", shortestPalindrome ("abcd"));
}