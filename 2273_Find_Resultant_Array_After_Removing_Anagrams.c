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

PrintTwoDimensionalBool (bool ** matrix, int matrixSize, int matrixColSize) {

  int Row;
  int Col;

  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixColSize; Col++) {
       printf ("  %3d", matrix [Row][Col] ? 1 : 0);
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

void
PrintlldArray (long long *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3lld", matrix[Row]);
  }
  printf ("\n");
}

void UpdateTable (char *Str, int *R) {

  memset (R, 0, sizeof (int) * 26);
  for (int i = 0; Str[i] != 0; i++) {
    R[Str[i] - 'a']++;
  }
}
#define SWAP(a, b) {int *Temp; Temp = a; a = b; b = Temp;}
//
// You are given a 0-indexed string array words, where words[i] consists of lowercase English letters.
//
// In one operation, select any index i such that 0 < i < words.length and words[i - 1] and words[i] are
// anagrams, and delete words[i] from words. Keep performing this operation as long as you can select an
// index that satisfies the conditions.
//
// Return words after performing all operations. It can be shown that selecting the indices for each operation
// in any arbitrary order will lead to the same result.
//
// An Anagram is a word or phrase formed by rearranging the letters of a different word or phrase using all the
// original letters exactly once. For example, "dacb" is an anagram of "abdc".
//
// Constraints:
//
// 1 <= words.length <= 100
// 1 <= words[i].length <= 10
// words[i] consists of lowercase English letters.
//
// Runtime  0     ms  Beats  100.00%
// Memory   9.59  MB  Beats  87.50%
//

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
char** removeAnagrams(char** words, int wordsSize, int* returnSize) {
  int  *R1;
  int  *R2;
  int  Size;
  char **Res;

  R1     = malloc (26 * sizeof (int));
  R2     = malloc (26 * sizeof (int));
  Res    = malloc (wordsSize * sizeof (char *));

  Size   = 1;
  Res[0] = words[0];
  UpdateTable (words[0], R1);
  for (int i = 1; i < wordsSize; i++) {
    UpdateTable (words[i], R2);
    if (memcmp (R1, R2, sizeof (int) * 26) == 0) {
      continue;
    }
    SWAP (R1, R2);
    Res[Size++] = words[i];
  }

  free (R1);
  free (R2);
  *returnSize = Size;
  return Res;
}

bool IsMatch (char **Str1, char **Str2, int Size) {

  for (int i = 0; i < Size; i++) {
    for (int j = 0; Str1[i][j] != 0; j++) {
      if (Str1[i][j] != Str2[i][j]) {
        return false;
      }
    }
  }

  return true;
}

int
main (
  void
  )
{
  char          *Strs1[] = {"abba","baba","bbaa","cd","cd"};
  char          *Strs2[] = {"a","b","c","d","e"};
  char          *Res1[] = {"abba","cd"};
  char          *Res2[] = {"a","b","c","d","e"};
  int           RetSize;
  char          **Res;
  //
  // Example 1:
  //
  // Input: words = ["abba","baba","bbaa","cd","cd"]
  // Output: ["abba","cd"]
  // Explanation:
  // One of the ways we can obtain the resultant array is by using the following operations:
  // - Since words[2] = "bbaa" and words[1] = "baba" are anagrams, we choose index 2 and delete words[2].
  //   Now words = ["abba","baba","cd","cd"].
  // - Since words[1] = "baba" and words[0] = "abba" are anagrams, we choose index 1 and delete words[1].
  //   Now words = ["abba","cd","cd"].
  // - Since words[2] = "cd" and words[1] = "cd" are anagrams, we choose index 2 and delete words[2].
  //   Now words = ["abba","cd"].
  // We can no longer perform any operations, so ["abba","cd"] is the final answer.
  // Example 2:
  //
  // Input: words = ["a","b","c","d","e"]
  // Output: ["a","b","c","d","e"]
  // Explanation:
  // No two adjacent strings in words are anagrams of each other, so no operations are performed.
  //
  printf ("\n\n");


  Res = removeAnagrams (Strs1, sizeof (Strs1) / sizeof (char *), &RetSize);
  if (RetSize == 2 && IsMatch (Res, Res1, RetSize)) {
    printf ("The test reuslt is passed and the result is:\n");
    PrintStrings (Res, RetSize);
  } else {
    printf ("The test reuslt is failed, the expected result is:\n");
    PrintStrings (Res1, sizeof (Res1) / sizeof (char *));
    printf ("But the esult is:\n");
    PrintStrings (Res, RetSize);
  }

  Res = removeAnagrams (Strs2, sizeof (Strs2) / sizeof (char *), &RetSize);
  if (RetSize == 5 && IsMatch (Res, Res2, RetSize)) {
    printf ("The test reuslt is passed and the result is:\n");
    PrintStrings (Res, RetSize);
  } else {
    printf ("The test reuslt is failed, the expected result is:\n");
    PrintStrings (Res2, sizeof (Res2) / sizeof (char *));
    printf ("But the esult is:\n");
    PrintStrings (Res, RetSize);
  }

  return 0;
}