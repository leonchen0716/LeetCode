#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

#if 0
typedef struct  _Trie   Trie;

struct  _Trie {
  bool  EndofWord;
  Trie  *trie[26];
};


Trie* trieCreate() {

  Trie     *trie;

  trie = calloc (1, sizeof (Trie));
  return trie;

}

void trieInsert(Trie* obj, char * word) {

  while (*word != 0) {
    if (obj->trie[*word - 'a'] == NULL) {
      obj->trie[*word - 'a'] = calloc (1, sizeof (Trie));
    }
    obj = obj->trie[*word - 'a'];
    word++;
  }
  obj->EndofWord = true;
}

bool trieSearch(Trie* obj, char * word, int Len) {

  while (Len != 0) {
    if (obj->trie[*word - 'a'] == NULL) {
      return false;
    }
    obj = obj->trie[*word - 'a'];
    word++;
    Len--;
  }
  return obj->EndofWord;
}

void trieFree(Trie* obj) {
  int    Index;

  for (Index = 0; Index < 26; Index++) {
    if (obj->trie[Index] != NULL) {
      trieFree (obj->trie[Index]);
    }
  }
  free (obj);
}
//
// In English, we have a concept called root, which can be followed by some other word
// to form another longer word - let's call this word successor. For example, when the
// root "an" is followed by the successor word "other", we can form a new word "another".
//
// Given a dictionary consisting of many roots and a sentence consisting of words separated
// by spaces, replace all the successors in the sentence with the root forming it. If a successor
// can be replaced by more than one root, replace it with the root that has the shortest length.
//
// Return the sentence after the replacement.
//
// Runtime: 76 ms
// Memory Usage: 39.7 MB
//
char * replaceWords(char ** dictionary, int dictionarySize, char * sentence){
  int  Index;
  Trie *trie;
  char *NewSentence;
  char *Dest;
  int  Start;
  int  End;

  //
  // Using TRIE (prefix tree to find word).
  // 1. Add all of the string in dictionary to TRIE.
  // 2. Allocate memory fro returned string.
  // 3. Find the shorted matched string in dictionary.
  //    If found, copy the word the new stence.
  //    If not found, copy the original word to new sentence.
  // Note: string is a constant data in array so we need allocate a new stence
  //       for return sentence. cannot use original sentence directly.
  //


  //
  // There are many redundant search and cause the performance is very bad.
  // Try to rewrite the code.
  //
  trie = trieCreate ();

  for (Index = 0; Index < dictionarySize; Index++) {
    trieInsert (trie, dictionary[Index]);
  }
  NewSentence  = malloc (strlen (sentence) + 1);
  Dest = NewSentence;
  Start = 0;
  End   = 0;
  while (true) {
    if (sentence[End] == ' ' || sentence[End] == 0) {
      memcpy (Dest, sentence + Start, End - Start + 1);
      Dest += (End - Start + 1);
      if (sentence[End] == 0) {
        break;
      }
      End += 1;
      Start = End;
    } else if (trieSearch (trie, sentence + Start, End - Start + 1)) {
      memcpy (Dest, sentence + Start, End - Start + 1);
      Dest += (End - Start + 1);
      while (sentence[End] != ' ' && sentence[End] != 0) {
        End++;
      }
      *(Dest++) = sentence[End];
      if (sentence[End] == 0) {
        break;
      }
      End += 1;
      Start = End;
    } else {
      End++;
    }
  }
  trieFree (trie);
  return NewSentence;
}

#endif

#if 1
typedef struct  _TRIE   TRIE;

struct  _TRIE {
  bool  EndofWord;
  TRIE  *trie[26];
};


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

int trieSearch(TRIE* obj, char  *word) {
  char *Start;
  char *End;

  Start = word;
  End   = word;
  while (*End != 0 && *End != 0x20) {
    if (obj->trie[*End - 'a'] == NULL) {
      while (*End != 0 && *End != 0x20) {
        End++;
      }
      break;
    }
    obj = obj->trie[*End - 'a'];
    if (obj->EndofWord) {
      return End - Start + 1;
    }
    End++;

  }
  return End - Start;
}

void trieFree(TRIE* obj) {
  int    Index;

  for (Index = 0; Index < 26; Index++) {
    if (obj->trie[Index] != NULL) {
      trieFree (obj->trie[Index]);
    }
  }
  free (obj);
}
//
// In English, we have a concept called root, which can be followed by some other word
// to form another longer word - let's call this word successor. For example, when the
// root "an" is followed by the successor word "other", we can form a new word "another".
//
// Given a dictionary consisting of many roots and a sentence consisting of words separated
// by spaces, replace all the successors in the sentence with the root forming it. If a successor
// can be replaced by more than one root, replace it with the root that has the shortest length.
//
// Return the sentence after the replacement.
//
// Runtime: 40 ms
// Memory Usage: 39.6 MB
//
char * replaceWords(char ** dictionary, int dictionarySize, char * sentence){
  int  Index;
  TRIE *trie;
  char *NewSentence;
  char *Dest;
  int  Start;
  int  Len;

  //
  // Using TRIE (prefix tree to find word).
  // 1. Add all of the string in dictionary to TRIE.
  // 2. Allocate memory fro returned string.
  // 3. Find the shorted matched string in dictionary.
  //    If found, copy the word the new stence.
  //    If not found, copy the original word to new sentence.
  // Note: string is a constant data in array so we need allocate a new stence
  //       for return sentence. cannot use original sentence directly.
  //

  //
  // There are many redundant search and cause the performance is very bad.
  // Try to rewrite the code.
  //
  trie = trieCreate ();

  for (Index = 0; Index < dictionarySize; Index++) {
    trieInsert (trie, dictionary[Index]);
  }
  NewSentence  = malloc (strlen (sentence) + 1);
  Dest = NewSentence;
  Start = 0;
  while (true) {
    Len = trieSearch (trie, sentence + Start);
    memcpy (Dest, sentence + Start, Len);
    Start += Len;
    Dest += Len;
    while (sentence[Start] != 0 && sentence[Start] != 0x20) {
      Start++;
    }
    *(Dest++) = sentence[Start];
    if (sentence[Start] == 0) {
      break;
    }
    Start++;
  }
  trieFree (trie);
  return NewSentence;
}
#endif

//
// Example 1:
//
// Input: dictionary = ["cat","bat","rat"], sentence = "the cattle was rattled by the battery"
// Output: "the cat was rat by the bat"
// Example 2:
//
// Input: dictionary = ["a","b","c"], sentence = "aadsfasf absbs bbab cadsfafs"
// Output: "a a b c"
//
void
main (
  void
  )
{
  char *Dic1[3] = {"cat","bat","rat"};
  char *Dic2[3] = {"a","b","c"};


  printf ("The count of palindrome is \"%s\"\n", replaceWords (Dic1, 3, "the cattle was rattled by the battery"));
  printf ("The count of palindrome is \"%s\"\n", replaceWords (Dic2, 3, "aadsfasf absbs bbab cadsfafs"));
}

