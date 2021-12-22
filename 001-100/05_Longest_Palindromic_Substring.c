#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

#if 0
//
// Given a string s, return the longest palindromic substring in s.
//
// Runtime: 152 ms
// Memory Usage: 6.2 MB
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
#endif

int ExtendPalindrome (char *Str, int Len, int Left, int Right, int *Start) {
  int   Max;

  while (Left >= 0 && Right < Len && Str[Left] == Str[Right]) {
    Left--;
    Right++;
  }
  *Start = Left + 1;

  return Right - Left - 1;

}
//
// Given a string s, return the longest palindromic substring in s.
//
// Runtime: 16 ms
// Memory Usage: 6.2 MB
//
char * longestPalindrome(char * s){
  int  Index;
  int  MaxStart;
  int  MaxEnd;
  int  MaxLen;
  int  CurrenMaxLen;
  int  Start;
  int  End;
  int  Len;
  char *ReturnBuffer;

  Len = strlen (s);
  if (Len == 1) {
    return s;
  }
  MaxStart = 0;
  MaxEnd = 0;
  MaxLen = 0;
  for (Index = 0; Index < Len - 1; Index++) {
    CurrenMaxLen = ExtendPalindrome (s, Len, Index, Index, &Start);
//    printf ("Index is %d and CurrenMaxLen is %d\n", Index, CurrenMaxLen);
    if (MaxLen < CurrenMaxLen) {
      MaxLen   = CurrenMaxLen;
      MaxStart = Start;
    }
    CurrenMaxLen = ExtendPalindrome (s, Len, Index, Index + 1, &Start);
    if (MaxLen < CurrenMaxLen) {
      MaxLen   = CurrenMaxLen;
      MaxStart = Start;
    }
  }
//  printf ("Exit loop\n");
  ReturnBuffer = malloc (MaxLen + 1);
  memcpy (ReturnBuffer, &s[MaxStart], MaxLen);
  ReturnBuffer[MaxLen] = 0;
  return ReturnBuffer;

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
  printf ("The sring \"%s\"\n", longestPalindrome ("zzzzabccbaxxyx"));
  printf ("The sring \"%s\"\n", longestPalindrome ("zzzzabcdcbaxxyx"));
  return 0;
}