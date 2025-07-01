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
// Alice is attempting to type a specific string on her computer. However, she tends to be clumsy and may
// press a key for too long, resulting in a character being typed multiple times.
//
// Although Alice tried to focus on her typing, she is aware that she may still have done this at most once.
//
// You are given a string word, which represents the final output displayed on Alice's screen.
//
// Return the total number of possible original strings that Alice might have intended to type.
//
// Constraints:
//
// 1 <= word.length <= 100
// word consists only of lowercase English letters.
//
int possibleStringCount(char* word) {
  int   Result;
  int   Index;

  //
  // Set result to 1 to indicate all of characters are correct.
  // Then will add all of at most one character failed case.
  //
  Result = 1;
  for (Index = 1; word[Index] != 0; Index++) {
    if (word[Index] == word[Index - 1]) {
      Result++;
    }
  }

  return Result;
}




int
main (
  void
  )
{
  char  *Str1 = "abbcccc";
  char  *Str2 = "abcd";
  char  *Str3 = "aaaa";
  int   Result;
  //
  // Example 1:
  //
  // Input: word = "abbcccc"
  //
  // Output: 5
  //
  // Explanation:
  //
  // The possible strings are: "abbcccc", "abbccc", "abbcc", "abbc", and "abcccc".
  //
  // Example 2:
  //
  // Input: word = "abcd"
  //
  // Output: 1
  //
  // Explanation:
  //
  // The only possible string is "abcd".
  //
  // Example 3:
  //
  // Input: word = "aaaa"
  //
  // Output: 4
  //
  printf ("\n\n");

  Result = possibleStringCount (Str1);
  if (Result == 5) {
    printf ("The test result is passed and the reuslt is %d\n", Result);
  } else {
    printf ("The test result is failed. The expected reuslt is %d but the result is %d\n", 5, Result);
  }

  Result = possibleStringCount (Str2);
  if (Result == 1) {
    printf ("The test result is passed and the reuslt is %d\n", Result);
  } else {
    printf ("The test result is failed. The expected reuslt is %d but the result is %d\n", 1, Result);
  }

  Result = possibleStringCount (Str3);
  if (Result == 4) {
    printf ("The test result is passed and the reuslt is %d\n", Result);
  } else {
    printf ("The test result is failed. The expected reuslt is %d but the result is %d\n", 4, Result);
  }

  return 0;
}