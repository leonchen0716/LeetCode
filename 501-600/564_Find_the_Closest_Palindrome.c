#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

long long StrToValue (char *Str) {
   long long Result;

   Result = 0;

   while (*Str != 0) {
     Result = Result * 10 + *Str - '0';
     Str++;
   }
   return Result;

}

long long MyAbs (long long Value) {
  if (Value < 0) {
    return -Value;
  }
  return Value;
}

//
// Given a string n representing an integer, return the closest integer
// (not including itself), which is a palindrome. If there is a tie,
// return the smaller one.
//
// The closest is defined as the absolute difference minimized between two integers.
//
char * nearestPalindromic(char * n){

  //
  // list all of 5 candidates and choose the result from them.
  // ex: 1234567
  // candidates: 1233321, 1234321, 1235321, 10000001, 999999
  // ex: 123456
  // candidates: 122221 123321 124421, 99999, 1000001
  //
  char  *Result;
  char  **Candidates;
  int   Len;
  int   Index;
  int   Count;
  int   Start;
  int   End;
  int   Select;
  long long Value;
  long long CurrentValue;
  long long ResultValue;

  Len = strlen (n);
  Result = calloc (Len + 2, sizeof (char));
  if (Len == 1) {
    if (n[0] < '9') {
      Result[0] = n[0] - 1;
    } else {
     Result[0] = '8';
    }
    return Result;
  }

  Value = StrToValue (n);

  Candidates = malloc (5 * sizeof (char*));
  for (Index = 0; Index < 5; Index++) {
    Candidates[Index] = calloc (Len + 2, sizeof (char));
  }
  Count = 0;
  for (Index = 0; Index < Len - 1; Index++) {
    Candidates[Count][Index] = '9';
  }

  Count++;
  Candidates[Count][0] = '1';
  for (Index = 1; Index < Len; Index++) {
    Candidates[Count][Index] = '0';
  }
  Candidates[Count][Len] = '1';

  Count++;
  memcpy (Candidates[Count], n, (Len + 1) / 2);
  Start = 0;
  End = Len - 1;
  while (Start < End) {
    Candidates[Count][End--] = Candidates[Count][Start++];
  }
  Count++;

  if (Candidates[2][Start] != '0') {
    memcpy (Candidates[Count], Candidates[2], Len) ;
    Candidates[Count][Start]--;
    if (Len % 2 == 0) {
      Candidates[Count][Start - 1]--;
    }
    Count++;
  }
  if (Candidates[2][Start] != '9') {
    memcpy (Candidates[Count], Candidates[2], Len) ;
    Candidates[Count][Start]++;
    if (Len % 2 == 0) {
      Candidates[Count][Start - 1]++;
    }
    Count++;
  }
  ResultValue = 0x7FFFFFFFFFFFFFFF;
  for (Index = 0; Index < Count; Index++) {
     CurrentValue = StrToValue (Candidates[Index]);
//     printf ("CurrentValue is %lld\n", CurrentValue);
//     printf ("MyAbs (CurrentValue - Value) %lld\n", MyAbs (CurrentValue - Value));
     if (CurrentValue != Value && (MyAbs (CurrentValue - Value) <  MyAbs (ResultValue - Value) ||
        (MyAbs (CurrentValue - Value) ==  MyAbs (ResultValue - Value) && CurrentValue < Value))) {
       ResultValue = CurrentValue;
       Select = Index;
     }
  }
  strcpy (Result, Candidates[Select]);


  for (Index = 0; Index < 5; Index++) {
    free (Candidates[Index]);
  }
  free (Candidates);
  return Result;

}
//
// Example 1:
//
// Input: n = "123"
// Output: "121"
// Example 2:
//
// Input: n = "1"
// Output: "0"
// Explanation: 0 and 2 are the closest palindromes but we return the smallest which is 0.
//
void
main (
  void
  )
{
  printf ("nearestPalindromic is %s\n", nearestPalindromic ("123"));
  printf ("nearestPalindromic is %s\n", nearestPalindromic ("1"));
  printf ("nearestPalindromic is %s\n", nearestPalindromic ("1234567"));
  printf ("nearestPalindromic is %s\n", nearestPalindromic ("99999"));
  printf ("nearestPalindromic is %s\n", nearestPalindromic ("10001"));
  printf ("nearestPalindromic is %s\n", nearestPalindromic ("11011"));
}