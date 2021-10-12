#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

void
PrintArray (char *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("%c.%c   ", Row +'a', matrix[Row]);
  }
  printf ("\n");
}

//
//
// Given a pattern and a string s, find if s follows the same pattern.
//
// Here follow means a full match, such that there is a bijection between a letter in pattern and a non-empty word in s.
//
// Input: pattern = "abba", s = "dog cat cat dog"
// Output: true
//
// Input: pattern = "abba", s = "dog cat cat fish"
// Output: false
//
// Input: pattern = "aaaa", s = "dog cat cat dog"
// Output: false
//
// Input: pattern = "aaaa", s = "dog cat cat dog"
// Output: false
//
// Runtime: 3 ms
// Memory Usage: 5.5 MB
//
bool wordPattern(char * pattern, char * s){
  int  IndexP;
  int  Index;
  int  Index2;
  int  Index3;
  int  Start;
  int  Map[26];
  int  PaternLen;

  //
  // I think should use hash table to implement this code again.
  // Trie should be the better way. Find any new pattern maps to word.
  // check if the word is whether in the trie.
  //
  PaternLen = strlen (pattern);
  for (Index = 0; Index < 26; Index++) {
    Map[Index] = -1;
  }
  Index = 0;
  for (IndexP = 0; IndexP < PaternLen; IndexP++) {
    Start = Index;
    if (Map[pattern[IndexP] - 'a'] == -1) {
      for (Index3 = 0; Index3 < 26; Index3++) {
        if (Map[Index3] == -1) {
          continue;
        }
        for (Index = Start, Index2 = Map[Index3]; s[Index] != 0 && s[Index] != 0x20; Index++, Index2++) {
          if (s[Index] != s[Index2]) {
            break;
          }
        }
        if ((s[Index] == 0 || s[Index] == 0x20) && s[Index2] == 0x20) {
          return false;
        }
      }

      Map[pattern[IndexP] - 'a'] = Start;
      for (Index = Start; s[Index] != 0 && s[Index] != 0x20; Index++);
    } else {
      for (Index = Start, Index2 = Map[pattern[IndexP] - 'a']; s[Index] != 0 && s[Index] != 0x20; Index++, Index2++) {
        if (s[Index] != s[Index2]) {
          return false;
        }
      }
    }
    if (s[Index] == 0x20) {
      Index++;
    }
    if (s[Index] == 0) {
      IndexP++;
      break;
    }
  }
  if (IndexP != PaternLen || s[Index] != 0) {
    return false;
  }
  return true;
}


void
main (
  void
  )
{
//
// Input: pattern = "abba", s = "dog cat cat dog"
// Output: true
//
// Input: pattern = "abba", s = "dog cat cat fish"
// Output: false
//
// Input: pattern = "aaaa", s = "dog cat cat dog"
// Output: false
//
// Input: pattern = "aaaa", s = "dog cat cat dog"
// Output: false
//

  printf ("Is word pattern ? %d\n", wordPattern  ("abba", "dog cat cat dog"));
  printf ("Is word pattern ? %d\n", wordPattern  ("abba", "dog cat cat fish"));
  printf ("Is word pattern ? %d\n", wordPattern  ("aaaa", "dog cat cat dog"));
  printf ("Is word pattern ? %d\n", wordPattern  ("aaaa", "dog cat cat dog"));
  printf ("Is word pattern ? %d\n", wordPattern ("abba", "dog dog dog dog"));
  printf ("Is word pattern ? %d\n", wordPattern ("aaa", "aa aa aa aa"));

}



