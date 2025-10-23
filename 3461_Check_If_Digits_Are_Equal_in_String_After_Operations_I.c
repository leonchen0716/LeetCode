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

void
PrintlldArray (long long  *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3lld", matrix[Row]);
  }
  printf ("\n");
}


//#define SWAP(a, b) {char *TEmpSTR; TEmpSTR = a; a = b; b = TEmpSTR;}
//
//
// You are given a string s consisting of digits. Perform the following operation repeatedly until the string has exactly two digits:
//
// For each pair of consecutive digits in s, starting from the first digit, calculate a new digit as the sum of the two digits modulo 10.
// Replace s with the sequence of newly calculated digits, maintaining the order in which they are computed.
// Return true if the final two digits in s are the same; otherwise, return false.
//
// Constraints:
//
// 3 <= s.length <= 100
// s consists of only digits.
//
// Runtime  3    ms  Beats  29.55%
// Memory   7.80 MB  Beats  93.18%
//
bool hasSameDigits(char* s) {
  int   i;

  while (s[2] != 0) {
    for (i = 0; s[i + 1] != 0; i++) {
      s[i] = s[i] + s[i + 1] - '0' <= '9' ? s[i] + s[i + 1] - '0' : s[i] + s[i + 1] - '0' - 10;
    }
    s[i] = 0;
  }

  return s[0] == s[1];

}


int
main (
  void
  )
{
  bool    Result;
  char    *s1 = "3902";
  char    *s2 = "34789";
  //
  // Example 1:
  //
  // Input: s = "3902"
  //
  // Output: true
  //
  // Explanation:
  //
  // Initially, s = "3902"
  // First operation:
  // (s[0] + s[1]) % 10 = (3 + 9) % 10 = 2
  // (s[1] + s[2]) % 10 = (9 + 0) % 10 = 9
  // (s[2] + s[3]) % 10 = (0 + 2) % 10 = 2
  // s becomes "292"
  // Second operation:
  // (s[0] + s[1]) % 10 = (2 + 9) % 10 = 1
  // (s[1] + s[2]) % 10 = (9 + 2) % 10 = 1
  // s becomes "11"
  // Since the digits in "11" are the same, the output is true.
  // Example 2:
  //
  // Input: s = "34789"
  //
  // Output: false
  //
  // Explanation:
  //
  // Initially, s = "34789".
  // After the first operation, s = "7157".
  // After the second operation, s = "862".
  // After the third operation, s = "48".
  // Since '4' != '8', the output is false.
  //
  printf ("\n\n");
  Result = hasSameDigits (s1);
  if (Result) {
    printf ("The test reuslt is passed and the result is %s\n", "True");
  } else {
    printf ("The test reuslt is failed. The expected result is %s but the result is %s\n", "True", "False");
  }

  Result = hasSameDigits (s2);
  if (!Result) {
    printf ("The test reuslt is passed and the result is %s\n", "False");
  } else {
    printf ("The test reuslt is failed. The expected result is %s but the result is %s\n", "False", "True");
  }
  return 0;
}