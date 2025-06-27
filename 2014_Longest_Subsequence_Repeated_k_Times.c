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
//
//void
//PrintArray2 (DIFF *matrix, int Size) {
//
//  int Row;
//
//  printf ("\n");
//  for (Row = 0; Row < Size; Row++) {
//    printf ("  Diff=%d, Start=%d, End=%d\n", matrix[Row].Diff, matrix[Row].Start, matrix[Row].End);
//  }
//  printf ("\n");
//}

bool Check (char *s, char *CurrentStr, int CurrentCnt, int k) {
  int  Index;
  int  Num;

  Num = 0;
  for (Index = 0; s[Index] != 0 && k > 0; Index++) {
    if (CurrentStr[Num] != s[Index]) {
      continue;
    }
    Num++;
    if (Num == CurrentCnt) {
      Num = 0;
      k--;
    }
  }
  return (bool) k == 0;
}

void GenerateStr (char *s, char *Chars, int Cnt, char *CurrentStr, int CurrentCnt, char *BestStr, int *BestCnt, int Mask, int k) {
  int  Index;
  int  NewCnt;

  //
  // 1. Using mask to check character in candidate string is used.
  // 2. Check current string is whether valid. If it is valid and string length is larger than Best legth, update to best string.
  // 3. Try to add one character from candidate string to current string and call GenerateStr () again.
  //
  for (Index = 0; Index < Cnt; Index++) {
    if ((Mask & (1 << Index)) != 0) {
      continue;
    }

    CurrentStr[CurrentCnt] = Chars[Index];
    NewCnt = CurrentCnt + 1;
    if (!Check (s, CurrentStr, NewCnt, k)) {
      continue;
    }
    if (NewCnt > *BestCnt) {
      memcpy (BestStr, CurrentStr, NewCnt);
      BestStr[NewCnt] = 0;
      *BestCnt = NewCnt;
    }
    GenerateStr (s, Chars, Cnt, CurrentStr, NewCnt, BestStr, BestCnt, Mask + (1 << Index), k);
  }

}

//
// You are given a string s of length n, and an integer k. You are tasked to find the longest subsequence repeated k times in string s.
//
// A subsequence is a string that can be derived from another string by deleting some or no characters without changing the order of the
// remaining characters.
//
// A subsequence seq is repeated k times in the string s if seq * k is a subsequence of s, where seq * k represents a string constructed
//   by concatenating seq k times.
//
// For example, "bba" is repeated 2 times in the string "bababcba", because the string "bbabba", constructed by concatenating "bba" 2 times,
// is a subsequence of the string "bababcba".
// Return the longest subsequence repeated k times in string s. If multiple such subsequences are found, return the lexicographically largest
// one. If there is no such subsequence, return an empty string.
//
// Constraints:
//
// n == s.length
// 2 <= n, k <= 2000
// 2 <= n < k * 8
// s consists of lowercase English letters.
//
// Runtime  121  ms  Beats  100.00%
// Memory   8.61 MB  Beats  100.00%
//
char* longestSubsequenceRepeatedK(char* s, int k) {
  int  Record[26] = {0};
  char Chars[50] = {0};
  int  Cnt;
  char *BestStr;
  char CurrentStr[20] = {0};
  int  BestCnt;
  int  CurrentCnt;
  int  Index;

  //
  // Get character count.
  //
  for (Index = 0; s[Index] != 0; Index++) {
    Record[s[Index] - 'a']++;
  }
  //
  // Put valid character to candidate strings from lexicographically large.
  // Note: it one character may appear multiple times.
  // ex: "letsleetcode", k is 2, 'e" appears 4 times. need put 2 'e' to candidate string.
  //
  Cnt = 0;
  for (Index = 25; Index >= 0; Index--) {
    while (Record[Index] >= k) {
      Chars[Cnt++] = Index + 'a';
      Record[Index] -= k;
    }
  }
  //
  // Generate all possible strings and check them.
  //
  BestStr = calloc (20, sizeof (char));
  CurrentCnt = 0;
  BestCnt = 0;
  GenerateStr (s, Chars, Cnt, CurrentStr, CurrentCnt, BestStr, &BestCnt, 0, k);
  return BestStr;
}



int
main (
  void
  )
{
  char  *Result;
  //
  //
  // example 1
  // Input: s = "letsleetcode", k = 2
  // Output: "let"
  // Explanation: There are two longest subsequences repeated 2 times: "let" and "ete".
  // "let" is the lexicographically largest one.
  // Example 2:
  //
  // Input: s = "bb", k = 2
  // Output: "b"
  // Explanation: The longest subsequence repeated 2 times is "b".
  // Example 3:
  //
  // Input: s = "ab", k = 2
  // Output: ""
  // Explanation: There is no subsequence repeated 2 times. Empty string is returned.
  //
  printf ("\n\n");

  Result = longestSubsequenceRepeatedK ("letsleetcode", 2);
  if (strcmp (Result, "let") == 0) {
    printf ("The test result is passed and the longestSubsequenceRepeatedK () is \"%s\"\n", Result);
  } else {
    printf ("The test result is failed. the expected result of findKDistantIndices () is \"%s\", but it is \"%s\"\n", "let", Result);
  }

  Result = longestSubsequenceRepeatedK ("bb", 2);
  if (strcmp (Result, "b") == 0) {
    printf ("The test result is passed and the longestSubsequenceRepeatedK () is \"%s\"\n", Result);
  } else {
    printf ("The test result is failed. the expected result of findKDistantIndices () is \"%s\", but it is \"%s\"\n", "b", Result);
  }

  Result = longestSubsequenceRepeatedK ("ab", 2);
  if (strcmp (Result, "") == 0) {
    printf ("The test result is passed and the longestSubsequenceRepeatedK () is \"%s\"\n", Result);
  } else {
    printf ("The test result is failed. the expected result of findKDistantIndices () is \"%s\", but it is \"%s\"\n", "", Result);
  }

  return 0;
}