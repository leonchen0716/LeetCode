#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"
#if 0
//
// A word is considered valid if:
//
// It contains a minimum of 3 characters.
// It contains only digits (0-9), and English letters (uppercase and lowercase).
// It includes at least one vowel.
// It includes at least one consonant.
// You are given a string word.
//
// Return true if word is valid, otherwise, return false.
//
// Notes:
//
// 'a', 'e', 'i', 'o', 'u', and their uppercases are vowels.
// A consonant is an English letter that is not a vowel.
//
// Constraints:
//
// 1 <= word.length <= 20
// word consists of English uppercase and lowercase letters, digits, '@', '#', and '$'.
//
// Runtime  0    ms  Beats  100.00%
// Memory   7.82 MB  Beats  28.57%
//
bool isValid(char* word) {
  int  Index;
  int  VowelCnt;
  int  ConsonantCnt;
  char Vowels[10] = {'A', 'E', 'I', 'O', 'U', 'a', 'e', 'i', 'o', 'u'};
  int  Char;

  VowelCnt     = 0;
  ConsonantCnt = 0;
  for (Index = 0; word[Index] != 0; Index++) {
    if (word[Index] >= '0' && word[Index] <= '9') {
      //
      // do no thing if it is digital
      //
    } else if ((word[Index] >= 'A' && word[Index] <= 'Z') ||
               (word[Index] >= 'a' && word[Index] <= 'z')){
      for (Char = 0; Char < 10; Char++) {
        if (Vowels[Char] == word[Index]) {
          VowelCnt++;
          break;
        }
      }
      if (Char == 10) {
        ConsonantCnt++;
      }
    } else {
      return false;
    }
  }
  if (Index < 3 || VowelCnt < 1 || ConsonantCnt < 1) {
    return false;
  }

  return true;
}
#endif
//
// A word is considered valid if:
//
// It contains a minimum of 3 characters.
// It contains only digits (0-9), and English letters (uppercase and lowercase).
// It includes at least one vowel.
// It includes at least one consonant.
// You are given a string word.
//
// Return true if word is valid, otherwise, return false.
//
// Notes:
//
// 'a', 'e', 'i', 'o', 'u', and their uppercases are vowels.
// A consonant is an English letter that is not a vowel.
//
// Constraints:
//
// 1 <= word.length <= 20
// word consists of English uppercase and lowercase letters, digits, '@', '#', and '$'.
//
//
// Runtime  0    ms  Beats  100.00%
// Memory   7.82 MB  Beats  28.57%
//
bool isValid(char* word) {
  int  Index;
  int  VowelCnt;
  int  ConsonantCnt;
  char Vowels[10] = {'A', 'E', 'I', 'O', 'U', 'a', 'e', 'i', 'o', 'u'};
  int  Char;

  //
  // Enhance "If condition" to make sure there is no any empty if condition.
  //
  VowelCnt     = 0;
  ConsonantCnt = 0;
  for (Index = 0; word[Index] != 0; Index++) {
   if ((word[Index] >= 'A' && word[Index] <= 'Z') ||
       (word[Index] >= 'a' && word[Index] <= 'z')){
      for (Char = 0; Char < 10; Char++) {
        if (Vowels[Char] == word[Index]) {
          VowelCnt++;
          break;
        }
      }
      if (Char == 10) {
        ConsonantCnt++;
      }
    } else if (!(word[Index] >= '0' && word[Index] <= '9')){
      return false;
    }
  }
  if (Index < 3 || VowelCnt < 1 || ConsonantCnt < 1) {
    return false;
  }

  return true;
}


int
main (
  void
  )
{
  bool   Result;
  //
  //  Example 1:
  //
  //  Input: word = "234Adas"
  //
  //  Output: true
  //
  //  Explanation:
  //
  //  This word satisfies the conditions.
  //
  //  Example 2:
  //
  //  Input: word = "b3"
  //
  //  Output: false
  //
  //  Explanation:
  //
  //  The length of this word is fewer than 3, and does not have a vowel.
  //
  //  Example 3:
  //
  //  Input: word = "a3$e"
  //
  //  Output: false
  //
  //  Explanation:
  //
  //  This word contains a '$' character and does not have a consonant.
  //
  printf ("\n\n");




  Result = isValid ("234Adas");
  if (Result == true) {
    printf ("The test reuslt is passed and the retusn is %s.\n", "true");
  } else {
    printf ("The test result is failed. The expected value is %s but the value is %s\n", "true", "false");
  }

  Result = isValid ("b3");
  if (Result == false) {
    printf ("The test reuslt is passed and the retusn is %s.\n", "false");
  } else {
    printf ("The test result is failed. The expected value is %s but the value is %s\n", "false", "true");
  }

  Result = isValid ("a3$e");
  if (Result == false) {
    printf ("The test reuslt is passed and the retusn is %s.\n", "false");
  } else {
    printf ("The test result is failed. The expected value is %s but the value is %s\n", "false", "true");
  }

  return 0;
}