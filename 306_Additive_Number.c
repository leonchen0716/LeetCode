#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))

long long StringToLong (char *Str, int Len) {
  long long Result;
  int       Index;

  Result = 0;
  for (Index = 0; Index < Len; Index++) {
    Result = Result * 10 + Str[Index] - '0';
  }
  return Result;
}

bool CheckValue (char *Str, int Index1, int Index2, int SumIndex, int Len) {
  int       Len1;
  int       Len2;
  int       Remaining;
  int       SumLen;
  long long Num1;
  long long Num2;
  long long Sum;
  long long Result;

  Len1 = Index2   - Index1;
  Len2 = SumIndex - Index2;
  Remaining = Len - SumIndex;
  SumLen    = MAX (Len1, Len2);
  if (Remaining < SumLen) {
    return false;
  }
  if ((Str[Index1]   == '0' && Len1   != 1) ||
      (Str[Index2]   == '0' && Len2   != 1) ||
      (Str[SumIndex] == '0' && SumLen != 1)) {
    return false;
  }
  Num1 = StringToLong (Str + Index1, Len1);
  Num2 = StringToLong (Str + Index2, Len2);
  Sum  = StringToLong (Str + SumIndex, SumLen);
  if (Sum > Num1 + Num2) {
    return false;
  }
  if (Sum < Num1 + Num2) {
    if (Str[SumIndex] == '0' && SumLen == 1) {
      return false;
    }
    SumLen++;
    if (Remaining < SumLen) {
      return false;
    }
    Sum  = StringToLong (Str + SumIndex, SumLen);
    if (Sum != Num1 + Num2) {
      return false;
    }
  }
  if (SumIndex + SumLen == Len) {
    return true;
  }

  return CheckValue (Str, Index2, SumIndex, SumIndex + SumLen, Len);
}

bool isAdditiveNumber(char * num){
  int  Index1;
  int  Index2;
  int  Len;

  Len = strlen (num);
  if (Len < 3) {
    return false;
  }
  for (Index1 = 1; Index1 <= (Len - 1) / 2; Index1++) {
    for (Index2 = 1; Index2 <= (Len - 1) / 2; Index2++) {
       if (CheckValue (num, 0, Index1, Index1 + Index2, Len)) {
         return true;
       }
    }
  }
  return false;
}
//
// Additive number is a string whose digits can form additive sequence.
//
// A valid additive sequence should contain at least three numbers. Except for the first two numbers,
// each subsequent number in the sequence must be the sum of the preceding two.
//
// Given a string containing only digits '0'-'9', write a function to determine if it's an additive number.
//
// Note: Numbers in the additive sequence cannot have leading zeros, so sequence 1, 2, 03 or 1, 02, 3 is invalid.
//
// Input: "112358"
// Output: true
// Explanation: The digits can form an additive sequence: 1, 1, 2, 3, 5, 8.
//              1 + 1 = 2, 1 + 2 = 3, 2 + 3 = 5, 3 + 5 = 8
//
// Input: "199100199"
// Output: true
// Explanation: The additive sequence is: 1, 99, 100, 199.
//              1 + 99 = 100, 99 + 100 = 199
//
// Runtime: 0 ms
// Memory Usage: 5.6 MB
//
int
main (
  void
  )
{

  printf ("Is it a additive number? %d\n", isAdditiveNumber ("112358"));
  printf ("Is it a additive number? %d\n", isAdditiveNumber ("199100199"));
  printf ("Is it a additive number? %d\n", isAdditiveNumber ("124"));
  printf ("Is it a additive number? %d\n", isAdditiveNumber ("123"));
  printf ("Is it a additive number? %d\n", isAdditiveNumber ("1203"));
  printf ("Is it a additive number? %d\n", isAdditiveNumber ("101"));
}



