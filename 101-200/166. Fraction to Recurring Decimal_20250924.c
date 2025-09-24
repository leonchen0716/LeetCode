#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

PrintTwoDimensionalArray (int ** matrix, int matrixSize, int matrixColSize) {

  int Row;
  int Col;

  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixColSize; Col++) {
       printf ("  %3d", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");

}

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

long long Record[10000];
char Str[10001];

//
// Given two integers representing the numerator and denominator of a fraction, return the fraction in string format.
//
// If the fractional part is repeating, enclose the repeating part in parentheses.
//
// If multiple answers are possible, return any of them.
//
// It is guaranteed that the length of the answer string is less than 104 for all the given inputs.
//
// Constraints:
//
// -2^31 <= numerator, denominator <= 2^31 - 1
// denominator != 0
//
// Runtime 0 ms     Beats 100.00%
// Memory  7.77 MB  Beats 100.00%
//
char* fractionToDecimal(int numerator, int denominator) {
  long long Num;
  long long Deno;
  int       Index;
  int       Cnt;
  long long Value;
  int       Offset;


  Index = 0;
  if (numerator > 0 && denominator < 0 || numerator < 0 && denominator > 0) {
    Str[Index++] = '-';
  }
  Num  = numerator;
  Deno = denominator;
  if (Num < 0) {
    Num = -Num;
  }
  if (Deno < 0) {
    Deno = -Deno;
  }
  Index += sprintf (&Str[Index], "%lld",  Num / Deno);

  Num %= Deno;
  if (Num == 0) {
    Str[Index] = 0;
    return Str;
  }
  Str[Index++]  = '.';
  Cnt = 0;
  while (Num != 0) {
    Value = Num % Deno;
    for (Offset = 0; Offset < Cnt; Offset++) {
      if (Value == Record[Offset]) {
        //
        // ex: 0.012012012...
        // it will be 0.012 to 0.(012)
        // Cnt is 3, offset is 0.
        // 0.012x) -> 0.0122)-> 0.0112) -> 0.0012) -> 0.(012)
        //
        Str[Index + 1] = ')';
        Str[Index + 2] = 0;
        Cnt -= Offset;
        for (int i = 0; i < Cnt; i++) {
          Str[Index - i] = Str[Index - i - 1];
        }
        Str[Index - Cnt] = '(';
        return Str;
      }
    }
    Record[Cnt++] = Value;
    Num *= 10;
    Str[Index++] = (char)(Num / Deno + '0');
    Num %= Deno;
  }
  Str[Index] = 0;

  return Str;
}

int
main (
  void
  )
{
  char  *Result;
  //
  //Example 1:
  //
  //Input: numerator = 1, denominator = 2
  //Output: "0.5"
  //Example 2:
  //
  //Input: numerator = 2, denominator = 1
  //Output: "2"
  //Example 3:
  //
  //Input: numerator = 4, denominator = 333
  //Output: "0.(012)"
  //
  printf ("\n\n");
  Result = fractionToDecimal (1, 2);
//  printf ("The Result is %s\n", Result);
  if (strcmp ("0.5", Result) == 0) {
    printf ("The test reuslt is passed and the value is %s\n", Result);
  } else {
    printf ("The test reuslt is failed, The expected result is %s but the value is %s\n", "0.5", Result);
  }

  Result = fractionToDecimal (2, 1);
//  printf ("The Result is %s\n", Result);
  if (strcmp ("2", Result) == 0) {
    printf ("The test reuslt is passed and the value is %s\n", Result);
  } else {
    printf ("The test reuslt is failed, The expected result is %s but the value is %s\n", "2", Result);
  }

  Result = fractionToDecimal (4, 333);
//  printf ("The Result is %s\n", Result);
  if (strcmp ("0.(012)", Result) == 0) {
    printf ("The test reuslt is passed and the value is %s\n", Result);
  } else {
    printf ("The test reuslt is failed, The expected result is %s but the value is %s\n", "0.(012)", Result);
  }

  Result = fractionToDecimal (1, 333);
//  printf ("The Result is %s\n", Result);
  if (strcmp ("0.(003)", Result) == 0) {
    printf ("The test reuslt is passed and the value is %s\n", Result);
  } else {
    printf ("The test reuslt is failed, The expected result is %s but the value is %s\n", "0.(003)", Result);
  }

  Result = fractionToDecimal (1, 6);
  printf ("The Result is %s\n", Result);
  if (strcmp ("0.1(6)", Result) == 0) {
    printf ("The test reuslt is passed and the value is %s\n", Result);
  } else {
    printf ("The test reuslt is failed, The expected result is %s but the value is %s\n", "0.1(6)", Result);
  }

  Result = fractionToDecimal (2, 3);
  printf ("The Result is %s\n", Result);

  Result = fractionToDecimal (0, -5);
  printf ("The Result is %s\n", Result);

  return 0;
}