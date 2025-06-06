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
PrintArray (char *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %c", Row + 'a');
  }
  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %c", matrix[Row] + 'a');
  }
  printf ("\n");
}
#if 0
//
// You are given two strings of the same length s1 and s2 and a string baseStr.
//
// We say s1[i] and s2[i] are equivalent characters.
//
// For example, if s1 = "abc" and s2 = "cde", then we have 'a' == 'c', 'b' == 'd', and 'c' == 'e'.
// Equivalent characters follow the usual rules of any equivalence relation:
//
// Reflexivity: 'a' == 'a'.
// Symmetry: 'a' == 'b' implies 'b' == 'a'.
// Transitivity: 'a' == 'b' and 'b' == 'c' implies 'a' == 'c'.
// For example, given the equivalency information from s1 = "abc" and s2 = "cde", "acd" and "aab" are
// equivalent strings of baseStr = "eed", and "aab" is the lexicographically smallest equivalent string
// of baseStr.
//
// Return the lexicographically smallest equivalent string of baseStr by using the equivalency information
// from s1 and s2.
//
// Constraints:
//
// 1 <= s1.length, s2.length, baseStr <= 1000
// s1.length == s2.length
// s1, s2, and baseStr consist of lowercase English letters.
//
// Runtime 0     ms Beats 100.00%
// Memory  8.02  MB Beats 33.33%
//
char* smallestEquivalentString(char* s1, char* s2, char* baseStr) {
  char  Record[26];
  int   Len;
  int   BaseLen;
  char  *Res;
  int   Index;
  int   C;
  int   Min;
  int   Max;

  //
  // Initialize record first to make every character map to itself.
  //
  Len = strlen (s1);
  for (Index = 0; Index < 26; Index++) {
    Record[Index] = Index + 'a';
  }
  //
  // Update the value to record as minimum as possible.
  // Get the minimum and maximum mapping character from two characters in two strings.
  // If the mapping character is the maximum value, update it to minimum.
  //
  for (Index = 0; Index < Len; Index++) {
    if (s1[Index] == s2[Index]) {
      continue;
    }
    if (Record[s1[Index] - 'a'] < Record[s2[Index] - 'a']) {
      Min = Record[s1[Index] - 'a'];
      Max = Record[s2[Index] - 'a'];
    } else {
      Max = Record[s1[Index] - 'a'];
      Min = Record[s2[Index] - 'a'];
    }
    for (C = 0; C < 26; C++) {
      if (Record[C] == Max) {
        Record[C] = Min;
      }
    }
  }
  //
  // Covert to result string.
  //
  BaseLen = strlen (baseStr);
  Res = calloc (BaseLen + 1, sizeof(char));
  for (Index = 0; Index < BaseLen; Index++) {
    Res[Index] = Record[baseStr[Index] - 'a'];
  }

  return Res;
}
#endif


#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))

char Find (char *Record, char Index) {
  if (Index == Record[Index]) {
    return Index;
  }
  return Record[Index] = Find (Record, Record[Index]);
}
//
// You are given two strings of the same length s1 and s2 and a string baseStr.
//
// We say s1[i] and s2[i] are equivalent characters.
//
// For example, if s1 = "abc" and s2 = "cde", then we have 'a' == 'c', 'b' == 'd', and 'c' == 'e'.
// Equivalent characters follow the usual rules of any equivalence relation:
//
// Reflexivity: 'a' == 'a'.
// Symmetry: 'a' == 'b' implies 'b' == 'a'.
// Transitivity: 'a' == 'b' and 'b' == 'c' implies 'a' == 'c'.
// For example, given the equivalency information from s1 = "abc" and s2 = "cde", "acd" and "aab" are
// equivalent strings of baseStr = "eed", and "aab" is the lexicographically smallest equivalent string
// of baseStr.
//
// Return the lexicographically smallest equivalent string of baseStr by using the equivalency information
// from s1 and s2.
//
// Constraints:
//
// 1 <= s1.length, s2.length, baseStr <= 1000
// s1.length == s2.length
// s1, s2, and baseStr consist of lowercase English letters.
//
// Runtime 0     ms Beats 100.00%
// Memory  8.02  MB Beats 33.33%
//
char* smallestEquivalentString(char* s1, char* s2, char* baseStr) {
  char  Record[26];
  int   Len;
  int   BaseLen;
  char  *Res;
  int   Index;
  char  s1Char;
  char  s2Char;

  //
  // Using Union-find to resolve this problem
  //
  Len = strlen (s1);
  for (Index = 0; Index < 26; Index++) {
    Record[Index] = Index;
  }
  //
  // Create union-set
  //
  for (Index = 0; Index < Len; Index++) {
    s1Char  = Find (Record, s1[Index] - 'a');
    s2Char  = Find (Record, s2[Index] - 'a');
    if (s1Char < s2Char) {
      Record[s2Char] = s1Char;
    } else {
      Record[s1Char] = s2Char;
    }
  }

  //
  // Covert to result string by find character from union-set.
  //
  BaseLen = strlen (baseStr);
  Res = calloc (BaseLen + 1, sizeof(char));
  for (Index = 0; Index < BaseLen; Index++) {
    Res[Index] = Find (Record, baseStr[Index] - 'a') + 'a';
  }

  return Res;
}

int
main (
  void
  )
{
  char  *Str;
  //
  //
  // Example 1:
  //
  // Input: s1 = "parker", s2 = "morris", baseStr = "parser"
  // Output: "makkek"
  // Explanation: Based on the equivalency information in s1 and s2, we can group their characters as [m,p], [a,o], [k,r,s], [e,i].
  // The characters in each group are equivalent and sorted in lexicographical order.
  // So the answer is "makkek".
  // Example 2:
  //
  // Input: s1 = "hello", s2 = "world", baseStr = "hold"
  // Output: "hdld"
  // Explanation: Based on the equivalency information in s1 and s2, we can group their characters as [h,w], [d,e,o], [l,r].
  // So only the second letter 'o' in baseStr is changed to 'd', the answer is "hdld".
  // Example 3:
  //
  // Input: s1 = "leetcode", s2 = "programs", baseStr = "sourcecode"
  // Output: "aauaaaaada"
  // Explanation: We group the equivalent characters in s1 and s2 as [a,o,e,r,s,c], [l,p], [g,t] and [d,m], thus all letters in baseStr except 'u' and 'd' are transformed to 'a', the answer is "aauaaaaada".
  //

  printf ("\n\n");

  Str = smallestEquivalentString ("parker", "morris", "parser");
  if (strcmp ("makkek", Str) == 0) {
    printf ("The test result is passed and the str is %s\n", Str);
  } else {
    printf ("The test result is failed. the expected str is %s but the string is %s\n", "makkek", Str);
  }

  Str = smallestEquivalentString ("hello", "world", "hold");
  if (strcmp ("hdld", Str) == 0) {
    printf ("The test result is passed and the str is %s\n", Str);
  } else {
    printf ("The test result is failed. the expected str is %s but the string is %s\n", "hdld", Str);
  }

  Str = smallestEquivalentString ("leetcode", "programs", "sourcecode");
  if (strcmp ("aauaaaaada", Str) == 0) {
    printf ("The test result is passed and the str is %s\n", Str);
  } else {
    printf ("The test result is failed. the expected str is %s but the string is %s\n", "aauaaaaada", Str);
  }

  return 0;
}