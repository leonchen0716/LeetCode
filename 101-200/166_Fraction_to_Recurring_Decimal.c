#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

int  Record[10000];
char String[10000];

#define SWAP(x, y) \
    int tmp = x;\
    x = y;\
    y = tmp;


int FindRemainder (int Count) {
  int Index;
  int Remainder;

  if (Count < 2) {
    return -1;
  }
  Remainder = Record[Count - 1];

  for (Index = 0; Index < Count - 1; Index++) {
    if (Record[Index] == Remainder) {
      return Index;
    }
  }
  return -1;
}
//
// Given two integers representing the numerator and denominator of a fraction, return the fraction in string format.
//
// If the fractional part is repeating, enclose the repeating part in parentheses.
//
// If multiple answers are possible, return any of them.
//
// It is guaranteed that the length of the answer string is less than 104 for all the given inputs.
//
// Input: numerator = 1, denominator = 2
// Output: "0.5"
//
// Input: numerator = 2, denominator = 1
// Output: "2"
//
// Input: numerator = 2, denominator = 3
// Output: "0.(6)"
//
// Input: numerator = 4, denominator = 333
// Output: "0.(012)"
//
// Input: numerator = 1, denominator = 5
// Output: "0.2"
//
// Runtime: 0 ms
//
char * fractionToDecimal(int numerator, int denominator){
  int         Count;
  long long   Divisor;
  long long   Dividend;
  long long   Result;
  long long   Remainder;
  int         Index;
  int         StrCount;
  int         DecimalIndex;
  int         FoundIndex;
  int         CycleCount;
  int         CycleIndex;
  int         StartIndex;


  //
  // Convert Fraction to Decimal.
  // If the fractional part is repeating, enclose the repeating part in parentheses.
  // Ex: 2/3 will display 0.(6) and 3/2 will display 1.5.
  //
  StrCount     = 0;
  Count        = 0;
  Divisor  = numerator;
  Dividend = denominator;

  StartIndex = 0;
  if (Divisor > 0 && Dividend < 0 || Divisor < 0 && Dividend > 0) {
    String[StrCount++] = '-';
    StartIndex = 1;
  }
  if (Divisor < 0) {
     Divisor = -Divisor;
  }
  if (Dividend < 0) {
     Dividend = -Dividend;
  }
  Result = Divisor / Dividend;
  if (Result != 0) {
    while (Result != 0) {
      Remainder = Result % 10;
      String[StrCount++] = (char)(Remainder + '0');
      Result /= 10;
    }
    //
    // reverse the string to correct the answer in string.
    //
    for (Index = StartIndex; Index < (StrCount + StartIndex) / 2; Index ++) {
      SWAP (String[Index], String[StrCount - Index - 1 + StartIndex]);
    }
  } else {
    String[StrCount++] = '0';
  }

  Remainder = Divisor % Dividend;
  if (Remainder == 0) {
    String[StrCount] = 0;

    return String;
  }

  String[StrCount++] = '.';
  DecimalIndex = StrCount;
  FoundIndex = -1;
  while (Remainder != 0){
    Record[Count++] = Remainder;
    FoundIndex = FindRemainder (Count);
    if (FoundIndex != -1) {
      break;
    }
    Divisor = Remainder * 10;
    Result = Divisor / Dividend;
    String[StrCount++] = (char)(Result + '0');
    Remainder = Divisor % Dividend;
  }
  //
  // If remainder is not 0, the fractional part is repeating so using parentheses
  // to enclose the repeating part. ex: 23.345454545.... -> 23.3(45)
  // flow to upate value in string. 23.345 -> 23.345x) -> 23.3455) -> 23.3445) -> 23.3(45)
  //
  if (Remainder != 0) {
    CycleCount = Count - FoundIndex - 1;
    CycleIndex = DecimalIndex + FoundIndex;
    String[StrCount + 1] = ')';
    String[StrCount + 2] = 0;
    for (Index = StrCount - 1; Index >= CycleIndex; Index--) {
      String[Index + 1] = String[Index];
    }
    String[CycleIndex] = '(';
  } else {
    String[StrCount] = 0;
  }

  //
  // ===========Strt Test code===========
  //
//  for (Index = 0; Index < Count; Index++) {
//    if (Index % 8 == 0) {
//      printf ("\n");
//    }
//    printf ("%3d   ", Record[Index]);
//  }
//  printf ("\nThe CycleCount is %d\n", CycleCount);
//  printf ("\nThe string is \"%s\"\n", String);
//  printf ("The INT_MIN is %d\n", INT_MIN);
  return String;
}

void
main (
  void
  )
{
  printf ("100/87 is %s\n", fractionToDecimal (100, 87));
  printf ("INT_MIN/1 is %s\n", fractionToDecimal (INT_MIN, 1));
  printf ("500/10 is %s\n", fractionToDecimal (500, 10));
  printf ("3/2 is %s\n", fractionToDecimal (3, 2));
  printf ("2/3 is %s\n", fractionToDecimal (2, 3));
  printf ("-3/2 is %s\n", fractionToDecimal (-3, 2));
  printf ("-2/3 is %s\n", fractionToDecimal (-2, 3));
}
