#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <limits.h>
#include "uthash.h"

typedef struct {
  char  *Str;
  int   Len;
} STR;

typedef struct {
  STR  Strs[100];
  int  Count;
} MagicDictionary;


MagicDictionary* magicDictionaryCreate() {
  MagicDictionary  *Dic;

  Dic = malloc (sizeof (MagicDictionary));
  Dic->Count = 0;
  return Dic;
}

void magicDictionaryBuildDict(MagicDictionary* obj, char ** dictionary, int dictionarySize) {
  int  Index;
  int  Len;

  for (Index = 0; Index < dictionarySize; Index++) {
    Len = strlen (dictionary[Index]);
    obj->Strs[Index].Str = malloc (Len + 1);
    strcpy (obj->Strs[Index].Str, dictionary[Index]);
    obj->Strs[Index].Len = Len;
  }
  obj->Count = dictionarySize;
}

bool magicDictionarySearch(MagicDictionary* obj, char * searchWord) {
  int  Index;
  int  SIndex;
  int  Len;
  int  Diff;

  Len = strlen (searchWord);
  for (Index = 0; Index < obj->Count; Index++) {
    if (Len != obj->Strs[Index].Len) {
      continue;
    }
    Diff = 0;
    for (SIndex = 0; SIndex < Len; SIndex++) {
      if (obj->Strs[Index].Str[SIndex] != searchWord[SIndex]) {
        Diff++;
        if (Diff != 1) {
          break;
        }
      }
    }
    if (Diff == 1) {
      return true;
    }
  }
  return false;
}

void magicDictionaryFree(MagicDictionary* obj) {
  int  Index;

  for (Index = 0; Index < obj->Count; Index++) {
    free (obj->Strs[Index].Str);
  }
  free (obj);
}

/**
 * Your MagicDictionary struct will be instantiated and called as such:
 * MagicDictionary* obj = magicDictionaryCreate();
 * magicDictionaryBuildDict(obj, dictionary, dictionarySize);

 * bool param_2 = magicDictionarySearch(obj, searchWord);

 * magicDictionaryFree(obj);
*/
//
// Runtime: 33 ms
// Memory Usage: 10 MB
//
//
// Design a data structure that is initialized with a list of different words.
// Provided a string, you should determine if you can change exactly one character
// in this string to match any word in the data structure.
//
// Implement the MagicDictionary class:
//
// MagicDictionary() Initializes the object.
// void buildDict(String[] dictionary) Sets the data structure with an array of distinct
// strings dictionary.
// bool search(String searchWord) Returns true if you can change exactly one character in
// searchWord to match any string in the data structure, otherwise returns false.
//
//
// Example 1:
//
// Input
// ["MagicDictionary", "buildDict", "search", "search", "search", "search"]
// [[], [["hello", "leetcode"]], ["hello"], ["hhllo"], ["hell"], ["leetcoded"]]
// Output
// [null, null, false, true, false, false]
//
// Explanation
// MagicDictionary magicDictionary = new MagicDictionary();
// magicDictionary.buildDict(["hello", "leetcode"]);
// magicDictionary.search("hello"); // return False
// magicDictionary.search("hhllo"); // We can change the second 'h' to 'e' to match "hello" so we return True
// magicDictionary.search("hell"); // return False
// magicDictionary.search("leetcoded"); // return False
//


void
main (
  void
  )
{
  char  *Strs[2] = {"hello", "leetcode"};
  MagicDictionary  *Dic;

  Dic = magicDictionaryCreate ();
  magicDictionaryBuildDict (Dic, Strs, 2);
  printf ("magicDictionarySearch is %s\n", magicDictionarySearch (Dic, "hello") ? "True" : "False");
  printf ("magicDictionarySearch is %s\n", magicDictionarySearch (Dic, "hhllo") ? "True" : "False");
  printf ("magicDictionarySearch is %s\n", magicDictionarySearch (Dic, "hell") ? "True" : "False");
  printf ("magicDictionarySearch is %s\n", magicDictionarySearch (Dic, "leetcoded") ? "True" : "False");
  magicDictionaryFree (Dic);
}


