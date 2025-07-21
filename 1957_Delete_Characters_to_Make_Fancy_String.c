#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"
//
//
// A fancy string is a string where no three consecutive characters are equal.
//
// Given a string s, delete the minimum possible number of characters from s to make it fancy.
//
// Return the final string after the deletion. It can be shown that the answer will always be unique.
//
// Constraints:
//
// 1 <= s.length <= 10^5
// s consists only of lowercase English letters.
//
// Runtime 14    ms   Beats  57.69%
// Memory  16.90 MB   Beats  61.54%
//
char* makeFancyString(char* s) {
  int  Cnt;
  int  Left;
  int  Index;

  Cnt  = 1;
  Left = 1;
  for (Index = 1; s[Index] != 0; Index++) {
    Cnt = s[Index] == s[Index - 1] ? Cnt + 1 : 1;
    if (Cnt < 3) {
      s[Left++] = s[Index];
    }
  }
  s[Left] = 0;
  return s;

}
int
main (
  void
  )
{
  char   *str1 = "leeetcode";
  char   *str2 = "aaabaaaa";
  char   *str3 = "aab";
  char   *str1Res = "leetcode";
  char   *str2Res = "aabaa";
  char   *str3Res = "aab";
  char    *Res;

  //
  // Example 1:
  //
  // Input: s = "leeetcode"
  // Output: "leetcode"
  // Explanation:
  // Remove an 'e' from the first group of 'e's to create "leetcode".
  // No three consecutive characters are equal, so return "leetcode".
  // Example 2:
  //
  // Input: s = "aaabaaaa"
  // Output: "aabaa"
  // Explanation:
  // Remove an 'a' from the first group of 'a's to create "aabaaaa".
  // Remove two 'a's from the second group of 'a's to create "aabaa".
  // No three consecutive characters are equal, so return "aabaa".
  // Example 3:
  //
  // Input: s = "aab"
  // Output: "aab"
  // Explanation: No three consecutive characters are equal, so return "aab".
  //

  printf ("\n\n");




  Res = makeFancyString (str1);
  if (strcmp (Res, str1Res) == 0) {
    printf ("The test reuslt is passed and the retusn is %s.\n", Res);
  } else {
    printf ("The test result is failed. The expected value is %s but the value is %s\n", str1Res, Res);
  }

  Res = makeFancyString (str2);
  if (strcmp (Res, str2Res) == 0) {
    printf ("The test reuslt is passed and the retusn is %s.\n", Res);
  } else {
    printf ("The test result is failed. The expected value is %s but the value is %s\n", str2Res, Res);
  }

  Res = makeFancyString (str3);
  if (strcmp (Res, str3Res) == 0) {
    printf ("The test reuslt is passed and the retusn is %s.\n", Res);
  } else {
    printf ("The test result is failed. The expected value is %s but the value is %s\n", str3Res, Res);
  }

  return 0;
}