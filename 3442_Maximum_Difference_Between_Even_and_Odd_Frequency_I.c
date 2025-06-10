#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

PrintTwoDimensionalArray (int ** matrix, int matrixSize, int matrixColSize) {

  int Row;
  int Col;

  printf ("\n ");
  for (Row = 0; Row < matrixSize; Row++) {
     printf ("    %c", Row + 'a');
  }
  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    printf ("%c", Row + 'a');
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
    printf ("  %d", matrix[Row]);
  }
  printf ("\n");
}
//
// You are given a string s consisting of lowercase English letters.
//
// Your task is to find the maximum difference diff = a1 - a2 between the frequency of characters a1 and a2 in the string such that:
//
// a1 has an odd frequency in the string.
// a2 has an even frequency in the string.
// Return this maximum difference.
//
// Constraints:
//
// 3 <= s.length <= 100
// s consists only of lowercase English letters.
// s contains at least one character with an odd frequency and one with an even frequency.
//
// Runtime  0    ms   Beats  100.00%
// Memory   8.56 MB   Beats  54.00%
 //
int maxDifference(char* s) {
  int  Record[26] = {0};
  int  MaxOdd;
  int  MinEven;
  int  Index;

  for (Index = 0; s[Index] != 0; Index++) {
    Record[s[Index] - 'a']++;
  }

  MaxOdd = 1;
  MinEven = INT_MAX;

  for (Index = 0; Index < 26; Index++) {
    if (Record[Index] == 0) {
      continue;
    }
    if ((Record[Index] & 1) == 1) {
      if (MaxOdd < Record[Index]) {
        MaxOdd = Record[Index];
      }
    } else {
      if (MinEven > Record[Index]) {
        MinEven = Record[Index];
      }
    }
  }

  return MaxOdd - MinEven;
}

int
main (
  void
  )
{
  int   Result;
  //
  //Example 1:
  //
  //Input: s = "aaaaabbc"
  //
  //Output: 3
  //
  //Explanation:
  //
  //The character 'a' has an odd frequency of 5, and 'b' has an even frequency of 2.
  //The maximum difference is 5 - 2 = 3.
  //Example 2:
  //
  //Input: s = "abcabcab"
  //
  //Output: 1
  //
  //Explanation:
  //
  //The character 'a' has an odd frequency of 3, and 'c' has an even frequency of 2.
  //The maximum difference is 3 - 2 = 1.
  //

  printf ("\n\n");

  Result = maxDifference ("aaaaabbc");
  if (Result == 3) {
    printf ("The test result is passed and the maxDifference () is %d\n", Result);
  } else {
    printf ("The test result is failed. the expected result of maxDifference () is %d but the result is %d\n", 3, Result);
  }

  Result = maxDifference ("abcabcab");
  if (Result == 1) {
    printf ("The test result is passed and the maxDifference () is %d\n", Result);
  } else {
    printf ("The test result is failed. the expected result of maxDifference () is %d but the result is %d\n", 1, Result);
  }

  Result = maxDifference ("tzt");
  if (Result == -1) {
    printf ("The test result is passed and the maxDifference () is %d\n", Result);
  } else {
    printf ("The test result is failed. the expected result of maxDifference () is %d but the result is %d\n", -1, Result);
  }
  return 0;
}