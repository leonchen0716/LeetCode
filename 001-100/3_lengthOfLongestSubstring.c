#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>


#if 0
int lengthOfLongestSubstring(char * s){
  int   Index;
  int   SearchIndex;
  int   FirstIndex;
  int   MaxValue;

  if (s[0] == 0) {
    return 0;
  }
  if (s[1] == 0) {
    return 1;
  }
  MaxValue   = 0;
  FirstIndex = 0;
  for (Index = 1; s[Index] != 0; Index++) {
    for (SearchIndex = FirstIndex; SearchIndex < Index; SearchIndex++) {
      if (s[Index] == s[SearchIndex]) {
        if (MaxValue < Index - FirstIndex) {
          MaxValue = Index - FirstIndex;
        }
        FirstIndex = SearchIndex + 1;
        break;
      }
    }
  }
  if (MaxValue < Index - FirstIndex) {
    MaxValue = Index - FirstIndex;
  }
  return MaxValue;

}
#endif
#if 1
//
// Given a string s, find the length of the longest substring without
// repeating characters.
//
int lengthOfLongestSubstring(char * s){
  //
  //  Try to use sliding window method to solve this problem.
  //
  int   Index;
  int   Characters[128] = {0};
  int   Start;
  int   End;
  int   MaxCount;
  int   Len;

  Len = strlen (s);
  MaxCount   = 0;
  Start      = 0;

  for (End = 0; End < Len; End++) {
    Characters[s[End]]++;
    while (Characters[s[End]] > 1) {
      Characters[s[Start]]--;
      Start++;
    }
    if (MaxCount < End - Start + 1) {
      MaxCount = End - Start + 1;
    }
  }
  return MaxCount;
}
#endif
//
// Example 1:
//
// Input: s = "abcabcbb"
// Output: 3
// Explanation: The answer is "abc", with the length of 3.
// Example 2:
//
// Input: s = "bbbbb"
// Output: 1
// Explanation: The answer is "b", with the length of 1.
// Example 3:
//
// Input: s = "pwwkew"
// Output: 3
// Explanation: The answer is "wke", with the length of 3.
// Notice that the answer must be a substring, "pwke" is a subsequence and not a substring.
// Example 4:
//
// Input: s = ""
// Output: 0
//
int
main (
  void
  )
{
  char *Test1 = "abcabcbb";
  char *Test2 = "bbbbb";
  char *Test3 = "abcabcbb";
  char *Test4 = " ";
  char *Test5 = "au";
  char *Test6 = "";
  char *Test7 = "dvdf";

  printf ("test abcabcbb - %d\n", lengthOfLongestSubstring (Test1));
  printf ("test bbbbb - %d\n", lengthOfLongestSubstring (Test2));
  printf ("test abcabcbb - %d\n", lengthOfLongestSubstring (Test3));
  printf ("test   - %d\n", lengthOfLongestSubstring (Test4));
  printf ("Test5 au - %d\n", lengthOfLongestSubstring (Test5));
  printf ("Test6  - %d\n", lengthOfLongestSubstring (Test6));
  printf ("Test7  - %d\n", lengthOfLongestSubstring (Test7));
  return 0;
}



