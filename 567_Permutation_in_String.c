#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

bool IsMatch (int *Record) {
  int Index;

  for (Index = 'a'; Index <= 'z'; Index++) {
    if (Record[Index] != 0) {
      return false;
    }
  }
  return true;

}
//
// Given two strings s1 and s2, return true if s2 contains a permutation of s1,
// or false otherwise.
//
// In other words, return true if one of s1's permutations is the substring of s2.
//
// Runtime: 4 ms
// Memory Usage: 5.8 MB
//
bool checkInclusion(char * s1, char * s2){
  int Record[128];
  int Index;
  int Len1;
  int Len2;
  int Start;
  int End;

  //
  // Using sliding window to resolve this question.
  //
  for (Index = 'a'; Index <= 'z'; Index++) {
    Record[Index] = 0;
  }
  Len1 = strlen (s1);
  for (Index = 0; Index < Len1; Index++) {
    Record[s1[Index]]++;
  }
  Len2 = strlen (s2);
  if (Len2 < Len1) {
    return false;
  }

  Start = 0;
  for (End = 0; End < Len1; End++) {
    Record[s2[End]]--;
  }
  if (IsMatch (Record)) {
    return true;
  }

  while (s2[End] != 0) {
    Record[s2[Start++]]++;
    Record[s2[End++]]--;
    if (IsMatch (Record)) {
      return true;
    }
  }
  return false;
}
//
//Example 1:
//
//Input: s1 = "ab", s2 = "eidbaooo"
//Output: true
//Explanation: s2 contains one permutation of s1 ("ba").
//Example 2:
//
//Input: s1 = "ab", s2 = "eidboaoo"
//Output: false
//
void
main (
  void
  )
{

  printf ("checkInclusion is %d\n", checkInclusion ("ab", "eidbaooo"));
  printf ("checkInclusion is %d\n", checkInclusion ("ab", "eidboaoo"));

}
