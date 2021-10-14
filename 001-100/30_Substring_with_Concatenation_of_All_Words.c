#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>


//
// First version of code, can do some optimization.
// 1. Reduce unnecessary compare.
// 2. Reduce memory usage by not allocate whole string for result
//
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
//int* findSubstring(char * s, char ** words, int wordsSize, int* returnSize){
//  int   *RecordSameWord;
//  bool  *RecordFlag;
//  int   Index1;
//  int   Index2;
//  int   Index;
//  int   WordLen;
//  int   StringLen;
//  int   Column;
//  int   Row;
//  bool  **Dp;
//  int   EndOfSearch;
//  int   *Result;
//  int   ResultCount;
//
//
//  *returnSize = 0;
//  if (wordsSize == 0) {
//    return NULL;
//  }
//  WordLen = strlen (words[0]);
//  StringLen = strlen (s);
//  if (StringLen < WordLen) {
//    return NULL;
//  }
//
//  //
//  // Record the same word in words first.
//  //
//  RecordSameWord = (int *)malloc (wordsSize * sizeof (int));
//  memset (RecordSameWord, 0, wordsSize * sizeof (int));
//  if (wordsSize >= 2) {
//    for (Index1 = 0; Index1 < wordsSize - 1; Index1++) {
//      for (Index2 = Index1 + 1; Index2 < wordsSize; Index2++) {
//        if (memcmp (words[Index1], words[Index2], WordLen) == 0) {
//          RecordSameWord[Index1] = Index2;
//          break;
//        }
//      }
//    }
//  }
//  //
//  // Uisng dynmaic programing method to save the compare result first
//  //
//  //
//  // 1. Initial DP two dimensional array
//  //
//  Column = StringLen - WordLen + 1;
//  Row = wordsSize + 1;
//  Dp = (bool **) malloc (Column * sizeof (bool *));
//  for(Index1 = 0; Index1 < Column; Index1++) {
//    Dp[Index1] = (bool *) malloc (Row);
//    memset (Dp[Index1], 0, Row);
//  }
//  //
//  // For colum, is the every start address of string
//  // For Row, inidcates the address whether matchs the word in words
//  //          the last item in the Row indicates having any matched word.
//  //
//  for (Index1 = 0; Index1 < Column; Index1++) {
//    for (Index2 = 0; Index2 < wordsSize; Index2++) {
//      if (memcmp (&s[Index1], words[Index2], WordLen) == 0) {
//         Dp[Index1][Index2] = true;
//         while (RecordSameWord[Index2] != 0) {
//           Index2 = RecordSameWord[Index2];
//           Dp[Index1][Index2] = true;
//         }
//         Dp[Index1][wordsSize] = true;
//         break;
//      }
//    }
//  }
//  RecordFlag = (bool *)malloc (wordsSize * sizeof (bool));
//  memset (RecordFlag, 0, wordsSize * sizeof (bool));
//  EndOfSearch = StringLen + 1 - WordLen * wordsSize;
//  Result = (int *)malloc (StringLen * sizeof (int));
//  ResultCount = 0;
//  for (Index1 = 0; Index1 < EndOfSearch; Index1++) {
//    for (Index2 = 0; Index2 < wordsSize; Index2++) {
//      if (!Dp[Index1 + Index2 * WordLen][wordsSize]) {
//        break;
//      }
//    }
//    if (Index2 == wordsSize) {
//      for (Index2 = 0; Index2 < wordsSize; Index2++) {
//        for (Index = 0; Index < wordsSize; Index++) {
//          if (Dp[Index1 + Index2 * WordLen][Index] && !RecordFlag[Index]) {
//            RecordFlag[Index] = true;
//            break;
//          }
//        }
//        if (Index == wordsSize) {
//          memset (RecordFlag, 0, wordsSize * sizeof (bool));
//          break;
//        }
//      }
//      if (Index2 == wordsSize) {
//        Result[ResultCount++] = Index1;
//      }
//      memset (RecordFlag, 0, wordsSize * sizeof (bool));
//    }
//  }
//  *returnSize = ResultCount;
//  free (RecordSameWord);
//  free (RecordFlag);
//  for(Index = 0; Index < Column; Index++) {
//    free (Dp[Index]);
//  }
//  free (Dp);
//  return Result;
//}

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* findSubstring(char * s, char ** words, int wordsSize, int* returnSize){
  int   *RecordSameWord;
  bool  *RecordFlag;
  int   Index1;
  int   Index2;
  int   Index;
  int   WordLen;
  int   StringLen;
  int   Column;
  int   Row;
  bool  **Dp;
  int   EndOfSearch;
  int   *Result;
  int   ResultCount;
  int   BaseSize;


  *returnSize = 0;
  if (wordsSize == 0) {
    return NULL;
  }
  WordLen = strlen (words[0]);
  StringLen = strlen (s);
  if (StringLen < WordLen) {
    return NULL;
  }

  //
  // Record the same word in words first.
  //
  RecordSameWord = (int *)malloc (wordsSize * sizeof (int));
  memset (RecordSameWord, 0, wordsSize * sizeof (int));
  if (wordsSize >= 2) {
    for (Index1 = 0; Index1 < wordsSize - 1; Index1++) {
      for (Index2 = Index1 + 1; Index2 < wordsSize; Index2++) {
        if (memcmp (words[Index1], words[Index2], WordLen) == 0) {
          RecordSameWord[Index1] = Index2;
          break;
        }
      }
    }
  }
  //
  // Uisng dynmaic programing method to save the compare result first
  //
  //
  // 1. Initial DP two dimensional array
  //
  Column = StringLen - WordLen + 1;
  Row = wordsSize + 1;
  Dp = (bool **) malloc (Column * sizeof (bool *));
  for(Index1 = 0; Index1 < Column; Index1++) {
    Dp[Index1] = (bool *) malloc (Row);
    memset (Dp[Index1], 0, Row);
  }
  //
  // For colum, is the every start address of string
  // For Row, inidcates the address whether matchs the word in words
  //          the last item in the Row indicates having any matched word.
  //
  for (Index1 = 0; Index1 < Column; Index1++) {
    for (Index2 = 0; Index2 < wordsSize; Index2++) {
      if (memcmp (&s[Index1], words[Index2], WordLen) == 0) {
         Dp[Index1][Index2] = true;
         while (RecordSameWord[Index2] != 0) {
           Index2 = RecordSameWord[Index2];
           Dp[Index1][Index2] = true;
         }
         Dp[Index1][wordsSize] = true;
         break;
      }
    }
  }
  RecordFlag = (bool *)malloc (wordsSize * sizeof (bool));
  memset (RecordFlag, 0, wordsSize * sizeof (bool));
  EndOfSearch = StringLen + 1 - WordLen * wordsSize;
  BaseSize = 0x10;
  Result = (int *)malloc (BaseSize * sizeof (int));
  ResultCount = 0;
  for (Index1 = 0; Index1 < EndOfSearch; Index1++) {
    for (Index2 = 0; Index2 < wordsSize; Index2++) {
      if (!Dp[Index1 + Index2 * WordLen][wordsSize]) {
        break;
      }
    }
    if (Index2 == wordsSize) {
      for (Index2 = 0; Index2 < wordsSize; Index2++) {
        for (Index = 0; Index < wordsSize; Index++) {
          if (Dp[Index1 + Index2 * WordLen][Index] && !RecordFlag[Index]) {
            RecordFlag[Index] = true;
            break;
          }
        }
        if (Index == wordsSize) {
          memset (RecordFlag, 0, wordsSize * sizeof (bool));
          break;
        }
      }
      if (Index2 == wordsSize) {
			  if (ResultCount == BaseSize) {
			  	BaseSize *= 2;
			  	Result = (int*)realloc(Result, BaseSize * sizeof(int));
			  }
        Result[ResultCount++] = Index1;
        memset (RecordFlag, 0, wordsSize * sizeof (bool));
      }
    }
  }
  *returnSize = ResultCount;
  free (RecordSameWord);
  free (RecordFlag);
  for(Index = 0; Index < Column; Index++) {
    free (Dp[Index]);
  }
  free (Dp);
  return Result;

//  for (Index1 = 0; Index1 < WordLen; Index1++) {
//    for (Index2 = Index1; Index2 < EndOfSearch; Index2 += WordLen) {
//      for (Index = 0; Index < wordsSize; Index++) {
//        if (!Dp[Index2 + Index * WordLen][wordsSize]) {
//          Index2 = Index2 + (Index + wordsSize) * WordLen;
//          break;
//        }
//      }
//    }
//  }
}

main (
  void
  )
{
  char  *Str1 = "barfoothefoobarman";
  char  *words1[2] = {"foo","bar"};
  char  *Str2 = "barfoofoobarthefoobarman";
  char  *words2[3] = {"bar","foo","the"};
  char  *Str3 = "wordgoodgoodgoodbestword";
  char  *words3[4] = {"word","good","best","good"};
  char  *Str4 = "wordtestword";
  char  *words4[3] = {"test", "word", "word"};
  int   ReturnSize;
  int   *ReturnArray;
  int   Index;

  ReturnArray = findSubstring (Str1, words1, 2, &ReturnSize);

  //
  // The expected value is [0, 9]
  //
  printf ("\nFind substring from %s ......\n", Str1);
  for (Index = 0; Index < ReturnSize; Index++) {
     printf ("%d   ", ReturnArray[Index]);
  }
  printf ("\n");

  ReturnArray = findSubstring (Str2, words2, 3, &ReturnSize);
  //
  // The expected value is [6, 9, 12]
  //
  printf ("\nFind substring from %s ......\n", Str2);
  for (Index = 0; Index < ReturnSize; Index++) {
     printf ("%d   ", ReturnArray[Index]);
  }
  printf ("\n");


  ReturnArray = findSubstring (Str3, words3, 4, &ReturnSize);
  //
  // The expected value is [8]
  //
  printf ("\nFind substring from %s ......\n", Str2);
  for (Index = 0; Index < ReturnSize; Index++) {
     printf ("%d   ", ReturnArray[Index]);
  }
  printf ("\n");


  ReturnArray = findSubstring (Str4, words4, 3, &ReturnSize);
  //
  // The expected value is [0]
  //
  printf ("\nFind substring from %s ......\n", Str2);
  for (Index = 0; Index < ReturnSize; Index++) {
     printf ("%d   ", ReturnArray[Index]);
  }
  printf ("\n");

}