#include <stdio.h>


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