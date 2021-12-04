#include <stdio.h>
#include <stdbool.h>

void
PrintStrings (char ** wordList, int wordListSize) {
  int   Index;

  printf ("\n");
  for (Index = 0; Index <  wordListSize; Index++) {
    printf ("%s\n", wordList[Index]);
  }
  printf ("\n");
}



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
