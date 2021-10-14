#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

////
//// Given a string s and a dictionary of strings wordDict, return true if s can be
//// segmented into a space-separated sequence of one or more dictionary words.
////
//// Note that the same word in the dictionary may be reused multiple times in
//// the segmentation.
////
//// Input: s = "leetcode", wordDict = ["leet","code"]
//// Output: true
//// Explanation: Return true because "leetcode" can be segmented as "leet code".
////
//// Input: s = "applepenapple", wordDict = ["apple","pen"]
//// Output: true
//// Explanation: Return true because "applepenapple" can be segmented as "apple pen apple".
//// Note that you are allowed to reuse a dictionary word.
////
//// Input: s = "catsandog", wordDict = ["cats","dog","sand","and","cat"]
//// Output: false
////
//bool wordBreak(char * s, char ** wordDict, int wordDictSize){
//  int   *WordDicLen;
//  bool  *Dp;
//  int   Len;
//  int   Index;
//  int   DpIndex;
//  int   Offset;
//
//  //
//  // Calculate all of the strings length first.
//  // To prevent from re-calculating them.
//  //
//  WordDicLen = (int *)malloc (wordDictSize * sizeof(int));
//  for (Index = 0; Index < wordDictSize; Index++) {
//    WordDicLen[Index] = strlen (wordDict[Index]);
//  }
//  Len   = strlen (s);
//  Dp    = (bool *)calloc (Len + 1, sizeof (bool));
//  Dp[0] = true;
//
//  //
//  // Save the find result in DP buffer and return as early as possible.
//  //
//  for (DpIndex = 0; DpIndex < Len; DpIndex++) {
//    if (!Dp[DpIndex]) {
//      continue;
//    }
//    for (Index = 0; Index < wordDictSize; Index++) {
//      Offset = DpIndex + WordDicLen[Index];
//      if (Offset < Len + 1 && !Dp[Offset]) {
//        Dp[Offset] = (memcmp (s + DpIndex, wordDict[Index], WordDicLen[Index]) == 0);
//        if (Offset == Len && Dp[Offset]) {
//          free (WordDicLen);
//          free (Dp);
//          return true;
//        }
//      }
//    }
//  }
//  free (WordDicLen);
//  free (Dp);
//  return false;
//}

char * CopyRecordBuffer (char **RecordBuffer, int UsedCount, int Len) {
  int  Index;
  char *Buffer;
  int  Total;

//  printf ("Enter CopyRecordBuffer.....\n");
  Buffer = malloc (Len);
  Total = 0;
  for (Index = 0; Index < UsedCount - 1; Index++) {
//    printf ("Copy %s.....\n", RecordBuffer[Index]);
    strcpy (Buffer + Total, RecordBuffer[Index]);
    Total += strlen (RecordBuffer[Index]);
    Buffer[Total++] = ' ';
  }
  strcpy (Buffer + Total, RecordBuffer[Index]);
  Total += strlen (RecordBuffer[Index]);
  Buffer[Total++] = 0;
//  printf ("The buffer sting is \"%s\"\n", Buffer);
  return Buffer;
}


void wordBreakHelper (char * s, int Len, int Offset, char ** wordDict, int wordDictSize, int *WordDicLen, int* returnSize, char ***ReturnBuffer, char **RecordBuffer, int UsedCount) {
  int  Index;

  if (Len == Offset) {
//    printf ("Enter Found...\n");
    if (*returnSize == 0) {
      *ReturnBuffer = (char **)malloc (sizeof (char *));
    } else {
      *ReturnBuffer = (char **)realloc (*ReturnBuffer, (*returnSize + 1) * sizeof (char *));
    }
    (*ReturnBuffer)[*returnSize] = CopyRecordBuffer (RecordBuffer, UsedCount, Len * 2);
    (*returnSize)++;
    return;
  }
//  printf ("Offset is %d\n", Offset);
  for (Index = 0; Index < wordDictSize; Index++) {
    if (Offset + WordDicLen[Index] >= Len + 1) {
      continue;
    }
    if (memcmp (s + Offset, wordDict[Index], WordDicLen[Index]) != 0) {
      continue;
    }
    RecordBuffer[UsedCount] = wordDict[Index];
    wordBreakHelper (s, Len, Offset + WordDicLen[Index], wordDict, wordDictSize, WordDicLen, returnSize, ReturnBuffer, RecordBuffer, UsedCount + 1);
  }
}

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
//
// Given a string s and a dictionary of strings wordDict, add spaces in s to construct a
// sentence where each word is a valid dictionary word. Return all such possible sentences
// in any order.
//
// Note that the same word in the dictionary may be reused multiple times in the segmentation.
//
//
// Input: s = "catsanddog", wordDict = ["cat","cats","and","sand","dog"]
// Output: ["cats and dog","cat sand dog"]
//
// Input: s = "pineapplepenapple", wordDict = ["apple","pen","applepen","pine","pineapple"]
// Output: ["pine apple pen apple","pineapple pen apple","pine applepen apple"]
// Explanation: Note that you are allowed to reuse a dictionary word.
//
// Input: s = "catsandog", wordDict = ["cats","dog","sand","and","cat"]
// Output: []
//
char ** wordBreak(char * s, char ** wordDict, int wordDictSize, int* returnSize){
  int   *WordDicLen;
  int   Len;
  char  **ReturnBuffer;
  char  **RecordBuffer;
  int   Index;

  WordDicLen = (int *)malloc (wordDictSize * sizeof(int));
  for (Index = 0; Index < wordDictSize; Index++) {
    WordDicLen[Index] = strlen (wordDict[Index]);
  }
  Len   = strlen (s);
  RecordBuffer = (char **)malloc (Len * sizeof(char *));

  *returnSize = 0;
  ReturnBuffer = NULL;
  wordBreakHelper (s, Len, 0, wordDict, wordDictSize, WordDicLen, returnSize, &ReturnBuffer, RecordBuffer, 0);

  return ReturnBuffer;
}

void PrintBuffer (char  **ReturnBuffer, int ReturnSize){
  int   Index;

  printf ("\nThere are %d strings.....\n", ReturnSize);
  for (Index = 0; Index < ReturnSize; Index++) {
    printf ("[%d]. the string is \"%s\"\n", Index + 1, ReturnBuffer[Index]);
  }

}

int
main (
  void
  )
{
  char *Str1 = "catsanddog";
  char *WordDict1[5] = {"cat","cats","and","sand","dog"};
  int  ReturnSize;
  char **ReturnBuffer;
  char *Str2 = "pineapplepenapple";
  char *WordDict2[5] = {"apple","pen","applepen","pine","pineapple"};
  char *Str3 = "catsandog";
  char *WordDict3[5] = {"cats","dog","sand","and","cat"};
    ReturnBuffer = wordBreak (Str1, WordDict1, 5, &ReturnSize);
    PrintBuffer (ReturnBuffer, ReturnSize);
    ReturnBuffer = wordBreak (Str2, WordDict2, 5, &ReturnSize);
    PrintBuffer (ReturnBuffer, ReturnSize);
    ReturnBuffer = wordBreak (Str3, WordDict3, 5, &ReturnSize);
    PrintBuffer (ReturnBuffer, ReturnSize);


}