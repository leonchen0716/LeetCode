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
PrintStrings (char **matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %s", matrix[Row]);
  }
  printf ("\n");
}

//
// There is a malfunctioning keyboard where some letter keys do not work.
// All other keys on the keyboard work properly.
//
// Given a string text of words separated by a single space (no leading or trailing
// spaces) and a string brokenLetters of all distinct letter keys that are broken,
// return the number of words in text you can fully type using this keyboard.
//
// Constraints:
//
// 1 <= text.length <= 10^4
// 0 <= brokenLetters.length <= 26
// text consists of words separated by a single space without any leading or trailing spaces.
// Each word only consists of lowercase English letters.
// brokenLetters consists of distinct lowercase English letters.
//
// Runtime  0  ms   Beats  100.00%
// Memory   7.98 MB Beats  23.53%
//
int canBeTypedWords(char* text, char* brokenLetters) {
  char  Record[26] = {0};
  int   Result = 0;
  bool  Found;

  for (int i = 0; brokenLetters[i] != 0; i++) {
    Record[brokenLetters[i] - 'a']++;
  }
  Found = false;
  for (int i = 0; text[i] != 0; i ++) {
    if (text[i] == 0x20) {
      if (!Found) {
        Result++;
      }
      Found = false;
    } else {
      if (Record[text[i] - 'a'] != 0) {
        Found = true;
      }
    }
  }
  if (!Found) {
    Result++;
  }
  return Result;
}


int
main (
  void
  )
{
  int           Result;
  //
  // Example 1:
  //
  // Input: text = "hello world", brokenLetters = "ad"
  // Output: 1
  // Explanation: We cannot type "world" because the 'd' key is broken.
  // Example 2:
  //
  // Input: text = "leet code", brokenLetters = "lt"
  // Output: 1
  // Explanation: We cannot type "leet" because the 'l' and 't' keys are broken.
  // Example 3:
  //
  // Input: text = "leet code", brokenLetters = "e"
  // Output: 0
  // Explanation: We cannot type either word because the 'e' key is
  // broken.
  //
  printf ("\n\n");

  Result = canBeTypedWords ("hello world", "ad");
  if (Result == 1) {
    printf ("The test reuslt is passed and can type word is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected can type word is %d but it is %d\n", 1, Result);
  }

  Result = canBeTypedWords ("leet code", "lt");
  if (Result == 1) {
    printf ("The test reuslt is passed and can type word is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected can type word is %d but it is %d\n", 1, Result);
  }

  Result = canBeTypedWords ("leet code", "e");
  if (Result == 0) {
    printf ("The test reuslt is passed and can type word is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected can type word is %d but it is %d\n", 0, Result);
  }
  return 0;
}