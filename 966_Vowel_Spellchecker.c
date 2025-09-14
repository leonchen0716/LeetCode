#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

PrintTwoDimensionalArray (int ** matrix, int matrixSize, int matrixColSize) {

  int Row;
  int Col;

  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixColSize; Col++) {
       printf ("  %3d", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");

}

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

void
PrintStrings (char **matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %s", matrix[Row]);
  }
  printf ("\n");
}

typedef struct  _TRIE   TRIE;

struct  _TRIE {
  bool  EndofWord;
  int   Index;
  TRIE  *trie[52];
};

TRIE* trieCreate() {

  TRIE     *trie;

  trie = calloc (1, sizeof (TRIE));
  return trie;

}

void AddToTrie(TRIE* obj, char *word, int Index) {
  int  Next;

  while (*word != 0) {
    Next = *word >= 'a' ? *word - 'a' + 26 : *word - 'A';
    if (obj->trie[Next] == NULL) {
      obj->trie[Next] = calloc (1, sizeof (TRIE));
    }
    obj = obj->trie[Next];
    word++;
  }
  //
  // May have same word in word list so only need add first one.
  //
  if (!obj->EndofWord) {
    obj->EndofWord = true;
    obj->Index     = Index;
  }
}

void trieSearch(TRIE* obj, char  *word, int *Index) {
  int    Next;
  if (*word == 0) {
    if (obj->EndofWord) {
      *Index = obj->Index;
    }
    return;
  }
  Next = *word >= 'a' ? *word - 'a' + 26 : *word - 'A';
  if (obj->trie[Next] != NULL) {
    trieSearch (obj->trie[Next], word + 1, Index);
  }
  return;
}

void trieSearch2(TRIE* obj, char  *word, int *Index) {
  int    Next;
  if (*word == 0) {
    if (obj->EndofWord) {
    }
    if (obj->EndofWord && *Index > obj->Index) {
      *Index = obj->Index;
    }
    return;

  }
  Next = *word >= 'a' ? *word - 'a' : *word - 'A';
  if (obj->trie[Next] != NULL) {
    trieSearch2 (obj->trie[Next], word + 1, Index);
  }
  Next += 26;
  if (obj->trie[Next] != NULL) {
    trieSearch2 (obj->trie[Next], word + 1, Index);
  }
  return;
}

bool IsVowel (char  C) {
  if (C == 'A' || C == 'E' || C == 'I' || C == 'O' || C == 'U' ||
      C == 'a' || C == 'e' || C == 'i' || C == 'o' || C == 'u') {
     return true;
  }
  return false;
}

void trieSearch3(TRIE* obj, char  *word, int *Index) {
  int    Next;
  char   *Vowels = "AEIOUaeiou";

  if (*word == 0) {
    if (obj->EndofWord && *Index > obj->Index) {
      *Index = obj->Index;
    }
    return;

  }
  if (IsVowel (*word)) {
    for (int i = 0; i < 10; i++) {
      Next = Vowels[i] >= 'a' ? Vowels[i] - 'a' + 26 : Vowels[i] - 'A';
      if (obj->trie[Next] != NULL) {
        trieSearch3 (obj->trie[Next], word + 1, Index);
      }
    }
  } else {
    Next = *word >= 'a' ? *word - 'a' : *word - 'A';
    if (obj->trie[Next] != NULL) {
      trieSearch3 (obj->trie[Next], word + 1, Index);
    }
    Next += 26;
    if (obj->trie[Next] != NULL) {
      trieSearch3 (obj->trie[Next], word + 1, Index);
    }
  }

  return;
}

void FreeTrie(TRIE* obj) {

  for (int i = 0; i < 52; i++) {
    if (obj->trie[i] != NULL) {
      FreeTrie (obj->trie[i]);
    }
  }
  free (obj);
}

//
// Given a wordlist, we want to implement a spellchecker that converts a query word into a correct word.
//
// For a given query word, the spell checker handles two categories of spelling mistakes:
//
// Capitalization: If the query matches a word in the wordlist (case-insensitive), then the query word is
//   returned with the same case as the case in the wordlist.
// Example: wordlist = ["yellow"], query = "YellOw": correct = "yellow"
// Example: wordlist = ["Yellow"], query = "yellow": correct = "Yellow"
// Example: wordlist = ["yellow"], query = "yellow": correct = "yellow"
// Vowel Errors: If after replacing the vowels ('a', 'e', 'i', 'o', 'u') of the query word with any vowel individually,
//   it matches a word in the wordlist (case-insensitive), then the query word is returned with the same case as the
//   match in the wordlist.
// Example: wordlist = ["YellOw"], query = "yollow": correct = "YellOw"
// Example: wordlist = ["YellOw"], query = "yeellow": correct = "" (no match)
// Example: wordlist = ["YellOw"], query = "yllw": correct = "" (no match)
// In addition, the spell checker operates under the following precedence rules:
//
// When the query exactly matches a word in the wordlist (case-sensitive), you should return the same word back.
// When the query matches a word up to capitlization, you should return the first such match in the wordlist.
// When the query matches a word up to vowel errors, you should return the first such match in the wordlist.
// If the query has no matches in the wordlist, you should return the empty string.
// Given some queries, return a list of words answer, where answer[i] is the correct word for query = queries[i].
//
// Constraints:
//
// 1 <= wordlist.length, queries.length <= 5000
// 1 <= wordlist[i].length, queries[i].length <= 7
// wordlist[i] and queries[i] consist only of only English letters.
//
// Runtime  58    ms  Beats  100.00%
// Memory   67.95 MB  Beats  100.00%
//
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
char** spellchecker(char** wordlist, int wordlistSize, char** queries, int queriesSize, int* returnSize) {
  char  **Result;
  TRIE  *Trie;
  int   Index;

  //
  // Using TRIE to resolve this problem:
  // Compare with normal TRIE, we use EndofWord to record last word.
  // This problem need to find the first match word so we add the index of the word in word list.
  // If we find multiple match cases, we can choose the smallest index word.
  //
  // NOTE: I expect every word in the wordlist is unique. But test case 54 has 2 "aay" in the
  // word list. We need have method to only add first matched word to TRIE.
  // Enhance the AddToTrie () to only add first matched word to make this case also can work.
  //
  Trie = trieCreate ();
  for (int i = 0; i < wordlistSize; i++) {
    AddToTrie (Trie, wordlist[i], i);
  }

  Result = malloc (queriesSize * sizeof (char **));
  for (int i = 0; i < queriesSize; i++) {
    Index = INT_MAX;
    trieSearch (Trie, queries[i], &Index);
    if (Index == INT_MAX) {
      trieSearch2 (Trie, queries[i], &Index);
    }
    if (Index == INT_MAX) {
      trieSearch3 (Trie, queries[i], &Index);
    }
    if (Index == INT_MAX) {
      Result[i] = calloc (1, sizeof (char));
    } else {
      Result[i] = calloc (strlen (wordlist[Index]) + 1, sizeof (char));
      strcpy (Result[i], wordlist[Index]);
    }

  }
  FreeTrie (Trie);

  *returnSize = queriesSize;
  return Result;
}

bool CompareStrings (char **Result, int ResultSize, char  **Result1,  int Result1Size) {

  if (ResultSize != Result1Size) {
    return false;
  }
  for (int i = 0; i < ResultSize; i++) {
    if (strcmp (Result[i], Result1[i]) != 0) {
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
  char         *wordlist1[] = {"KiTe","kite","hare","Hare"};
  char         *wordlist2[] = {"yellow"};
  char         *queries1[] = {"kite","Kite","KiTe","Hare","HARE","Hear","hear","keti","keet","keto"};
  char         *queries2[] = {"YellOw"};
  char         *Expeted1[] = {"kite","KiTe","KiTe","Hare","hare","","","KiTe","","KiTe"};
  char         *Expeted2[] = {"yellow"};
  char          **Result;
  int          WordSize;
  int          QuerySize;
  int          Size;
  //
  // Example 1:
  //
  // Input: wordlist = ["KiTe","kite","hare","Hare"], queries = ["kite","Kite","KiTe","Hare","HARE","Hear","hear","keti","keet","keto"]
  // Output: ["kite","KiTe","KiTe","Hare","hare","","","KiTe","","KiTe"]
  // Example 2:
  //
  // Input: wordlist = ["yellow"], queries = ["YellOw"]
  // Output: ["yellow"]
  //
  printf ("\n\n");

  WordSize = sizeof (wordlist1) / sizeof (char *);
  QuerySize = sizeof (queries1) / sizeof (char *);
  Result = spellchecker (wordlist1, WordSize, queries1, QuerySize, &Size);
  printf ("The size is %d\n", Size);
  PrintStrings (Result, Size);
  if (CompareStrings (Result, Size, Expeted1, sizeof (Expeted1) / sizeof (char *))) {
    printf ("The test reuslt is passed.\n");
  } else {
    printf ("The test reuslt is failed.\n");
  }

  WordSize = sizeof (wordlist2) / sizeof (char *);
  QuerySize = sizeof (queries2) / sizeof (char *);

  Result = spellchecker (wordlist2, WordSize, queries2, QuerySize, &Size);
  printf ("The size is %d\n", Size);
  PrintStrings (Result, Size);
  if (CompareStrings (Result, Size, Expeted2, sizeof (Expeted2) / sizeof (char *))) {
    printf ("The test reuslt is passed.\n");
  } else {
    printf ("The test reuslt is failed.\n");
  }

  return 0;
}