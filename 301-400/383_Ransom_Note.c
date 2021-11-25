#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
//
// Given two stings ransomNote and magazine, return true if ransomNote
// can be constructed from magazine and false otherwise.
//
// Each letter in magazine can only be used once in ransomNote.
//
// Runtime: 0 ms
// Memory Usage: 6.7 MB
//
bool canConstruct(char * ransomNote, char * magazine){
  int  Record[128];
  int  Index;

  //
  // using bucket sort to improve performance.
  //
  for (Index = 'a'; Index <= 'z'; Index++) {
    Record[Index] = 0;
  }
  for (Index = 0; magazine[Index] != 0; Index++) {
    Record[magazine[Index]]++;
  }
  for (Index = 0; ransomNote[Index] != 0; Index++) {
    Record[ransomNote[Index]]--;
  }
  for (Index = 'a'; Index <= 'z'; Index++) {
    if (Record[Index] < 0) {
      return false;
    }
  }
  return true;
}
//
//Input: ransomNote = "a", magazine = "b"
//Output: false
//Example 2:
//
//Input: ransomNote = "aa", magazine = "ab"
//Output: false
//Example 3:
//
//Input: ransomNote = "aa", magazine = "aab"
//Output: true
//

void
main (
  void
  )
{
  printf ("canConstruct ? %d\n", canConstruct ("a", "b"));
  printf ("canConstruct ? %d\n", canConstruct ("aa", "ab"));
  printf ("canConstruct ? %d\n", canConstruct ("aa", "aab"));
}



