#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

//
//Given a string s, return the longest palindromic substring in s.
//
char * longestPalindrome(char * s){
  int     Length;
  char    *NewString;
  int     StartIndex;
  int     EndIndex;
  int     CurrentLength;
  int     Index;


  Length = strlen (s);
  if (Length == 0 || Length == 1) {
    NewString = (char *) malloc (Length + 1);
    memcpy (NewString, s, Length + 1);
    return NewString;
  }

  for (CurrentLength = Length; CurrentLength > 1; CurrentLength--) {
    for (Index = 0; Index <= Length - CurrentLength; Index++) {
       for (StartIndex = Index, EndIndex = Index + CurrentLength - 1;
            StartIndex < EndIndex;
            StartIndex++, EndIndex--) {
         if (s[StartIndex] != s[EndIndex]) {
           break;
         }
       }
       if (StartIndex >= EndIndex) {
         NewString = (char *) malloc (CurrentLength + 1);
         memcpy (NewString, s + Index, CurrentLength);
         NewString[CurrentLength] = 0;
         return NewString;
       }
    }
  }
  NewString = (char *) malloc (2);
  memcpy (NewString, s, 1);
  NewString[1] = 0;

  return NewString;
}

//
// Example 1:
//
// Input: s = "babad"
// Output: "bab"
// Explanation: "aba" is also a valid answer.
// Example 2:
//
// Input: s = "cbbd"
// Output: "bb"
//
int
main (
  void
  )
{

  char *s1 = "babad";
  char *s2 = "cbbd";
  char *s3 = "a";
  char *s4 = "ac";


  printf ("The sring \"%s\"\n", longestPalindrome (s1));
  printf ("The sring \"%s\"\n", longestPalindrome (s2));
  printf ("The sring \"%s\"\n", longestPalindrome (s3));
  printf ("The sring \"%s\"\n", longestPalindrome (s4));
  return 0;
}