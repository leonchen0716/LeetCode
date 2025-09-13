#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

bool IsVowel (char c) {

 if (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
   return true;
 }
 return false;
}


//
// You are given a string s consisting of lowercase English letters ('a' to 'z').
//
// Your task is to:
//
// Find the vowel (one of 'a', 'e', 'i', 'o', or 'u') with the maximum frequency.
// Find the consonant (all other letters excluding vowels) with the maximum frequency.
// Return the sum of the two frequencies.
//
// Note: If multiple vowels or consonants have the same maximum frequency, you may choose any
//   one of them. If there are no vowels or no consonants in the string, consider their frequency as 0.
//
// The frequency of a letter x is the number of times it occurs in the string.
//
// Constraints:
//
// 1 <= s.length <= 100
// s consists of lowercase English letters only.
//
//Runtime 0    ms  Beats  100.00%
//Memory  8.53 MB  Beats  64.29%
//

int maxFreqSum(char* s) {
  int  MaxVowel = 0;
  int  MaxConsonant = 0;
  int  Record[26] = {0};


  for (int i = 0; s[i] != 0; i++) {
    Record[s[i] - 'a']++;
    if (IsVowel (s[i])) {
      if (MaxVowel < Record[s[i] - 'a']) {
        MaxVowel = Record[s[i] - 'a'];
      }
    } else {
      if (MaxConsonant < Record[s[i] - 'a']) {
        MaxConsonant = Record[s[i] - 'a'];
      }
    }
  }
  return MaxVowel + MaxConsonant;
}

int
main (
  void
  )
{
  int  Result;
  //
  // Example 1:
  //
  // Input: s = "successes"
  //
  // Output: 6
  //
  // Explanation:
  //
  // The vowels are: 'u' (frequency 1), 'e' (frequency 2). The maximum frequency is 2.
  // The consonants are: 's' (frequency 4), 'c' (frequency 2). The maximum frequency is 4.
  // The output is 2 + 4 = 6.
  // Example 2:
  //
  // Input: s = "aeiaeia"
  //
  // Output: 3
  //
  // Explanation:
  //
  // The vowels are: 'a' (frequency 3), 'e' ( frequency 2), 'i' (frequency 2). The maximum frequency is 3.
  // There are no consonants in s. Hence, maximum consonant frequency = 0.
  // The output is 3 + 0 = 3.
  //
  printf ("\n\n");


  Result = maxFreqSum ("successes");
  if (Result == 6) {
    printf ("The maxFreqSum value is %d and result is passed.\n", Result);
  } else {
    printf ("The expected maxFreqSum value is %d but the result is %d, the result is failed.\n", 6, Result);
  }

  Result = maxFreqSum ("aeiaeia");
  if (Result == 3) {
    printf ("The maxFreqSum value is %d and result is passed.\n", Result);
  } else {
    printf ("The expected maxFreqSum value is %d but the result is %d, the result is failed.\n", 3, Result);
  }

}