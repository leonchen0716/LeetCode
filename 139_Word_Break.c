#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

//
// Given a string s and a dictionary of strings wordDict, return true if s can be
// segmented into a space-separated sequence of one or more dictionary words.
//
// Note that the same word in the dictionary may be reused multiple times in
// the segmentation.
//
// Input: s = "leetcode", wordDict = ["leet","code"]
// Output: true
// Explanation: Return true because "leetcode" can be segmented as "leet code".
//
// Input: s = "applepenapple", wordDict = ["apple","pen"]
// Output: true
// Explanation: Return true because "applepenapple" can be segmented as "apple pen apple".
// Note that you are allowed to reuse a dictionary word.
//
// Input: s = "catsandog", wordDict = ["cats","dog","sand","and","cat"]
// Output: false
//
bool wordBreak(char * s, char ** wordDict, int wordDictSize){
  int   *WordDicLen;
  bool  *Dp;
  int   Len;
  int   Index;
  int   DpIndex;
  int   Offset;

  //
  // Calculate all of the strings length first.
  // To prevent from re-calculating them.
  //
  WordDicLen = (int *)malloc (wordDictSize * sizeof(int));
  for (Index = 0; Index < wordDictSize; Index++) {
    WordDicLen[Index] = strlen (wordDict[Index]);
  }
  Len   = strlen (s);
  Dp    = (bool *)calloc (Len + 1, sizeof (bool));
  Dp[0] = true;

  //
  // Save the find result in DP buffer and return as early as possible.
  //
  for (DpIndex = 0; DpIndex < Len; DpIndex++) {
    if (!Dp[DpIndex]) {
      continue;
    }
    for (Index = 0; Index < wordDictSize; Index++) {
      Offset = DpIndex + WordDicLen[Index];
      if (Offset < Len + 1 && !Dp[Offset]) {
        Dp[Offset] = (memcmp (s + DpIndex, wordDict[Index], WordDicLen[Index]) == 0);
        if (Offset == Len && Dp[Offset]) {
          free (WordDicLen);
          free (Dp);
          return true;
        }
      }
    }
  }
  free (WordDicLen);
  free (Dp);
  return false;
}


int
main (
  void
  )
{
//  char *Str1 = "leetcode";
//  char *WordDict1[2] = {"leet","code"};
//  char *Str2 = "applepenapple";
//  char *WordDict2[2] = {"apple","pen"};
  char *Str3 = "catsandog";
  char *WordDict3[5] = {"cats","dog","sand","and","cat"};

//  printf ("The wordBreak return %s\n", wordBreak (Str1, WordDict1, 2) ? "True" : "False");
//  printf ("The wordBreak return %s\n", wordBreak (Str2, WordDict2, 2) ? "True" : "False");
  printf ("The wordBreak return %s\n", wordBreak (Str3, WordDict3, 5) ? "True" : "False");

}