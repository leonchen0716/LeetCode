#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

//
// Given two strings s and t, determine if they are isomorphic.
//
// Two strings s and t are isomorphic if the characters in s can be replaced to get t.
//
// All occurrences of a character must be replaced with another character while preserving the order
// of characters. No two characters may map to the same character, but a character may map to itself.
//
// Input: s = "egg", t = "add"
// Output: true
//
// Input: s = "foo", t = "bar"
// Output: false
//
// Input: s = "paper", t = "title"
// Output: true
//
// Runtime: 0 ms
// Memory Usage: 6 MB
//
bool isIsomorphic(char * s, char * t){
#if 0
  char RecordS[256] = {0};
  char RecordT[256] = {0};

  while (*s != 0) {
    if (RecordS[*s] == 0 && RecordT[*t] == 0) {
      RecordS[*s] = *t;
      RecordT[*t] = *s;
    } else if (RecordS[*s] != *t || RecordT[*t] != *s) {
      return false;
    }
    s++;
    t++;
  }
  return true;
#endif
  char MapS[128] = {0};
  char MapT[128] = {0};

  if (t == NULL || s == NULL) {
    return false;
  }
  while (s != NULL && t != NULL && *s != 0 && *t != 0) {
    if (MapS[*s] == 0 && MapT[*t] == 0) {
      MapS[*s] = *t;
      MapT[*t] = *s;
    } else if (MapS[*s] != *t || MapT[*t] != *s) {
      return false;
    }
    s++;
    t++;
  }
  return true;
}


void
main (
  void
  )
{
  printf ("isIsomorphic %d\n", isIsomorphic ("egg", "add"));
  printf ("isIsomorphic %d\n", isIsomorphic ("foo", "bar"));
  printf ("isIsomorphic %d\n", isIsomorphic ("paper", "title"));
  printf ("isIsomorphic %d\n", isIsomorphic ("badc", "baba"));

}