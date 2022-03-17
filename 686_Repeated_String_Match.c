#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

bool CompareMem (char *S1, char *S2, int Size) {
  int Index;

  for (Index = 0; Index < Size; Index++) {
    if (S1[Index] != S2[Index]) {
      return false;
    }
  }
  return true;
}

//
//Given two strings a and b, return the minimum number of times you should repeat string a so that string b is a
// substring of it. If it is impossible for b to be a substring of a after repeating it, return -1.
//
//Notice: string "abc" repeated 0 times is "", repeated 1 time is "abc" and repeated 2 times is "abcabc".
//
int repeatedStringMatch(char * a, char * b){
  int   MaxCount;
  int   LenA;
  int   LenB;
  char  *AStrs;
  int   Index;
  int   Count;
  int   Offset;
  int   Remain;

  LenA = strlen (a);
  LenB = strlen (b);

  MaxCount = LenB / LenA + 2;
  AStrs = malloc (LenA * MaxCount + 1);
  Offset = 0;
  for (Count = 0; Count < MaxCount; Count++) {
    for (Index = 0; Index < LenA; Index++) {
      AStrs[Offset++] = a[Index];
    }
  }
  AStrs[Offset] = 0;

  for (Index = 0; Index < LenA; Index++) {
    if (CompareMem (&AStrs[Index], b, LenB)) {
      Remain = LenB - LenA + Index;
      //
      // Need add code the handle the case if LenB < LenA
      // ex: a is "aa" and b is "a"
      //
      if (Remain > 0) {
        Count = 1 + (Remain / LenA) + (Remain % LenA ? 1 : 0);
      } else {
        Count = 1;
      }
      free (AStrs);
      return Count;
    }
  }
  free (AStrs);
  return -1;
}
//
// Example 1:
//
// Input: a = "abcd", b = "cdabcdab"
// Output: 3
// Explanation: We return 3 because by repeating a three times "abcdabcdabcd", b is a substring of it.
// Example 2:
//
// Input: a = "a", b = "aa"
// Output: 2
//
void
main (
  void
  )
{
  printf ("repeatedStringMatch is %d\n", repeatedStringMatch ("abcd", "cdabcdab"));
  printf ("repeatedStringMatch is %d\n", repeatedStringMatch ("a", "aa"));
  printf ("repeatedStringMatch is %d\n", repeatedStringMatch ("aaa", "cdabcdab"));
  printf ("repeatedStringMatch is %d\n", repeatedStringMatch ("aa", "a"));
}
