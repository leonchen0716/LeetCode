#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
//
// Given two strings s and t, return true if t is an anagram
// of s, and false otherwise.
//
// Input: s = "anagram", t = "nagaram"
// Output: true
//
// Input: s = "rat", t = "car"
// Output: false
//
bool isAnagram(char * s, char * t){
  //
  // provide an array and the index 0 is 'a' index 1 is 'b'.....
  // and we can put the character count to the array according to array index.
  // and then compare the count in the array. if any of them is different, return false.
  // Otherwise, it is true.
  //
#if 0
  //
  // Runtime: 4 ms
  // Memory Usage: 5.9 MB
  //
  char SRecord[26] = {0};
  char TRecord[26] = {0};
  int  Index;

  while (*s != '\0' && *t != '\0') {
    SRecord[*s -'a']++;
    TRecord[*t -'a']++;
    s++;
    t++;
  }
  if (*s != '\0' || *t != '\0') {
    return false;
  }

  for (Index = 0; Index < 26; Index++) {
    if (SRecord[Index] != TRecord[Index]) {
      return false;
    }
  }
  return true;
#endif
  //
  //Runtime: 0 ms
  //Memory Usage: 6 MB
  //

  //
  // Improve the memory usage to only use one array, add count to array in the first string
  // and sub count to array in the second string. If all the items are 0, it is true.
  // Otherwise, it is false.
  //
  int Record[26] = {0};
  int Index;

  while (*s != '\0' && *t != '\0') {
    Record[*s -'a']++;
    Record[*t -'a']--;
    s++;
    t++;
  }
  if (*s != '\0' || *t != '\0') {
    return false;
  }

  for (Index = 0; Index < 26; Index++) {
    if (Record[Index] != 0) {
      return false;
    }
  }
  return true;
}


int
main (
  void
  )
{

  printf ("Is Anagram ? %d\n", isAnagram ("anagram", "nagaram"));
  printf ("Is Anagram ? %d\n", isAnagram ("rat", "car"));
}



