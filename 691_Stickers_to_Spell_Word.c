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
//
// We are given n different types of stickers. Each sticker has a lowercase English word on it.
//
// You would like to spell out the given string target by cutting individual letters from your
// collection of stickers and rearranging them. You can use each sticker more than once if you want,
//   and you have infinite quantities of each sticker.
//
// Return the minimum number of stickers that you need to spell out target. If the task is impossible, return -1.
//
// Note: In all test cases, all words were chosen randomly from the 1000 most common US English words,
// and target was chosen as a concatenation of two random words.
//
// Runtime: 575 ms
// Memory Usage: 6.7 MB
//
int minStickers(char ** stickers, int stickersSize, char * target){
  int  Len;
  int  Size;
  int  *Dp;
  int  Index;
  int  SIndex;
  char *Str;
  int  SChar;
  int  TChar;
  int  New;

  //
  // My intuitive idea is using greedy method to resolve this issue.
  // Unfortunately, it cannot work.
  // The second thought is using DP to resolve this issue.
  // But How to record it?
  // Refer to https://leetcode.com/problems/stickers-to-spell-word/discuss/108333/Rewrite-of-contest-winner's-solution
  // the idea is using bit map for every character in target to do Dp record.
  //
  Len = strlen (target);
  Size = 1 << Len;
  Dp = malloc (Size * sizeof (int));
  for (Index = 0; Index < Size; Index++) {
    Dp[Index] = INT_MAX;
  }
  Dp[0] = 0;

  for (Index = 0; Index < Size; Index++) {
    if (Dp[Index] == INT_MAX) {
      continue;
    }
    for (SIndex = 0; SIndex < stickersSize; SIndex++) {
      New = Index;
      Str = stickers[SIndex];
      for (SChar = 0; Str[SChar] != 0; SChar++) {
        for (TChar = 0; target[TChar] != 0; TChar++) {
           if (target[TChar] == Str[SChar] && ((New >> TChar) & 1) == 0) {
             New |= 1 << TChar;
             break;
           }
        }
        if (Dp[New] > Dp[Index] + 1) {
          Dp[New] = Dp[Index] + 1;
        }
      }
    }
  }
  return Dp[Size - 1] == INT_MAX ? -1 : Dp[Size - 1];
}
//
// Example 1:
//
// Input: stickers = ["with","example","science"], target = "thehat"
// Output: 3
// Explanation:
// We can use 2 "with" stickers, and 1 "example" sticker.
// After cutting and rearrange the letters of those stickers, we can form the target "thehat".
// Also, this is the minimum number of stickers necessary to form the target string.
// Example 2:
//
// Input: stickers = ["notice","possible"], target = "basicbasic"
// Output: -1
// Explanation:
// We cannot form the target "basicbasic" from cutting letters from the given stickers.
//
void
main (
  void
  )
{
  char *Stickers1[] = {"with","example","science"};
  char *Target1 = "thehat";
  char *Stickers2[] = {"notice","possible"};
  char *Target2 = "basicbasic";


  printf ("The minStickers is %d\n", minStickers (Stickers1, 3, Target1));
  printf ("The minStickers is %d\n", minStickers (Stickers2, 2, Target2));
}

