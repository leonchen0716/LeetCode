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




typedef struct {
  int Diff;
  int Start;
  int End;
} DIFF;


void
PrintArray2 (DIFF *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  Diff=%d, Start=%d, End=%d\n", matrix[Row].Diff, matrix[Row].Start, matrix[Row].End);
  }
  printf ("\n");
}
//
// You are given a binary string s and a positive integer k.
//
// Return the length of the longest subsequence of s that makes up a binary number less than or equal to k.
//
// Note:
//
// The subsequence can contain leading zeroes.
// The empty string is considered to be equal to 0.
// A subsequence is a string that can be derived from another string by deleting some or no characters without changing
// the order of the remaining characters.
//
// Constraints:
//
// 1 <= s.length <= 1000
// s[i] is either '0' or '1'.
// 1 <= k <= 10^9
//
int longestSubsequence(char* s, int k) {
  int  Index;
  int  Cnt;
  int  Pow;
  int  Total;

  //
  // Greedy: calauldate all of '0' and then add '1' back from end of string if not larger than k as possible.
  //
  Cnt = 0;
  for (Index = 0; s[Index] != 0; Index++) {
    if (s[Index] == '0') {
      Cnt++;
    }
  }
  Index--;
  Total = 0;
  Pow = 1;
  for (; Index >=0; Index--) {
    if (s[Index] == '1') {
      Total += Pow;
      if (Total > k) {
        break;
      }
      Cnt++;
    }
    Pow <<= 1;
    if (Pow > k) {
      break;
    }
  }

  return Cnt;
}

int
main (
  void
  )
{
  char *Str1 = "1001010";
  char *Str2 = "00101001";
  int  Result;

  //
  // Example 1:
  //
  // Input: s = "1001010", k = 5
  // Output: 5
  // Explanation: The longest subsequence of s that makes up a binary number less than or equal to 5 is "00010", as this number is equal to 2 in decimal.
  // Note that "00100" and "00101" are also possible, which are equal to 4 and 5 in decimal, respectively.
  // The length of this subsequence is 5, so 5 is returned.
  // Example 2:
  //
  // Input: s = "00101001", k = 1
  // Output: 6
  // Explanation: "000001" is the longest subsequence of s that makes up a binary number less than or equal to 1, as this number is equal to 1 in decimal.
  // The length of this subsequence is 6, so 6 is returned.
  //

  printf ("\n\n");

  Result = longestSubsequence (Str1, 5);
  if (Result == 5) {
    printf ("The test result is passed and the longestSubsequence () is %d\n", Result);
  } else {
    printf ("The test result is failed. the expected result of longestSubsequence () is %d, but it is %d\n", 5, Result);
  }

  Result = longestSubsequence (Str2, 1);
  if (Result == 6) {
    printf ("The test result is passed and the longestSubsequence () is %d\n", Result);
  } else {
    printf ("The test result is failed. the expected result of longestSubsequence () is %d, but it is %d\n", 6, Result);
  }


  return 0;
}