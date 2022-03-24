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

typedef struct {
  char  *Str;
  int   Count;
} INFO;

void
PrintStringArray (char **matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %s\n", matrix[Row]);
  }
  printf ("\n");
}


void
PrintStringArray2 (INFO *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %s\n", matrix[Row].Str);
  }
  printf ("\n");
}

void
PrintCountArray2 (INFO *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %d", matrix[Row].Count);
  }
  printf ("\n");
}

int cmp(const void *a, const void *b)
{
  char  *StrA;
  char  *StrB;
  int   Index;

  StrA = ((INFO *)a)->Str;
  StrB = ((INFO *)b)->Str;
  for (Index = 0; StrA[Index] != 0; Index++) {
    if (StrA[Index] != StrB[Index]) {
      return StrA[Index] - StrB[Index];
    }
  }
  return StrA[Index] - StrB[Index];
}


int cmp2(const void *a, const void *b)
{
  INFO  *InfoA;
  INFO  *InfoB;

  InfoA = (INFO *)a;
  InfoB = (INFO *)b;

  if (InfoA->Count != InfoB->Count) {
    return InfoB->Count - InfoA->Count;
  }
  return strcmp (InfoA->Str, InfoB->Str);
}

//
// Given an array of strings words and an integer k, return the k most frequent strings.
//
// Return the answer sorted by the frequency from highest to lowest. Sort the words with
// the same frequency by their lexicographical order.
//
// Runtime: 31 ms
// Memory Usage: 7.9 MB
//
char ** topKFrequent(char ** words, int wordsSize, int k, int* returnSize){
  INFO  *Info;
  char  **RetStrs;
  int   Index;
  int   Start;
  int   End;
  int   Index2;
  int   Count;


  RetStrs = malloc (k * sizeof (char *));
  *returnSize = k;

  Info = calloc (wordsSize, sizeof (INFO));
  for (Index = 0; Index < wordsSize; Index++) {
    Info[Index].Str = words[Index];
  }
  qsort(Info, wordsSize, sizeof(INFO), cmp);
  Count = 0;
  Info[0].Count = ++Count;
  Start = 0;
  End   = 0;
  for (Index = 1; Index < wordsSize; Index++) {
    if (strcmp (Info[Index - 1].Str, Info[Index].Str) == 0)  {
      Info[Index].Count = ++Count;
      End = Index;
    } else {
      for (Index2 = Start; Index2 < End; Index2++) {
        Info[Index2].Count = Count;
      }
      Info[Index].Count = 1;
      Start = Index;
      End = Index;
      Count = 1;
    }
  }
  for (Index2 = Start; Index2 < End; Index2++) {
    Info[Index2].Count = Count;
  }
//  PrintStringArray2 (Info, wordsSize);
//  PrintCountArray2 (Info, wordsSize);
  qsort(Info, wordsSize, sizeof(INFO), cmp2);
//  PrintStringArray2 (Info, wordsSize);
//  PrintCountArray2 (Info, wordsSize);

  Index = 0;
  for (Count = 0; Count < k; Count++) {
    RetStrs[Count] = Info[Index].Str;
    Index += Info[Index].Count;
  }
  return RetStrs;

}

//
// Example 1:
//
// Input: words = ["i","love","leetcode","i","love","coding"], k = 2
// Output: ["i","love"]
// Explanation: "i" and "love" are the two most frequent words.
// Note that "i" comes before "love" due to a lower alphabetical order.
// Example 2:
//
// Input: words = ["the","day","is","sunny","the","the","the","sunny","is","is"], k = 4
// Output: ["the","is","sunny","day"]
// Explanation: "the", "is", "sunny" and "day" are the four most frequent words, with the number of occurrence being 4, 3, 2 and 1 respectively.
//
void
main (
  void
  )
{
  char  *Strs1[] = {"i","love","leetcode","i","love","coding"};
  char  *Strs2[] = {"the","day","is","sunny","the","the","the","sunny","is","is"};
  int   RetSize;
  char **RetStrs;

  RetStrs = topKFrequent (Strs1, 6, 2, &RetSize);
  PrintStringArray (RetStrs, RetSize);
  RetStrs = topKFrequent (Strs2, 10, 4, &RetSize);
  PrintStringArray (RetStrs, RetSize);
}


