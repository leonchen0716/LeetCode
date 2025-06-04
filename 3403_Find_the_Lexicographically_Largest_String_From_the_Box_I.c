#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

int
CompareStr (char *word, int Src, int Dst, int Len) {
  int  Index;

  for (Index = 0; Index < Len; Index++) {
    if (word[Src + Index] <  word[Dst + Index]) {
      return 0;
    } else if (word[Src + Index] >  word[Dst + Index]) {
      return 1;
    }
  }
  return 1;
}

//
// You are given a string word, and an integer numFriends.
//
// Alice is organizing a game for her numFriends friends. There are multiple rounds in the game, where in each round:
//
// word is split into numFriends non-empty strings, such that no previous round has had the exact same split.
// All the split words are put into a box.
// Find the lexicographically largest string from the box after all the rounds are finished.
//
// Constraints:
//
// 1 <= word.length <= 5 * 10^3
// word consists only of lowercase English letters.
// 1 <= numFriends <= word.length
//
// Runtime  71    ms  Beats  11.11%
// Memory   8.59  MB  Beats 22.22%
//
char* answerString(char* word, int numFriends) {
  int   Index;
  int   Len;
  int   ResLen;
  int   End;
  int   TotalLen;
  int   Max;
  char  *Buffer;

  //
  // Brute force to do this.
  // Enhance to not allocate memory for this.
  // 1. If numFriends return string directly.
  // 2. Check the lexicographically largest with fixed length.
  // 3. Check the lexicographically largest for the last words.
  //
  if (numFriends == 1) {
    return word;
  }
  TotalLen = strlen (word);
  Len = TotalLen - numFriends + 1;
  End = TotalLen - Len + 1;
  Max = 0;
  ResLen = Len;
  for (Index = 1; Index < End; Index++) {
    if (CompareStr (word, Max, Index, Len) == 0) {
      Max = Index;
    }
  }

  for (Index = End; Index < TotalLen; Index++) {
    if (CompareStr (word, Max, Index, Len - (Index - End + 1)) == 0) {
      Max = Index;
      ResLen = Len - (Index - End + 1);
    }
  }

  word[Max + ResLen] = 0;
  return &word[Max];
}


int
main (
  void
  )
{
  char  *Str;

  //
  // Example 1:
  //
  // Input: word = "dbca", numFriends = 2
  //
  // Output: "dbc"
  //
  // Explanation:
  //
  // All possible splits are:
  //
  // "d" and "bca".
  // "db" and "ca".
  // "dbc" and "a".
  // Example 2:
  //
  // Input: word = "gggg", numFriends = 4
  //
  // Output: "g"
  //
  // Explanation:
  //
  // The only possible split is: "g", "g", "g", and "g".
  //


  printf ("\n\n");

  Str = answerString ("dbca", 2);
  if (strcmp ("dbc", Str) == 0) {
    printf ("The test result is passed and the str is %s\n", Str);
  } else {
    printf ("The test result is failed. the expected str is %s but the string is %s\n", "dbc", Str);
  }

  printf ("\n\n");

  Str = answerString ("gggg", 4);
  if (strcmp ("g", Str) == 0) {
    printf ("The test result is passed and the str is %s\n", Str);
  } else {
    printf ("The test result is failed. the expected str is %s but the string is %s\n", "g", Str);
  }

  Str = answerString ("aann", 2);
  if (strcmp ("nn", Str) == 0) {
    printf ("The test result is passed and the str is %s\n", Str);
  } else {
    printf ("The test result is failed. the expected str is %s but the string is %s\n", "nn", Str);
  }

  Str = answerString ("gh", 1);
  if (strcmp ("gh", Str) == 0) {
    printf ("The test result is passed and the str is %s\n", Str);
  } else {
    printf ("The test result is failed. the expected str is %s but the string is %s\n", "gh", Str);
  }
  return 0;
}