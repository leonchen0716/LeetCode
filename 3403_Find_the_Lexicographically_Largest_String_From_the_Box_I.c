#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

#if 0
int
CompareStr (char *word, int Src, int Dst, int Len) {
  int  Index;

  for (Index = 0; Index < Len; Index++) {
    if (word[Src + Index] !=  word[Dst + Index]) {
      return word[Src + Index] - word[Dst + Index];
    }
  }
  return 0;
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
// Runtime  47    ms  Beats  11.11%
// Memory   8.39  MB  Beats 100%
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
    if (CompareStr (word, Max, Index, Len) < 0) {
      Max = Index;
    }
  }

  for (Index = End; Index < TotalLen; Index++) {
    if (CompareStr (word, Max, Index, Len - (Index - End + 1)) < 0) {
      Max = Index;
      ResLen = Len - (Index - End + 1);
    }
  }

  word[Max + ResLen] = 0;
  return word + Max;
}
#endif
#if 0
char *LargestString (char *word) {
  int Index;
  int Max;
  int Offset;
  int Len;

  Max = 0;
  Len = strlen (word);
  for (Index = 0; Index < Len; Index++) {
    if (word[Max] < word[Index]) {
      Max = Index;
    }
    if (word[Max] != word[Index]) {
      continue;
    }
    for (Offset = 0; Index + Offset < Len; Offset++) {
      if (word[Max + Offset] == word[Index + Offset]) {
        continue;
      }
      if (word[Max + Offset] < word[Index + Offset]) {
        Max = Index;
      }
      break;
    }
  }
  return word + Max;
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
// Runtime  87   ms   Beats  11.11%
// Memory   8.44 MB   Beats  66.67%
//
//
char* answerString(char* word, int numFriends) {
  int   WLen;
  int   Len;
  int   ResLen;
  char  *Str;

  //
  // 1. If numFriends is 1, return string directly.
  // 2. Get the largest string from word first.
  // 3. If the length of largest string is larger or equal result length, using result length.
  //    If the length of largest string is smaller than result length, using length of largest string directly.
  //

  if (numFriends == 1) {
    return word;
  }
  Str   = LargestString (word);
  WLen  = strlen (word);
  Len   = strlen (Str);
  ResLen = WLen - numFriends + 1;

  if (ResLen <= Len) {
    Str[ResLen] = 0;
  } else {
    Str[Len] = 0;
  }
  return Str;

}
#endif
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
// Runtime  17    ms  Beats  44.44%
// Memory   8.29  MB  Beats 100%
//
char* answerString(char* word, int numFriends) {
  int   Index;
  int   Len;
  int   TotalLen;
  char  *Cur;
  //
  // Brute force to do this.
  // Enhance to not allocate memory for this.
  // 1. If numFriends return string directly.
  // 2. Using strncmp to compare string. Needn't take length because the last character of string
  //    is '\0'. It can return properly result naturally.
  // 3. Add '\0' as string if necessary.
  //
  if (numFriends == 1) {
    return word;
  }
  TotalLen = strlen (word);
  Len = TotalLen - numFriends + 1;
  for (Cur = word, Index = 1; Index < TotalLen; Index++) {
    if (strncmp (Cur, word + Index, Len) < 0) {
      Cur = word + Index;
    }

  }
  if ((int)(word + TotalLen - Cur) >= Len) {
    Cur [Len] = 0;
  }
  return Cur;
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

  Str = answerString ("nbjnc", 2);
  if (strcmp ("nc", Str) == 0) {
    printf ("The test result is passed and the str is %s\n", Str);
  } else {
    printf ("The test result is failed. the expected str is %s but the string is %s\n", "nc", Str);
  }

  Str = answerString ("hhag", 3);
  if (strcmp ("hh", Str) == 0) {
    printf ("The test result is passed and the str is %s\n", Str);
  } else {
    printf ("The test result is failed. the expected str is %s but the string is %s\n", "hh", Str);
  }

  return 0;
}