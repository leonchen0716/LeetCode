#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "uthash.h"

void
PrintStrings (char ** wordList, int wordListSize) {
  int   Index;

  printf ("\n");
  for (Index = 0; Index <  wordListSize; Index++) {
    printf ("%s\n", wordList[Index]);
  }
  printf ("\n");
}

//
// This problme should be resolved by BFS.
// However, how can we improve the performance.
// Compare string is too slow. Is it possible using hash table to resolve this problem?
//

#if 0
#define  MAX_LEN  5001
struct  MY_QUEUE {
  char *Str;
  int  Deepth;
};



bool mVisisted[MAX_LEN];
struct MY_QUEUE  mQueue[MAX_LEN];
int  Begin;
int  End;


bool
MyMemCmp (
  char  *Src,
  char  *Des,
  int   Size
 )
{
  int  Index;

  for (Index = 0; Index < Size; Index++) {
    if (Src[Index] != Des[Index]) {
      return false;
    }
  }
  return true;
}

//
// check is whether a similar string.
// What is similar string. Two strings which they are only one character is different.
//
bool
IsSimilarString (
  char   *Src,
  char   *Des,
  int    Len
  )
{
  int  DiffCount;
  int  Index;

  DiffCount = 0;

  for (Index = 0; Index < Len; Index++) {
    if (Src[Index] != Des[Index]) {
      if (DiffCount > 0) {
        return false;
      }
      DiffCount++;
    }
  }
  return true;

}


//
//A transformation sequence from word beginWord to word endWord using a dictionary wordList is a sequence
//of words beginWord -> s1 -> s2 -> ... -> sk such that:
//
//Every adjacent pair of words differs by a single letter.
//Every si for 1 <= i <= k is in wordList. Note that beginWord does not need to be in wordList.
//sk == endWord
//Given two words, beginWord and endWord, and a dictionary wordList, return the number of words in the shortest
//transformation sequence from beginWord to endWord, or 0 if no such sequence exists.
//
//
//Input: beginWord = "hit", endWord = "cog", wordList = ["hot","dot","dog","lot","log","cog"]
//Output: 5
//Explanation: One shortest transformation sequence is "hit" -> "hot" -> "dot" -> "dog" -> cog", which is 5 words long.
//
//Input: beginWord = "hit", endWord = "cog", wordList = ["hot","dot","dog","lot","log"]
//Output: 0
//Explanation: The endWord "cog" is not in wordList, therefore there is no valid transformation sequence.
//
//1 <= beginWord.length <= 10
//endWord.length == beginWord.length
//1 <= wordList.length <= 5000
//wordList[i].length == beginWord.length
//beginWord, endWord, and wordList[i] consist of lowercase English letters.
//beginWord != endWord
//All the words in wordList are unique.
//
// From
// Runtime: 387 ms
// Memory Usage: 7 MB
// To
// Runtime: 216 ms
// Memory Usage: 7.2 MB
//
int ladderLength(char * beginWord, char * endWord, char ** wordList, int wordListSize){
  int              Len;
  int              Index;
  int              Des;
  int              CurrentDeepth;
  struct MY_QUEUE  *Item;

  Len = strlen (beginWord);

  //
  // Try to find teh end word is weather in the list. if not, reuturn 0 to indicate
  // no such sequence exists.
  //
  Des = -1;
  for (Index = 0; Index < wordListSize; Index++) {
    if (MyMemCmp (endWord, wordList[Index], Len)) {
      Des = Index;
      break;
    }
  }
  if (Des == -1) {
    return 0;
  }

  //
  // Init Queue information.
  //
  Begin = 0;
  End = 0;
  //
  // Only initialize wordlist size not MAX_SIZE to improve performance.
  //
  memset (mVisisted, 0, wordListSize);
  for (Index = 0; Index < wordListSize; Index++) {
    if (MyMemCmp (beginWord, wordList[Index], Len)) {
      mQueue[End].Str = wordList[Index];
      mQueue[End].Deepth = 1;
      mVisisted[Index] = true;
      End++;
//      printf ("Put %s string to queue Deepth %d at queue index %d\n" , mQueue[End - 1].Str, mQueue[End - 1].Deepth, End - 1);
      break;
    }
  }
  if (End == 0) {
    mQueue[End].Str = beginWord;
    mQueue[End].Deepth = 1;
    End++;
//    printf ("Put %s string to queue Deepth %d at queue index %d\n" , mQueue[End - 1].Str, mQueue[End - 1].Deepth, End - 1);
  }

  while (true) {
    Item  = &mQueue[Begin++];
//    printf ("pop %s string from queue Deepth %d at queue index %d\n" , mQueue[Begin - 1].Str, mQueue[Begin - 1].Deepth, Begin - 1);
    for (Index = 0; Index < wordListSize; Index++) {
      if (!mVisisted[Index] && IsSimilarString (Item->Str, wordList[Index], Len)) {
        if (Index == Des) {
          return  Item->Deepth + 1;
        }
        mQueue[End].Str = wordList[Index];
        mQueue[End].Deepth = Item->Deepth + 1;
        mVisisted[Index] = true;
        End++;
//        printf ("Put %s string to queue Deepth %d at queue index %d\n" , mQueue[End - 1].Str, mQueue[End - 1].Deepth, End - 1);
      }
    }
    if (Begin == End) {
      break;
    }
  }
  return 0;
}
#endif

#if 1
char *MyQueue[5001];

typedef struct {
  char          *Pattern;
  char          *Str[26];
  int            Cnt;
  UT_hash_handle hh;
} HASH_PATTERN_STR;

typedef struct {
  char          *Str;
  UT_hash_handle hh;
} HASH_STR;
//
//A transformation sequence from word beginWord to word endWord using a dictionary wordList is a sequence
//of words beginWord -> s1 -> s2 -> ... -> sk such that:
//
//Every adjacent pair of words differs by a single letter.
//Every si for 1 <= i <= k is in wordList. Note that beginWord does not need to be in wordList.
//sk == endWord
//Given two words, beginWord and endWord, and a dictionary wordList, return the number of words in the shortest
//transformation sequence from beginWord to endWord, or 0 if no such sequence exists.
//
//
//Input: beginWord = "hit", endWord = "cog", wordList = ["hot","dot","dog","lot","log","cog"]
//Output: 5
//Explanation: One shortest transformation sequence is "hit" -> "hot" -> "dot" -> "dog" -> cog", which is 5 words long.
//
//Input: beginWord = "hit", endWord = "cog", wordList = ["hot","dot","dog","lot","log"]
//Output: 0
//Explanation: The endWord "cog" is not in wordList, therefore there is no valid transformation sequence.
//
//1 <= beginWord.length <= 10
//endWord.length == beginWord.length
//1 <= wordList.length <= 5000
//wordList[i].length == beginWord.length
//beginWord, endWord, and wordList[i] consist of lowercase English letters.
//beginWord != endWord
//All the words in wordList are unique.
//
//
// Runtime 59 ms
// Beats 98.58% of users with C
// Memory 62.58 MB
// Beats 29.08% of users with C
//
int ladderLength(char * beginWord, char * endWord, char ** wordList, int wordListSize){
  int              Len;
  int              Index;
  int              LenIndex;
  bool             EndWordFound;
  HASH_PATTERN_STR *HashPs;
  HASH_PATTERN_STR *Ps;
  HASH_STR         *Hashs;
  HASH_STR         *S;
  char             *Pattern;
  int              Result;
  int              Start;
  int              End;
  int              Size;
  char             *CurrentWord;
  char             *TempStr;
  int              j;


  //
  // Try to find teh end word is weather in the list. if not, reuturn 0 to indicate
  // no such sequence exists.
  //
  for (Index = 0; Index < wordListSize; Index++) {
    if (strcmp (endWord, wordList[Index]) == 0) {
      EndWordFound = true;
      break;
    }
  }
  if (!EndWordFound) {
    return 0;
  }
  //
  // Add all of the patterns to database first.
  //
  HashPs = NULL;
  Len = strlen(beginWord);
  for (Index = 0; Index < wordListSize; Index++) {
    for (LenIndex = 0; LenIndex < Len; LenIndex++) {
      Pattern = malloc (Len + 1);
      strcpy (Pattern, wordList[Index]);
      Pattern[LenIndex] = '*';
      HASH_FIND_STR(HashPs, Pattern, Ps);
      if (Ps == NULL) {
        Ps = calloc (sizeof (HASH_PATTERN_STR), 1);
        Ps->Pattern = Pattern;
        Ps->Str[Ps->Cnt++] = wordList[Index];
        HASH_ADD_STR (HashPs, Pattern, Ps);
      } else {
        free (Pattern);
        Ps->Str[Ps->Cnt++] = wordList[Index];
      }
    }
  }
  //
  // Add begin word to queue first.
  // Using words in queue as pattern to find string in database.
  // if pattern is found, add all of the strings from this pattern to hash table.
  // Also add the new found string to queue.
  // Once finding word is same end word, return depth result.
  // if queue is empty, it indicates cannot find end word so return 0.
  //

  //
  // 1. add begin word to hash table.
  // 2. add begin word to queue.
  //
  Hashs  = NULL;
  S = calloc (sizeof (HASH_STR), 1);
  S->Str = beginWord;
  HASH_ADD_STR(Hashs, Str, S);

  Result = 1;
  Start = 0;
  End = 0;
  MyQueue[End++] = beginWord;

  TempStr = malloc (Len + 1);
  while (Start != End) {
    Size = End - Start;
    for (Index = 0; Index < Size; Index++) {
      CurrentWord = MyQueue[Start++];
      if (strcmp (CurrentWord, endWord) == 0) {
        return Result;
      }
      strcpy (TempStr, CurrentWord);
      for (LenIndex = 0; LenIndex < Len; LenIndex++) {
        if (LenIndex != 0) {
          TempStr[LenIndex - 1] = CurrentWord[LenIndex - 1];
        }
        TempStr[LenIndex] = '*';
        HASH_FIND_STR(HashPs, TempStr, Ps);
        if (Ps == NULL) {
          continue;
        }
        for (j = 0; j < Ps->Cnt; j++) {
          HASH_FIND_STR(Hashs, Ps->Str[j], S);
          if (S == NULL) {
            S = calloc (sizeof (HASH_STR), 1);
            S->Str = Ps->Str[j];
            HASH_ADD_STR(Hashs, Str, S);
            MyQueue[End++] = Ps->Str[j];
          }
        }
      }
    }
    Result++;
  }

  return 0;
}
#endif
//
//Example 1:
//
//Input: beginWord = "hit", endWord = "cog", wordList = ["hot","dot","dog","lot","log","cog"]
//Output: 5
//Explanation: One shortest transformation sequence is "hit" -> "hot" -> "dot" -> "dog" -> cog", which is 5 words long.
//Example 2:
//
//Input: beginWord = "hit", endWord = "cog", wordList = ["hot","dot","dog","lot","log"]
//Output: 0
//Explanation: The endWord "cog" is not in wordList, therefore there is no valid transformation sequence.
//
//
main (
  void
  )
{
  char *wordListTemp[6] = {"hot","dot","dog","lot","log","cog"};
  char *wordListTemp2[5] =  {"hot","dot","dog","lot","log"};
  char *wordListTemp3[8] = {"hot","dot","dog","lot","log", "ddt", "cot", "cog"};
  int   WordListSize;
  char *Begin = "hit";
  char *End = "cog";

  printf ("The ladder length is %d\n", ladderLength (Begin, End, wordListTemp, 6));
  printf ("The ladder length is %d\n", ladderLength (Begin, End, wordListTemp2, 5));
  printf ("The ladder length is %d\n", ladderLength (Begin, End, wordListTemp3, 8));
}
