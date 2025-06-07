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
// You are given a string s. It may contain any number of '*' characters. Your task is to remove all '*' characters.
//
// While there is a '*', do the following operation:
//
// Delete the leftmost '*' and the smallest non-'*' character to its left. If there are several smallest characters,
// you can delete any of them.
// Return the lexicographically smallest resulting string after removing all '*' characters.
//
// Constraints:
//
// 1 <= s.length <= 10^5
// s consists only of lowercase English letters and '*'.
// The input is generated such that it is possible to delete all '*' characters.
//
// Runtime  44    ms  Beats  100.00%
// Memory   51.90 MB  Beats  75.00%
//
// Reduce memory usage by calculating the count fo every character.
// Runtime 47    ms  Beats 100.00%
// Memory  14.98 MB  Beats 100.00%
//
char* clearStars(char* s) {
  int  *Record[26];
  int  Count[26] = {0};
  int  TotalCount[26] = {0};
  int  Len;
  int  Cnt;
  int  Index;
  int  Chr;
  int  Offset;

  //
  // Reduce memory usage by calculating the count fo every character.
  //
  for (Len = 0; s[Len] != 0; Len++) {
    if (s[Len] != '*') {
      TotalCount[s[Len] - 'a']++;
    }
  }

  for (Index = 0; Index < 26; Index++) {
    Record[Index] = malloc (TotalCount[Index] * sizeof(int));
  }

  for (Index = 0; Index < Len; Index++) {
    if (s[Index] != '*') {
      Cnt = Count[s[Index] - 'a'];
      Record[s[Index] - 'a'][Cnt] = Index;
      Count[s[Index] - 'a'] = Cnt + 1;
    } else {
      s[Index] = '1';
      for (Chr = 0; Chr < 26; Chr++) {
        if (Count[Chr] != 0) {
          Count[Chr]--;
          Offset = Record[Chr][Count[Chr]];
          s[Offset] = '1';
          break;
        }
      }
    }
  }
  for (Index = 0; Index < 26; Index++) {
    free (Record[Index]);
  }

  Offset = 0;
  for (Index = 0; s[Index] != 0; Index++) {
    if (s[Index] != '1') {
      s[Offset++] = s[Index];
    }
  }
  s[Offset] = 0;
  return s;
}

int
main (
  void
  )
{
  char  *Str;
//
//  Example 1:
//
//  Input: s = "aaba*"
//
//  Output: "aab"
//
//  Explanation:
//
//  We should delete one of the 'a' characters with '*'. If we choose s[3], s becomes the lexicographically smallest.
//
//  Example 2:
//
//  Input: s = "abc"
//
//  Output: "abc"
//
//  Explanation:
//
//  There is no '*' in the string.
//
  printf ("\n\n");

  Str = clearStars ("aaba*");
  if (strcmp ("aab", Str) == 0) {
    printf ("The test result is passed and the str is %s\n", Str);
  } else {
    printf ("The test result is failed. the expected str is %s but the string is %s\n", "aab", Str);
  }

  Str = clearStars ("abc");
  if (strcmp ("abc", Str) == 0) {
    printf ("The test result is passed and the str is %s\n", Str);
  } else {
    printf ("The test result is failed. the expected str is %s but the string is %s\n", "abc", Str);
  }

  return 0;
}