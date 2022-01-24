#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"



//
// We define the usage of capitals in a word to be right when one of the following cases holds:
//
// All letters in this word are capitals, like "USA".
// All letters in this word are not capitals, like "leetcode".
// Only the first letter in this word is capital, like "Google".
// Given a string word, return true if the usage of capitals in it is right.
//
// Runtime: 0 ms
// Memory Usage: 5.5 MB
//
bool detectCapitalUse(char * word){
  bool FirstCapital;
  int  Index;

  if (word[0] <= 'Z') {
    FirstCapital = true;
  } else {
    FirstCapital = false;
  }
  if (!FirstCapital) {
    for (Index = 1; word[Index] != 0; Index++) {
      if (word[Index] <= 'Z') {
        return false;
      }
    }
  } else {
    if (word[1] != 0) {
      if (word[1] <= 'Z') {
        for (Index = 2; word[Index] != 0; Index++) {
          if (word[Index] > 'Z') {
            return false;
          }
        }
      } else {
        for (Index = 2; word[Index] != 0; Index++) {
          if (word[Index] <= 'Z') {
            return false;
          }
        }
      }
    }
  }
  return true;
}
//
//
//Example 1:
//
//Input: word = "USA"
//Output: true
//Example 2:
//
//Input: word = "FlaG"
//Output: false
//
void
main (
  void
  )
{
  printf ("detectCapitalUse (\"USA\") is %s\n", detectCapitalUse ("USA") ? "True" : "False");
  printf ("detectCapitalUse (\"FlaG\") is %s\n", detectCapitalUse ("FlaG") ? "True" : "False");
  printf ("detectCapitalUse (\"F\") is %s\n", detectCapitalUse ("F") ? "True" : "False");
  printf ("detectCapitalUse (\"f\") is %s\n", detectCapitalUse ("f") ? "True" : "False");
  printf ("detectCapitalUse (\"fffff\") is %s\n", detectCapitalUse ("fffff") ? "True" : "False");
    printf ("detectCapitalUse (\"ffffF\") is %s\n", detectCapitalUse ("ffffF") ? "True" : "False");
}


