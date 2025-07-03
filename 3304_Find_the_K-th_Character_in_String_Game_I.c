#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

void
PrintArray (char *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %c", matrix[Row]);
  }
  printf ("\n");
}
//
// Alice and Bob are playing a game. Initially, Alice has a string word = "a".
//
// You are given a positive integer k.
//
// Now Bob will ask Alice to perform the following operation forever:
//
// Generate a new string by changing each character in word to its next character in the English alphabet, and append it to the original word.
// For example, performing the operation on "c" generates "cd" and performing the operation on "zb" generates "zbac".
//
// Return the value of the kth character in word, after enough operations have been done for word to have at least k characters.
//
// Note that the character 'z' can be changed to 'a' in the operation.
//
// Example 2:
//
// Input: k = 10
//
// Output: "c"
//
// Runtime 0    ms  Beats  100.00%
// Memory  8.48 MB  Beats  49.44%
//
char kthCharacter(int k) {
  char Record[500];
  int  Start;
  int  Cnt;
  int  Index;

  //
  // Enhance while from "true" to "Start < k" and then the k == 1 is not a special case.
  //
  Record[0] = 'a';
  Start = 1;
  Cnt = 1;
  while (Start < k) {
    for (Index = 0; Index < Cnt; Index++) {
      Record[Start++] = Record[Index] == 'z' ? 'a' : Record[Index] + 1;
      if (Start == k) {
        return Record[Start - 1];
      }
    }
    Cnt *= 2;
  }
  return Record[0];
}



int
main (
  void
  )
{
  char         Result;
  //
  //  Example 1:
  //
  //  Input: k = 5
  //
  //  Output: "b"
  //
  //  Explanation:
  //
  //  Initially, word = "a". We need to do the operation three times:
  //
  //  Generated string is "b", word becomes "ab".
  //  Generated string is "bc", word becomes "abbc".
  //  Generated string is "bccd", word becomes "abbcbccd".
  //  Example 2:
  //
  //  Input: k = 10
  //
  //  Output: "c"
  //
  printf ("\n\n");

  Result = kthCharacter (5);
  if (Result == 'b') {
    printf ("The kthCharacter is \'b\' and result is passed.\n");
  } else {
    printf ("The kthCharacter is \'b\' but the result is \'%c\' so it is failed.\n", Result);
  }

  Result = kthCharacter (10);
  if (Result == 'c') {
    printf ("The kthCharacter is \'c\' and result is passed.\n");
  } else {
    printf ("The kthCharacter is \'c\' but the result is \'%c\' so it is failed.\n", Result);
  }

  return 0;
}