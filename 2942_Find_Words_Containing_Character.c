#include <stdio.h>
#include <stdLib.h>
#include <stdbool.h>

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

//
// You are given a 0-indexed array of strings words and a character x.
//
// Return an array of indices representing the words that contain the character x.
//
// Note that the returned array may be in any order.
//
// Constraints:
//
// 1 <= words.length <= 50
// 1 <= words[i].length <= 50
// x is a lowercase English letter.
// words[i] consists only of lowercase English letters.
//
// Runtime  0     ms   Beats  100.00%
// Memory   12.34 MB   Beats  53.01%
//
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* findWordsContaining(char** words, int wordsSize, char x, int* returnSize) {
  int   Cnt;
  int   Index;
  int   C;
  int   *Buffer;

  Buffer = malloc (wordsSize * sizeof(int));
  Cnt = 0;
  for (Index = 0; Index < wordsSize; Index++) {
    for (C = 0; words[Index][C] != 0; C++) {
      if (words[Index][C] == x) {
        Buffer[Cnt++] = Index;
        break;
      }
    }
  }
  *returnSize = Cnt;
  return Buffer;

}


void
main (
  void
  )
{
  char words1[2][10] = {"leet","code"};
  int  Result1[2] = {0,1};
  char words2[4][10] = {"abc","bcd","aaaa","cbc"};
  int  Result2[2] = {0,2};
  char words3[4][10] = {"abc","bcd","aaaa","cbc"};
  char **words;
  int  RetSize;
  int  *RetBuffer;
  int  Index;
  //
  // Example 1:
  // Input: words = ["leet","code"], x = "e"
  // Output: [0,1]
  // Explanation: "e" occurs in both words: "leet", and "code". Hence, we return indices 0 and 1.
  // Example 2:
  //
  // Input: words = ["abc","bcd","aaaa","cbc"], x = "a"
  // Output: [0,2]
  // Explanation: "a" occurs in "abc", and "aaaa". Hence, we return indices 0 and 2.
  // Example 3:
  //
  // Input: words = ["abc","bcd","aaaa","cbc"], x = "z"
  // Output: []
  // Explanation: "z" does not occur in any of the words. Hence, we return an empty array.
  //
  words = malloc (2 * sizeof (char *));
  for (Index = 0; Index < 2; Index++) {
    words[Index] = malloc (10);
    strcpy (words[Index], words1[Index]);
  }

  RetBuffer = findWordsContaining ((char **)words, 2, 'e', &RetSize);
  if (RetSize == sizeof (Result1) / sizeof(int) && memcmp (Result1, RetBuffer,sizeof (Result1) / sizeof(int)) == 0) {
    printf ("The Test result is passed and data is :\n");
    PrintArray (RetBuffer, RetSize);
  } else {
    printf ("The expected data is :\n");
    PrintArray (Result1, sizeof(Result1) / sizeof(int));
    printf ("But the data is :\n");
    PrintArray (RetBuffer, RetSize);
    printf ("The result is failed!!!\n");
  }


  words = malloc (4 * sizeof (char *));
  for (Index = 0; Index < 4; Index++) {
    words[Index] = malloc (10);
    strcpy (words[Index], words2[Index]);
  }

  RetBuffer = findWordsContaining ((char **)words, 4, 'a', &RetSize);
  if (RetSize == sizeof (Result2) / sizeof(int) && memcmp (Result2, RetBuffer,sizeof (Result2) / sizeof(int)) == 0) {
    printf ("The Test result is passed and data is :\n");
    PrintArray (RetBuffer, RetSize);
  } else {
    printf ("The expected data is :\n");
    PrintArray (Result2, sizeof(Result2) / sizeof(int));
    printf ("But the data is :\n");
    PrintArray (RetBuffer, RetSize);
    printf ("The result is failed!!!\n");
  }

  words = malloc (4 * sizeof (char *));
  for (Index = 0; Index < 4; Index++) {
    words[Index] = malloc (10);
    strcpy (words[Index], words3[Index]);
  }

  RetBuffer = findWordsContaining ((char **)words, 4, 'z', &RetSize);
  if (RetSize == 0) {
    printf ("The Test result is passed and data is empty.\n");
  } else {
    printf ("The expected data is :\n");
    PrintArray (Result2, sizeof(Result2) / sizeof(int));
    printf ("But the data is :\n");
    PrintArray (RetBuffer, RetSize);
    printf ("The result is failed!!!\n");
  }

}