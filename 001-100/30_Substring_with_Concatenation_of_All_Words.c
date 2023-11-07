#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>


//
// First version of code, can do some optimization.
// 1. Reduce unnecessary compare.
// 2. Reduce memory usage by not allocate whole string for result
//
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
//int* findSubstring(char * s, char ** words, int wordsSize, int* returnSize){
//  int   *RecordSameWord;
//  bool  *RecordFlag;
//  int   Index1;
//  int   Index2;
//  int   Index;
//  int   WordLen;
//  int   StringLen;
//  int   Column;
//  int   Row;
//  bool  **Dp;
//  int   EndOfSearch;
//  int   *Result;
//  int   ResultCount;
//
//
//  *returnSize = 0;
//  if (wordsSize == 0) {
//    return NULL;
//  }
//  WordLen = strlen (words[0]);
//  StringLen = strlen (s);
//  if (StringLen < WordLen) {
//    return NULL;
//  }
//
//  //
//  // Record the same word in words first.
//  //
//  RecordSameWord = (int *)malloc (wordsSize * sizeof (int));
//  memset (RecordSameWord, 0, wordsSize * sizeof (int));
//  if (wordsSize >= 2) {
//    for (Index1 = 0; Index1 < wordsSize - 1; Index1++) {
//      for (Index2 = Index1 + 1; Index2 < wordsSize; Index2++) {
//        if (memcmp (words[Index1], words[Index2], WordLen) == 0) {
//          RecordSameWord[Index1] = Index2;
//          break;
//        }
//      }
//    }
//  }
//  //
//  // Uisng dynmaic programing method to save the compare result first
//  //
//  //
//  // 1. Initial DP two dimensional array
//  //
//  Column = StringLen - WordLen + 1;
//  Row = wordsSize + 1;
//  Dp = (bool **) malloc (Column * sizeof (bool *));
//  for(Index1 = 0; Index1 < Column; Index1++) {
//    Dp[Index1] = (bool *) malloc (Row);
//    memset (Dp[Index1], 0, Row);
//  }
//  //
//  // For colum, is the every start address of string
//  // For Row, inidcates the address whether matchs the word in words
//  //          the last item in the Row indicates having any matched word.
//  //
//  for (Index1 = 0; Index1 < Column; Index1++) {
//    for (Index2 = 0; Index2 < wordsSize; Index2++) {
//      if (memcmp (&s[Index1], words[Index2], WordLen) == 0) {
//         Dp[Index1][Index2] = true;
//         while (RecordSameWord[Index2] != 0) {
//           Index2 = RecordSameWord[Index2];
//           Dp[Index1][Index2] = true;
//         }
//         Dp[Index1][wordsSize] = true;
//         break;
//      }
//    }
//  }
//  RecordFlag = (bool *)malloc (wordsSize * sizeof (bool));
//  memset (RecordFlag, 0, wordsSize * sizeof (bool));
//  EndOfSearch = StringLen + 1 - WordLen * wordsSize;
//  Result = (int *)malloc (StringLen * sizeof (int));
//  ResultCount = 0;
//  for (Index1 = 0; Index1 < EndOfSearch; Index1++) {
//    for (Index2 = 0; Index2 < wordsSize; Index2++) {
//      if (!Dp[Index1 + Index2 * WordLen][wordsSize]) {
//        break;
//      }
//    }
//    if (Index2 == wordsSize) {
//      for (Index2 = 0; Index2 < wordsSize; Index2++) {
//        for (Index = 0; Index < wordsSize; Index++) {
//          if (Dp[Index1 + Index2 * WordLen][Index] && !RecordFlag[Index]) {
//            RecordFlag[Index] = true;
//            break;
//          }
//        }
//        if (Index == wordsSize) {
//          memset (RecordFlag, 0, wordsSize * sizeof (bool));
//          break;
//        }
//      }
//      if (Index2 == wordsSize) {
//        Result[ResultCount++] = Index1;
//      }
//      memset (RecordFlag, 0, wordsSize * sizeof (bool));
//    }
//  }
//  *returnSize = ResultCount;
//  free (RecordSameWord);
//  free (RecordFlag);
//  for(Index = 0; Index < Column; Index++) {
//    free (Dp[Index]);
//  }
//  free (Dp);
//  return Result;
//}
#if 0
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* findSubstring(char * s, char ** words, int wordsSize, int* returnSize){
  int   *RecordSameWord;
  bool  *RecordFlag;
  int   Index1;
  int   Index2;
  int   Index;
  int   WordLen;
  int   StringLen;
  int   Column;
  int   Row;
  bool  **Dp;
  int   EndOfSearch;
  int   *Result;
  int   ResultCount;
  int   BaseSize;


  *returnSize = 0;
  if (wordsSize == 0) {
    return NULL;
  }
  WordLen = strlen (words[0]);
  StringLen = strlen (s);
  if (StringLen < WordLen) {
    return NULL;
  }

  //
  // Record the same word in words first.
  //
  RecordSameWord = (int *)malloc (wordsSize * sizeof (int));
  memset (RecordSameWord, 0, wordsSize * sizeof (int));
  if (wordsSize >= 2) {
    for (Index1 = 0; Index1 < wordsSize - 1; Index1++) {
      for (Index2 = Index1 + 1; Index2 < wordsSize; Index2++) {
        if (memcmp (words[Index1], words[Index2], WordLen) == 0) {
          RecordSameWord[Index1] = Index2;
          break;
        }
      }
    }
  }
  //
  // Uisng dynmaic programing method to save the compare result first
  //
  //
  // 1. Initial DP two dimensional array
  //
  Column = StringLen - WordLen + 1;
  Row = wordsSize + 1;
  Dp = (bool **) malloc (Column * sizeof (bool *));
  for(Index1 = 0; Index1 < Column; Index1++) {
    Dp[Index1] = (bool *) malloc (Row);
    memset (Dp[Index1], 0, Row);
  }
  //
  // For colum, is the every start address of string
  // For Row, inidcates the address whether matchs the word in words
  //          the last item in the Row indicates having any matched word.
  //
  for (Index1 = 0; Index1 < Column; Index1++) {
    for (Index2 = 0; Index2 < wordsSize; Index2++) {
      if (memcmp (&s[Index1], words[Index2], WordLen) == 0) {
         Dp[Index1][Index2] = true;
         while (RecordSameWord[Index2] != 0) {
           Index2 = RecordSameWord[Index2];
           Dp[Index1][Index2] = true;
         }
         Dp[Index1][wordsSize] = true;
         break;
      }
    }
  }
  RecordFlag = (bool *)malloc (wordsSize * sizeof (bool));
  memset (RecordFlag, 0, wordsSize * sizeof (bool));
  EndOfSearch = StringLen + 1 - WordLen * wordsSize;
  BaseSize = 0x10;
  Result = (int *)malloc (BaseSize * sizeof (int));
  ResultCount = 0;
  for (Index1 = 0; Index1 < EndOfSearch; Index1++) {
    for (Index2 = 0; Index2 < wordsSize; Index2++) {
      if (!Dp[Index1 + Index2 * WordLen][wordsSize]) {
        break;
      }
    }
    if (Index2 == wordsSize) {
      for (Index2 = 0; Index2 < wordsSize; Index2++) {
        for (Index = 0; Index < wordsSize; Index++) {
          if (Dp[Index1 + Index2 * WordLen][Index] && !RecordFlag[Index]) {
            RecordFlag[Index] = true;
            break;
          }
        }
        if (Index == wordsSize) {
          memset (RecordFlag, 0, wordsSize * sizeof (bool));
          break;
        }
      }
      if (Index2 == wordsSize) {
			  if (ResultCount == BaseSize) {
			  	BaseSize *= 2;
			  	Result = (int*)realloc(Result, BaseSize * sizeof(int));
			  }
        Result[ResultCount++] = Index1;
        memset (RecordFlag, 0, wordsSize * sizeof (bool));
      }
    }
  }
  *returnSize = ResultCount;
  free (RecordSameWord);
  free (RecordFlag);
  for(Index = 0; Index < Column; Index++) {
    free (Dp[Index]);
  }
  free (Dp);
  return Result;

//  for (Index1 = 0; Index1 < WordLen; Index1++) {
//    for (Index2 = Index1; Index2 < EndOfSearch; Index2 += WordLen) {
//      for (Index = 0; Index < wordsSize; Index++) {
//        if (!Dp[Index2 + Index * WordLen][wordsSize]) {
//          Index2 = Index2 + (Index + wordsSize) * WordLen;
//          break;
//        }
//      }
//    }
//  }
}
#endif
#if 1

#define OFFSET_OF(TYPE, Field) ((int) &(((TYPE *)0)->Field))

typedef struct  _Trie   TRIE;

struct  _Trie {
  bool  EndofWord;
  int   Size;
  int   LastUses;
  int   *Buffer;
  TRIE  *trie[26];
};

typedef struct {
  int   **FoundIndex;
  int   Size;
  int   LastUses;
} FOUND_INDEX;

TRIE* trieCreate() {
  TRIE     *trie;

  trie = calloc (1, sizeof (TRIE));
  return trie;

}

void trieInsert(TRIE* obj, char * word, int Index, int WordSize) {

  while (*word != 0) {
    if (obj->trie[*word - 'a'] == NULL) {
      obj->trie[*word - 'a'] = calloc (1, sizeof (TRIE));
    }
    obj = obj->trie[*word - 'a'];
    word++;
  }
  if (obj->Size == 0) {
    obj->Buffer = malloc (sizeof (int) * WordSize);
    obj->Buffer[0] = Index;
    obj->Size = 1;
  } else {
//    obj->Buffer = realloc(obj->Buffer, (obj->Size + 1) * sizeof (int));
    obj->Buffer[obj->Size] = Index;
    obj->Size++;
  }
  obj->EndofWord = true;
}


bool TrieFind (TRIE* obj, char *Str, int Len, int TotalLen, bool *Record, FOUND_INDEX *FoundIndex) {
  int  Index;
  TRIE  * Trie;
  int  Count;
  int  *LastUses;

  Index = 0;
  while (Index < TotalLen) {
    Count = 0;
    Trie  = obj;
    while (true) {
      if (Trie->trie[Str[Index] - 'a'] == NULL) {
        return false;
      }
      Count++;
      if (Count == Len && Trie->trie[Str[Index] - 'a']->EndofWord) {

        LastUses = (int *)((char *)Trie->trie[Str[Index] - 'a'] + OFFSET_OF (TRIE, LastUses));
        if (*LastUses == 0) {
          FoundIndex->FoundIndex[FoundIndex->LastUses] = LastUses;
          FoundIndex->LastUses++;
        }
        if (Trie->trie[Str[Index] - 'a']->Size == *LastUses) {
          return false;
        } else {
          Record[Trie->trie[Str[Index] - 'a']->Buffer[*LastUses]] = true;
          (*LastUses)++;
          Index++;
          break;
        }
      }
      Trie = Trie->trie[Str[Index] - 'a'];
      Index++;
    }
  }
  return true;
}

void trieFree(TRIE* obj) {
  int    Index;

  for (Index = 0; Index < 26; Index++) {
    if (obj->trie[Index] != NULL) {
      trieFree (obj->trie[Index]);
    }
  }
  if (obj->Buffer != NULL) {
    free (obj->Buffer);
  }
  free (obj);
}

void
ClearLastUses (FOUND_INDEX *FoundIndex) {
  int Index;

  for (Index = 0; Index < FoundIndex->LastUses; Index++) {
    *FoundIndex->FoundIndex[Index] = 0;
  }
  FoundIndex->LastUses = 0;
}

//
// You are given a string s and an array of strings words of the same length. Return all
// starting indices of substring(s) in s that is a concatenation of each word in words exactly
// once, in any order, and without any intervening characters.
//
// You can return the answer in any order.
//
// Runtime: 232 ms
// Memory Usage: 83.2 MB
//
// Enhance code on 2023/10/26
// The original code will cause TLE caused by new test cases.
// If there same word in words array will cause this problem. Add an other record to reduce
// unnecessry serach.
//
// Runtime
// Details
// 353ms
// Beats 56.25%of users with C
// Memory
// Details
// 23.28MB
// Beats 6.25%of users with C
//
int* findSubstring(char * s, char ** words, int wordsSize, int* returnSize){
  TRIE          *Root;
  int           Len;
  int           EndofSearch;
  int           TotalLen;
  bool          *Record;
  int           UsedSize;
  int           *RetBuffer;
  int           Index;
  FOUND_INDEX   FoundIndex;

  //
  // using trie to rewrite again.
  //
  Root = trieCreate ();
  Len = strlen (words[0]);
  for (Index = 0; Index < wordsSize; Index++) {
    trieInsert (Root, words[Index], Index, wordsSize);
  }

  Record = malloc (wordsSize * sizeof (bool));
  FoundIndex.FoundIndex = malloc (wordsSize * sizeof (int *));
  FoundIndex.Size     = wordsSize;
  FoundIndex.LastUses = 0;
  TotalLen = Len * wordsSize;
  EndofSearch = strlen (s) - TotalLen;
  RetBuffer = malloc ((EndofSearch + 1) * sizeof (int));
  UsedSize = 0;
  for (Index = 0; Index <= EndofSearch; Index++) {
    memset (Record, 0, wordsSize * sizeof (bool));
    ClearLastUses (&FoundIndex);
    if (TrieFind (Root, &s[Index], Len, TotalLen, Record, &FoundIndex)) {
      RetBuffer[UsedSize++] = Index;
    }
  }

//  trieFree (Root);
//  free (Record);
  *returnSize = UsedSize;
  return RetBuffer;

}

#endif
//
// Example 1:
//
// Input: s = "barfoothefoobarman", words = ["foo","bar"]
// Output: [0,9]
// Explanation: Substrings starting at index 0 and 9 are "barfoo" and "foobar" respectively.
// The output order does not matter, returning [9,0] is fine too.
// Example 2:
//
// Input: s = "wordgoodgoodgoodbestword", words = ["word","good","best","word"]
// Output: []
// Example 3:
//
// Input: s = "barfoofoobarthefoobarman", words = ["bar","foo","the"]
// Output: [6,9,12]
//
main (
  void
  )
{
  char  *Str1 = "barfoothefoobarman";
  char  *words1[2] = {"foo","bar"};
  char  *Str2 = "barfoofoobarthefoobarman";
  char  *words2[3] = {"bar","foo","the"};
  char  *Str3 = "wordgoodgoodgoodbestword";
  char  *words3[4] = {"word","good","best","good"};
  char  *Str4 = "wordtestword";
  char  *words4[3] = {"test", "word", "word"};
  int   ReturnSize;
  int   *ReturnArray;
  int   Index;

  ReturnArray = findSubstring (Str1, words1, 2, &ReturnSize);

  //
  // The expected value is [0, 9]
  //
  printf ("\nFind substring from %s ......\n", Str1);
  for (Index = 0; Index < ReturnSize; Index++) {
     printf ("%d   ", ReturnArray[Index]);
  }
  printf ("\n");

  ReturnArray = findSubstring (Str2, words2, 3, &ReturnSize);
  //
  // The expected value is [6, 9, 12]
  //
  printf ("\nFind substring from %s ......\n", Str2);
  for (Index = 0; Index < ReturnSize; Index++) {
     printf ("%d   ", ReturnArray[Index]);
  }
  printf ("\n");


  ReturnArray = findSubstring (Str3, words3, 4, &ReturnSize);
  //
  // The expected value is [8]
  //
  printf ("\nFind substring from %s ......\n", Str2);
  for (Index = 0; Index < ReturnSize; Index++) {
     printf ("%d   ", ReturnArray[Index]);
  }
  printf ("\n");


  ReturnArray = findSubstring (Str4, words4, 3, &ReturnSize);
  //
  // The expected value is [0]
  //
  printf ("\nFind substring from %s ......\n", Str2);
  for (Index = 0; Index < ReturnSize; Index++) {
     printf ("%d   ", ReturnArray[Index]);
  }
  printf ("\n");

}