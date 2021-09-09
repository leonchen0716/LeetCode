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

PrintBuffer (char **ReturnBuffer, int ReturnSize) {
  int   Index;

  printf ("\n");
  for (Index = 0; Index < ReturnSize; Index++) {
    printf ("   \"%s\"   ", ReturnBuffer[Index]);
  }
  printf ("\n");
}

PrintReturnBuffers (char ***ReturnBuffer, int ReturnSize, int *ReturnColumnSizes) {
  int   Index;
  int   Index2;

  printf ("\n call  PrintReturnBuffers....\n");
  for (Index = 0; Index < ReturnSize; Index++) {
    printf ("\n");
    for (Index2 = 0; Index2 < ReturnColumnSizes[Index]; Index2++) {
      printf ("   \"%s\"   ", ReturnBuffer[Index][Index2]);
    }
  }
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
int  mQueueRecord[30];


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

void GetMinDeepthPaths (char ***ReturnBuffer, int *UsedSize, int Deepth, int Len, char **RecordBuffer, int MinDeepth, char *Word) {
  int   Index;

  if (Deepth == 1) {
    RecordBuffer[0] = mQueue[0].Str;
    memcpy (ReturnBuffer[*UsedSize], RecordBuffer, sizeof (char *) * MinDeepth);
    (*UsedSize)++;
    return ;
  }
  if (Deepth == MinDeepth) {
    RecordBuffer[Deepth - 1] = Word;
    GetMinDeepthPaths (ReturnBuffer, UsedSize, Deepth - 1, Len, RecordBuffer, MinDeepth, Word);
  } else {
    for (Index = mQueueRecord[Deepth - 1]; Index < mQueueRecord[Deepth]; Index++) {
      if (IsSimilarString (mQueue[Index].Str, Word, Len)) {
        RecordBuffer[Deepth - 1] = mQueue[Index].Str;
        GetMinDeepthPaths (ReturnBuffer, UsedSize, Deepth - 1, Len, RecordBuffer, MinDeepth, mQueue[Index].Str);
      }
    }
  }
}

void GetMinDeepthCounts (int *UsedSize, int Deepth, int Len, int MinDeepth, char *Word) {
  int   Index;

  if (Deepth == 1) {
    (*UsedSize)++;
    return ;
  }
  if (Deepth == MinDeepth) {
    GetMinDeepthCounts (UsedSize, Deepth - 1, Len, MinDeepth, Word);
  } else {
    for (Index = mQueueRecord[Deepth - 1]; Index < mQueueRecord[Deepth]; Index++) {
      if (IsSimilarString (mQueue[Index].Str, Word, Len)) {
        GetMinDeepthCounts (UsedSize, Deepth - 1, Len, MinDeepth, mQueue[Index].Str);
      }
    }
  }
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

//int ladderLength(char * beginWord, char * endWord, char ** wordList, int wordListSize){
char *** findLadders(char * beginWord, char * endWord, char ** wordList, int wordListSize, int* returnSize, int** returnColumnSizes){
  int              Len;
  int              Index;
  int              Des;
  int              CurrentDeepth;
  struct MY_QUEUE  *Item;
  int              MinDeepth;
  int              MinDeepthCount;
  char             ***ReturnBuffer;
  char             **RecordBuffer;
  int              UsedSize;


  Len = strlen (beginWord);
  *returnSize = 0;
  *returnColumnSizes = NULL;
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
    return NULL;
  }

  //
  // Init Queue information.
  //
  Begin = 0;
  End = 0;
  memset (mVisisted, 0, MAX_LEN);
  for (Index = 0; Index < wordListSize; Index++) {
    if (MyMemCmp (beginWord, wordList[Index], Len)) {
      mQueue[End].Str = wordList[Index];
      mQueue[End].Deepth = 1;
      mVisisted[Index] = true;
      End++;
      break;
    }
  }
  if (End == 0) {
    mQueue[End].Str = beginWord;
    mQueue[End].Deepth = 1;
    End++;
  }


  MinDeepth = -1;
  MinDeepthCount = 0;
  while (true) {
    Item  = &mQueue[Begin++];
    if (MinDeepth != -1 && Item->Deepth >= MinDeepth) {
      break;
    }
    if (MinDeepth != -1) {
      if (IsSimilarString (Item->Str, wordList[Des], Len)) {
        MinDeepthCount++;
      }
    } else {
      for (Index = 0; Index < wordListSize; Index++) {
        if (!mVisisted[Index] && IsSimilarString (Item->Str, wordList[Index], Len)) {
          if (Index == Des) {
            MinDeepth = Item->Deepth + 1;
            MinDeepthCount += 1;
            mQueue[End].Str = wordList[Index];
            mQueue[End].Deepth = Item->Deepth + 1;
            End++;
            break;
          }
          mQueue[End].Str = wordList[Index];
          mQueue[End].Deepth = Item->Deepth + 1;
          mVisisted[Index] = true;
          End++;
        }
      }
    }
    if (Begin == End) {
      break;
    }
  }
  if (MinDeepthCount == 0) {
    return NULL;
  }

  //
  // Try to remove all of MinDeepth items and only keep the found item
  //
  for (Index = End - 1; Index >= 0 && mQueue[Index].Deepth == MinDeepth; Index--);
  if (Index >= 0) {
     mQueue[Index + 1] = mQueue[End - 1 ];
     End = Index + 2;
  }
  //
  // Record the every deepth index to prevent from re-scanning
  //
  CurrentDeepth = 0;
  mQueueRecord[CurrentDeepth++] = 0;
  for (Index = 1; Index < End; Index++) {
    if (mQueue[Index].Deepth > mQueue[Index - 1].Deepth) {
      mQueueRecord[CurrentDeepth++] = Index;
    }
  }
  //
  // Using DFS to put all of the MinDeepth cases to ReturnBuffer
  //
  UsedSize = 0;
  GetMinDeepthCounts (&UsedSize, MinDeepth, Len, MinDeepth, endWord);
  //
  // Init the return triple pointer for return buffer.
  //
  *returnSize = UsedSize;
  ReturnBuffer = (char ***) malloc (UsedSize * sizeof (char **));
  RecordBuffer = (char **) malloc (MinDeepth * sizeof (char *));
  *returnColumnSizes = (int *) malloc (UsedSize * sizeof (int));
  for (Index = 0; Index < UsedSize; Index++) {
    ReturnBuffer[Index] = (char **) malloc (MinDeepth * sizeof (char *));
    (*returnColumnSizes)[Index] = MinDeepth;
  }
  UsedSize = 0;
  GetMinDeepthPaths (ReturnBuffer, &UsedSize, MinDeepth, Len, RecordBuffer, MinDeepth, endWord);

  return ReturnBuffer;
}



main (
  void
  )
{
  char *wordListTemp[6] = {"hot","dot","dog","lot","log","cog"};
  char *wordListTemp2[5] =  {"hot","dot","dog","lot","log"};
  char *wordListTemp3[8] = {"hot","dot","dog","lot","log", "ddt", "cot", "cog"};
  char *wordListTemp4[2] = {"hot", "dog"};
  char *wordListTemp5[8] = {"ted","tex","red","tax","tad","den","rex","pee"};
  char *Begin = "hit";
  char *End = "cog";
  int  ReturnSize;
  int  *ReturnColumnSizes;
  char ***ReturnBuffer;
  int  Index;



  ReturnBuffer = findLadders(Begin, End, wordListTemp, 6, &ReturnSize, &ReturnColumnSizes);
  PrintReturnBuffers (ReturnBuffer, ReturnSize, ReturnColumnSizes);
  ReturnBuffer = findLadders(Begin, End, wordListTemp2, 5, &ReturnSize, &ReturnColumnSizes);
  PrintReturnBuffers (ReturnBuffer, ReturnSize, ReturnColumnSizes);
  ReturnBuffer = findLadders(Begin, End, wordListTemp3, 8, &ReturnSize, &ReturnColumnSizes);
  PrintReturnBuffers (ReturnBuffer, ReturnSize, ReturnColumnSizes);
  ReturnBuffer = findLadders("hot", "dog", wordListTemp4, 2, &ReturnSize, &ReturnColumnSizes);
  PrintReturnBuffers (ReturnBuffer, ReturnSize, ReturnColumnSizes);
//
//  "red"
//  "tax"
//  ["ted","tex","red","tax","tad","den","rex","pee"]
//
  ReturnBuffer = findLadders("red", "tax", wordListTemp5, 8, &ReturnSize, &ReturnColumnSizes);
  PrintReturnBuffers (ReturnBuffer, ReturnSize, ReturnColumnSizes);


}
