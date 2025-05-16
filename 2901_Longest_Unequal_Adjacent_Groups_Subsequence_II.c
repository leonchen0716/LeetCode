#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

void
PrintStr (char ** Strs, int Cnt) {
  int   Index;

  printf ("\n");
  if (Cnt == 0) {
    return;
  }
  for (Index  = 0; Index < Cnt - 1; Index++) {
    printf (" %s,", Strs[Index]);
  }
  printf (" %s\n", Strs[Cnt - 1]);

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

#if 0

typedef struct {
  int  LenCnt;
  int  Len;
} MAP;

void
PrintMap (MAP *Map, int Cnt) {
  int   Index;

  printf ("\n");
  if (Cnt == 0) {
    return;
  }
  for (Index  = 0; Index < Cnt; Index++) {
    printf ("LenCnt = %d, Len = %d\n", Map[Index].LenCnt, Map[Index].Len);
  }
}

int cmp(const void *a, const void *b)
{
 return ((MAP *)b)->LenCnt - ((MAP *)a)->LenCnt;
}

int GetHammingDistance (char *a, char *b) {
   int  Index;
   int  Cnt;

   Cnt = 0;
   for (Index = 0; a[Index] != 0; Index++) {
     if (a[Index] != b[Index]) {
       Cnt++;
     }
   }
   return Cnt;
}

bool CheckMask (char **Res, int Cnt, char *Words) {
  int  Index;

  for (Index = 0; Index < Cnt; Index++) {
    if (GetHammingDistance (Res[Index], Words) != 1) {
      return false;
    }
  }
  return true;
}

//
// You are given a string array words, and an array groups, both arrays having length n.
//
// The hamming distance between two strings of equal length is the number of positions at which the
// corresponding characters are different.
//
// You need to select the longest subsequence from an array of indices [0, 1, ..., n - 1], such that for
// the subsequence denoted as [i0, i1, ..., ik-1] having length k, the following holds:
//
// For adjacent indices in the subsequence, their corresponding groups are unequal, i.e., groups[ij] != groups[ij+1],
// for each j where 0 < j + 1 < k.
// words[ij] and words[ij+1] are equal in length, and the hamming distance between them is 1, where 0 < j + 1 < k,
// for all indices in the subsequence.
// Return a string array containing the words corresponding to the indices (in order) in the selected subsequence.
// If there are multiple answers, return any of them.
//
// Note: strings in words may be unequal in length.
//
// Constraints:
//
// 1 <= n == words.length == groups.length <= 1000
// 1 <= words[i].length <= 10
// 1 <= groups[i] <= n
// words consists of distinct strings.
// words[i] consists of lowercase English letters.
//
char** getWordsInLongestSubsequence(char** words, int wordsSize, int* groups, int groupsSize, int* returnSize) {
  char  **MaxResult;
  char  **Result;
  int   Value;
  int   Cnt;
  int   MaxCnt;
  int   Index;
  int   NIndex;
  MAP   Map[11] = {0};
  int   *Lens;
  int   Remaining;
  int   CurrentLen;


  Lens   = malloc (wordsSize * sizeof(int));
  Result = malloc (wordsSize * sizeof(char *));
  MaxResult = malloc (wordsSize * sizeof(char *));

  for (Index = 1; Index < 11; Index++) {
    Map[Index].Len = Index;
  }

  for (Index = 0; Index < wordsSize; Index++) {
    Lens[Index] = strlen (words[Index]);
    Map[Lens[Index]].LenCnt++;
  }
  qsort(Map, 11, sizeof(MAP), cmp);

  Remaining = wordsSize;
  MaxCnt    = 0;
  for (NIndex = 0; NIndex < 10; NIndex++) {
    CurrentLen = Map[NIndex].Len;
    Cnt     = 0;
    Value    = -1;
    for (Index = 0; Index < wordsSize; Index++) {
      if (Lens[Index] == CurrentLen) {
        if (Value != groups[Index] && CheckMask (Result, Cnt, words[Index])) {
          Result[Cnt++] = words[Index];
          Value    = groups[Index];
        } else {
          if (CheckMask (Result, Cnt - 1, words[Index])) {
            Result[Cnt - 1] = words[Index];
            Value    = groups[Index];
          }
        }
      }
    }
    if (Cnt > MaxCnt) {
      MaxCnt = Cnt;
      memcpy (MaxResult, Result, MaxCnt * sizeof(char *));
    }

    Remaining -= Map[NIndex].LenCnt;
    if (MaxCnt > Remaining) {
      break;
    }
  }

  *returnSize = MaxCnt;

  return MaxResult;
}
#endif
bool CheckMask (char *S1, char *S2) {
  int  Index;
  int  Diff;

  Diff = 0;
  for (Index = 0; S1[Index] != 0 && S2[Index] != 0; Index++) {
    if (S1[Index] != S2[Index]) {
      if (Diff == 1) {
        return false;
      }
      Diff++;
    }
  }
  return S1[Index] == S2[Index];
}
//
// You are given a string array words, and an array groups, both arrays having length n.
//
// The hamming distance between two strings of equal length is the number of positions at which the
// corresponding characters are different.
//
// You need to select the longest subsequence from an array of indices [0, 1, ..., n - 1], such that for
// the subsequence denoted as [i0, i1, ..., ik-1] having length k, the following holds:
//
// For adjacent indices in the subsequence, their corresponding groups are unequal, i.e., groups[ij] != groups[ij+1],
// for each j where 0 < j + 1 < k.
// words[ij] and words[ij+1] are equal in length, and the hamming distance between them is 1, where 0 < j + 1 < k,
// for all indices in the subsequence.
// Return a string array containing the words corresponding to the indices (in order) in the selected subsequence.
// If there are multiple answers, return any of them.
//
// Note: strings in words may be unequal in length.
//
// Constraints:
//
// 1 <= n == words.length == groups.length <= 1000
// 1 <= words[i].length <= 10
// 1 <= groups[i] <= n
// words consists of distinct strings.
// words[i] consists of lowercase English letters.
//
// retfer to
// https://leetcode.com/problems/longest-unequal-adjacent-groups-subsequence-ii/solutions/6735770/longest-unequal-adjacent-groups-subsequence-ii/?envType=daily-question&envId=2025-05-16
//
// Runtime  35    ms   Beats  100.00%
// Memory   11.38 MB   Beats  -%
//
//
char** getWordsInLongestSubsequence(char** words, int wordsSize, int* groups, int groupsSize, int* returnSize) {
  int  *Dp;
  int  *Pre;
  int  Index;
  int  W;
  int  MaxIndex;
  int  Cnt;
  char **Result;


  Dp  = malloc (wordsSize * sizeof(int));
  Pre = malloc (wordsSize * sizeof(int));

  for (W = 0; W < wordsSize; W++) {
    Dp[W]  = 1;
    Pre[W] = -1;
  }
  MaxIndex = 0;
  for (W = 1; W < wordsSize; W++) {
    for (Index = 0; Index < W; Index++) {
      if (Dp[Index] + 1 > Dp[W] && groups[Index] != groups[W] && CheckMask (words[W], words[Index])) {
         Dp[W] = Dp[Index] + 1;
         Pre[W] = Index;
      }
    }
    if (Dp[W] > Dp[MaxIndex]) {
      MaxIndex = W;
    }
  }
  Cnt = 0;
  for (Index = MaxIndex; Index >= 0; Index = Pre[Index]) {
    Cnt++;
  }
  *returnSize = Cnt;
  Result = malloc (wordsSize * sizeof(char **));
  for (Index = MaxIndex; Index >= 0; Index = Pre[Index]) {
    Result[--Cnt] = words[Index];
  }
  free (Dp);
  free (Pre);
  return Result;
}

int
main (
  void
  )
{

//  int   Res;
  char  *Word1[] = {"bab","dab","cab"};
  int   Group1[] = {1,2,2};
  char  *Word2[] = {"a","b","c","d"};
  int   Group2[] = {1,2,3,4};
  char  *Word3[] = {"baa","ada"};
  int   Group3[] = {1,2};
  char  *Word4[] = {"dcaacc","da","ddcbd","dd"};
  int   Group4[] = {2,3,1,4};
  char  *Word5[] = {"abd","bab","bc","ac","acd"};
  int   Group5[] = {3,5,3,3,4};

  int   RetSize;
  char  **Buffer;
  char  **Result;
  char  *Result1[] = {"bab","dab"};
  char  *Result2[] = {"a","b","c","d"};
  char  *Result3[] = {"baa"};
  char  *Result4[] = {"da","dd"};
  char  *Result5[] = {"abd","acd"};



//
//words =
//["dcaacc","da","ddcbd","dd"]
//groups =
//[2,3,1,4]
//
//Use Testcase
//Output
//["ddcbd"]
//Expected
//["da","dd"]
//
  int  Row;
  int  Col;
  //
  // Example 1:
  //
  // Input: words = ["bab","dab","cab"], groups = [1,2,2]
  //
  // Output: ["bab","cab"]
  //
  // Explanation: A subsequence that can be selected is [0,2].
  //
  // groups[0] != groups[2]
  // words[0].length == words[2].length, and the hamming distance between them is 1.
  // So, a valid answer is [words[0],words[2]] = ["bab","cab"].
  //
  // Another subsequence that can be selected is [0,1].
  //
  // groups[0] != groups[1]
  // words[0].length == words[1].length, and the hamming distance between them is 1.
  // So, another valid answer is [words[0],words[1]] = ["bab","dab"].
  //
  // It can be shown that the length of the longest subsequence of indices that satisfies the conditions is 2.
  //
  // Example 2:
  //
  // Input: words = ["a","b","c","d"], groups = [1,2,3,4]
  //
  // Output: ["a","b","c","d"]
  //
  // Explanation: We can select the subsequence [0,1,2,3].
  //
  // It satisfies both conditions.
  //
  // Hence, the answer is [words[0],words[1],words[2],words[3]] = ["a","b","c","d"].
  //
  // It has the longest length among all subsequences of indices that satisfy the conditions.
  //
  // Hence, it is the only answer.
  //
  printf ("\n\n");

  Result = getWordsInLongestSubsequence (Word1, sizeof(Word1) / sizeof(char *), Group1, sizeof(Group1) / sizeof(int), &RetSize);
  if (RetSize == 2 && strcmp (Result[0], "bab") == 0 && strcmp (Result[1], "dab") == 0) {
    printf ("The getWordsInLongestSubsequence result is passed and it is\n");
    PrintStr (Result, RetSize);
  } else {
    printf ("The getWordsInLongestSubsequence result is failed.\n");
    printf ("The expected result is:\n");
    PrintStr (Result1, sizeof(Result1) / sizeof(char *));
    printf ("But the result is:\n");
    PrintStr (Result, RetSize);
  }

  Result = getWordsInLongestSubsequence (Word2, sizeof(Word2) / sizeof(char *), Group2, sizeof(Group2) / sizeof(int), &RetSize);
  if (RetSize == 4 && strcmp (Result[0], "a") == 0 && strcmp (Result[1], "b") == 0 && strcmp (Result[2], "c") == 0 && strcmp (Result[3], "d") == 0) {
    printf ("The getWordsInLongestSubsequence result is passed and it is\n");
    PrintStr (Result, RetSize);
  } else {
    printf ("The getWordsInLongestSubsequence result is failed.\n");
    printf ("The expected result is:\n");
    PrintStr (Result2, sizeof(Result2) / sizeof(char *));
    printf ("But the result is:\n");
    PrintStr (Result, RetSize);
  }


  Result = getWordsInLongestSubsequence (Word3, sizeof(Word3) / sizeof(char *), Group3, sizeof(Group3) / sizeof(int), &RetSize);
  if (RetSize == 1 && strcmp (Result[0], "baa") == 0) {
    printf ("The getWordsInLongestSubsequence result is passed and it is\n");
    PrintStr (Result, RetSize);
  } else {
    printf ("The getWordsInLongestSubsequence result is failed.\n");
    printf ("The expected result is:\n");
    PrintStr (Result3, sizeof(Result3) / sizeof(char *));
    printf ("But the result is:\n");
    PrintStr (Result, RetSize);
  }

  Result = getWordsInLongestSubsequence (Word4, sizeof(Word4) / sizeof(char *), Group4, sizeof(Group4) / sizeof(int), &RetSize);
  if (RetSize == 2 && strcmp (Result[0], "da") == 0 && strcmp (Result[1], "dd") == 0) {
    printf ("The getWordsInLongestSubsequence result is passed and it is\n");
    PrintStr (Result, RetSize);
  } else {
    printf ("The getWordsInLongestSubsequence result is failed.\n");
    printf ("The expected result is:\n");
    PrintStr (Result4, sizeof(Result4) / sizeof(char *));
    printf ("But the result is:\n");
    PrintStr (Result, RetSize);
  }

  Result = getWordsInLongestSubsequence (Word5, sizeof(Word5) / sizeof(char *), Group5, sizeof(Group5) / sizeof(int), &RetSize);
  if (RetSize == 2 && strcmp (Result[0], "abd") == 0 && strcmp (Result[1], "acd") == 0) {
    printf ("The getWordsInLongestSubsequence result is passed and it is\n");
    PrintStr (Result, RetSize);
  } else {
    printf ("The getWordsInLongestSubsequence result is failed.\n");
    printf ("The expected result is:\n");
    PrintStr (Result5, sizeof(Result5) / sizeof(char *));
    printf ("But the result is:\n");
    PrintStr (Result, RetSize);
  }


}