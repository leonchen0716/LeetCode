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



typedef struct  _TRIE   TRIE;


struct  _TRIE {
  bool  EndofWord;
  TRIE  *trie[26];
};

typedef struct _INFO {
  char  *Word;
  int   Len;
} INFO;

TRIE* trieCreate() {

  TRIE     *trie;

  trie = calloc (1, sizeof (TRIE));
  return trie;

}

void trieInsert(TRIE* obj, char * word) {

  while (*word != 0) {
    if (obj->trie[*word - 'a'] == NULL) {
      obj->trie[*word - 'a'] = calloc (1, sizeof (TRIE));
    }
    obj = obj->trie[*word - 'a'];
    word++;
  }
  obj->EndofWord = true;
}

bool trieSearch(TRIE* obj, char  *word) {
  int Count;

  Count = 0;
  while (*word != 0) {
    if (obj->trie[*word - 'a'] == NULL) {
      return false;
    }
    obj = obj->trie[*word - 'a'];
    word++;
  }
  return obj->EndofWord;
}

//
// Quick sort for dobule pointer example
//
// Sort the information according to len for shor to long.
// if the len is the same, large lexicographical is first.
//
int cmp2(const void *a, const void *b)
{
 int  Index;
 INFO *A = (INFO *)a;
 INFO *B = (INFO *)b;

 if (A->Len != B->Len) {
   return A->Len - B->Len;
 }

 Index = 0;
 while (A->Word[Index] == B->Word[Index]) {
   if (A->Word[Index] == 0) {
     return 0;
   }
   Index++;
 }
 return B->Word[Index] - A->Word[Index];
}

void
PrintArray (INFO *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %s", matrix[Row].Word);
  }
  printf ("\n");
}

void
PrintStringArray (char **matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %s\n", matrix[Row]);
  }
  printf ("\n");
}

//
// Given an array of strings words representing an English Dictionary,
// return the longest word in words that can be built one character at a
// time by other words in words.
//
// If there is more than one possible answer, return the longest word with
// the smallest lexicographical order. If there is no answer, return the
// empty string.
//
// Runtime: 50 ms
// Memory Usage: 15.9 MB
//
char * longestWord(char ** words, int wordsSize){
  INFO   *Info;
  int    Index;
  TRIE   *Trie;
  char   *RetStr;
  char   BackupChar;

  //
  // Using TRIE to design this function.
  //
//  PrintStringArray (words, wordsSize);

  Info = malloc (wordsSize * sizeof (INFO));
  for (Index = 0; Index < wordsSize; Index++) {
    Info[Index].Word = words[Index];
    Info[Index].Len  = strlen (words[Index]);
  }
  qsort(Info, wordsSize, sizeof(INFO), cmp2);
//  PrintArray (Info, wordsSize);
  Trie = trieCreate ();
  RetStr = "";

  for (Index = 0; Index < wordsSize; Index++) {
    BackupChar = Info[Index].Word[Info[Index].Len - 1];
    Info[Index].Word[Info[Index].Len - 1] = 0;
    if (Info[Index].Len == 1 || trieSearch (Trie, Info[Index].Word)) {
      Info[Index].Word[Info[Index].Len - 1] = BackupChar;
      RetStr = Info[Index].Word;
      trieInsert (Trie, Info[Index].Word);
    }
    Info[Index].Word[Info[Index].Len - 1] = BackupChar;
  }
  return RetStr;
}



//
// Example 1:
//
// Input: words = ["w","wo","wor","worl","world"]
// Output: "world"
// Explanation: The word "world" can be built one character at a time by "w", "wo", "wor", and "worl".
// Example 2:
//
// Input: words = ["a","banana","app","appl","ap","apply","apple"]
// Output: "apple"
// Explanation: Both "apply" and "apple" can be built from other words in the dictionary. However, "apple"
// is lexicographically smaller than "apply".
//
void
main (
  void
  )
{
  char *Words1[] = {"w","wo","wor","worl","world"};
  char *Words2[] = {"a","banana","app","appl","ap","apply","apple"};
  char *Words3[] = {"yo","ew","fc","zrc","yodn","fcm","qm","qmo","fcmz","z","ewq","yod","ewqz","y"};
  char *Words4[] = {"ogz","eyj","e","ey","hmn","v","hm","ogznkb","ogzn","hmnm","eyjuo","vuq","ogznk","og","eyjuoi","d"};

  printf ("longestWord is %s\n", longestWord (Words1, 5));
  printf ("longestWord is %s\n", longestWord (Words2, 7));
  printf ("longestWord is %s\n", longestWord (Words3, 14)); // yodn
  printf ("longestWord is %s\n", longestWord (Words4, 16)); // eyj
}


