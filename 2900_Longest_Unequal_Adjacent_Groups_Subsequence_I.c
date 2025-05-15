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
  for (Index  = 0; Index < Cnt; Index++) {
    printf (" %s,", Strs[Index]);
  }
  printf ("\n");

}

//
// You are given a string array words and a binary array groups both of length n, where words[i] is associated with groups[i].
//
// Your task is to select the longest alternating subsequence from words. A subsequence of words is alternating if for any
//   two consecutive strings in the sequence, their corresponding elements in the binary array groups differ. Essentially,
//   you are to choose strings such that adjacent elements have non-matching corresponding bits in the groups array.
//
// Formally, you need to find the longest subsequence of an array of indices [0, 1, ..., n - 1] denoted as [i0, i1, ..., ik-1],
// such that groups[ij] != groups[ij+1] for each 0 <= j < k - 1 and then find the words corresponding to these indices.
//
// Return the selected subsequence. If there are multiple answers, return any of them.
//
// Note: The elements in words are distinct.
//
// Constraints:
//
// 1 <= n == words.length == groups.length <= 100
// 1 <= words[i].length <= 10
// groups[i] is either 0 or 1.
// words consists of distinct strings.
// words[i] consists of lowercase English letters.
//
//
// Runtime  0      ms     Beats  100.00%
// Memory   11.03  MB     Beats  66.67%
//
   /**
 * Note: The returned array must be malloced, assume caller calls free().
 */
char** getLongestSubsequence(char** words, int wordsSize, int* groups, int groupsSize, int* returnSize) {
  char  **Result;
  int   Value;
  int   Cnt;
  int   Index;

  Result    = malloc (wordsSize * sizeof (char *));
  Value = -1;
  Cnt   = 0;
  for (Index = 0; Index < wordsSize; Index++) {
    if (Value != groups[Index]) {
      Result[Cnt++] = words[Index];
      Value = groups[Index];
    }
  }

  *returnSize = Cnt;
  return Result;
}


int
main (
  void
  )
{

  int   Result;
  char  **Word1;
  int   Group1[] = {0,0,1};
  char  **Word2;
  int   Group2[] = {1,0,1,1};
  char  **Word3;
  int   Group3[] = {0};
  int   RetSize;
  char  **Buffer;
  char  **Result1;
  char  **Result2;
  char  **Result3;

  int  Row;
  int  Col;

  //
  // Example 1:
  //
  // Input: words = ["e","a","b"], groups = [0,0,1]
  //
  // Output: ["e","b"]
  //
  // Explanation: A subsequence that can be selected is ["e","b"] because groups[0] != groups[2].
  // Another subsequence that can be selected is ["a","b"] because groups[1] != groups[2]. It can be
  // demonstrated that the length of the longest subsequence of indices that satisfies the condition is 2.
  //
  // Example 2:
  //
  // Input: words = ["a","b","c","d"], groups = [1,0,1,1]
  //
  // Output: ["a","b","c"]
  //
  // Explanation: A subsequence that can be selected is ["a","b","c"] because groups[0] != groups[1]
  // and groups[1] != groups[2]. Another subsequence that can be selected is ["a","b","d"] because
  // groups[0] != groups[1] and groups[1] != groups[3]. It can be shown that the length of the longest
  // subsequence of indices that satisfies the condition is 3.
  //
  printf ("\n\n");

  Word1 = malloc (3 * sizeof (char *));
  Word1[0] = malloc (2 * sizeof (char));
  strcpy (Word1[0], "e");
  Word1[1] = malloc (2 * sizeof (char));
  strcpy (Word1[1], "a");
  Word1[2] = malloc (2 * sizeof (char));
  strcpy (Word1[2], "b");


  Result1 = getLongestSubsequence (Word1, 3, Group1, sizeof(Group1) / sizeof(int), &RetSize);
  if (RetSize == 2 && strcmp (Result1[0], "e") == 0 && strcmp (Result1[1], "b") == 0) {
    printf ("The getLongestSubsequence result is passed and it is\n");
    PrintStr (Result1, RetSize);
  } else {
    printf ("The getLongestSubsequence result is failed and it is\n");
    PrintStr (Result1, RetSize);
  }



  Word3 = malloc (1 * sizeof (char *));
  Word3[0] = malloc (2 * sizeof (char));
  strcpy (Word3[0], "c");

  Result3 = getLongestSubsequence (Word3, 1, Group3, sizeof(Group3) / sizeof(int), &RetSize);
  if (RetSize == 1 && strcmp (Result1[0], "c") == 0) {
    printf ("The getLongestSubsequence result is passed and it is\n");
    PrintStr (Result3, RetSize);
  } else {
    printf ("The getLongestSubsequence result is failed and it is\n");
    PrintStr (Result3, RetSize);
  }





}