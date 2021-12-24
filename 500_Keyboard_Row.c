#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

void
PrintStringArray (char **matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %s\n", matrix[Row]);
  }
  printf ("\n");
}

//
//"qwertyuiop" denote as 1, "asdfghjkl" as 2 and "zxcvbnm" denote as 3
//
// 'a' is 0x61 and 'A' is 0x41
//
char mTable[128] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                    0, 2, 3, 3, 2, 1, 2, 2, 2, 1, 2, 2, 2, 3, 3, 1,
                    1, 1, 1, 2, 1, 1, 3, 1, 3, 1, 3, 0, 0, 0, 0, 0,
                    0, 2, 3, 3, 2, 1, 2, 2, 2, 1, 2, 2, 2, 3, 3, 1,
                    1, 1, 1, 2, 1, 1, 3, 1, 3, 1, 3, 0, 0, 0, 0, 0
                  };
//
// Given an array of strings words, return the words that can be typed using
// letters of the alphabet on only one row of American keyboard like the image below.
//
// In the American keyboard:
//
// the first row consists of the characters "qwertyuiop",
// the second row consists of the characters "asdfghjkl", and
// the third row consists of the characters "zxcvbnm".
//
char ** findWords(char ** words, int wordsSize, int* returnSize){
  int    UsedSize;
  char   **ReturnBuffer;
  int    Count;
  int    Index;
  int    Line;

  UsedSize = 0;
  ReturnBuffer = malloc (wordsSize * sizeof (char *));

  for (Count = 0; Count < wordsSize; Count++) {
    Line = mTable[words[Count][0]];
    for (Index = 1; words[Count][Index] != 0; Index++) {
      if (Line != mTable[words[Count][Index]]) {
        break;
      }
    }
    if (words[Count][Index] == 0) {
      ReturnBuffer[UsedSize++] = words[Count];
    }
  }
  *returnSize = UsedSize;
  return ReturnBuffer;

}
//
// Example 1:
//
// Input: words = ["Hello","Alaska","Dad","Peace"]
// Output: ["Alaska","Dad"]
// Example 2:
//
// Input: words = ["omk"]
// Output: []
// Example 3:
//
// Input: words = ["adsdf","sfd"]
// Output: ["adsdf","sfd"]
//
void
main (
  void
  )
{
  char  *Nums1[4] = {"Hello","Alaska","Dad","Peace"};
  char  *Nums2[1] = {"omk"};
  char  *Nums3[2] = {"adsdf","sfd"};
  char  **ReturnBuffer;
  int   ReturnSize;

  ReturnBuffer = findWords (Nums1, 4, &ReturnSize);
  PrintStringArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = findWords (Nums2, 1, &ReturnSize);
  PrintStringArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = findWords (Nums3, 2, &ReturnSize);
  PrintStringArray (ReturnBuffer, ReturnSize);
}



