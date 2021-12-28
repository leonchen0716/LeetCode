#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

typedef struct {
  char  *Str;
  int   Len;
} INFO;


int cmp(const void *a, const void *b)
{
  INFO *A =  (INFO *)a;
  INFO *B =  (INFO *)b;
  int  Index;

  if (A->Len != B->Len) {
    return B->Len - A->Len;
  }
  for (Index = 0; A->Str[Index] != 0; Index++) {
    if (A->Str[Index] != B->Str[Index]) {
      return A->Str[Index] - B->Str[Index];
    }
  }
  return 0;
}

bool FoundInDic (char *Str, char *Dic) {
  int SIndex;
  int DIndex;

  SIndex = 0;
  DIndex = 0;
  while (Str[SIndex] != 0 && Dic[DIndex] != 0) {
    if (Str[SIndex] == Dic[DIndex]) {
      SIndex++;
      DIndex++;
    } else {
      SIndex++;
    }
  }
  if (Dic[DIndex] == 0) {
    return true;
  }
  return false;
}

//
// Given a string s and a string array dictionary, return the longest string in the dictionary
// that can be formed by deleting some of the given string characters. If there is more than
// one possible result, return the longest word with the smallest lexicographical order.
// If there is no possible result, return the empty string.
//
// Runtime: 28 ms
// Memory Usage: 10.4 MB
//
char * findLongestWord(char * s, char ** dictionary, int dictionarySize){
  INFO   *DicInfo;
  int    Index;
  char   *RetBuffer;

  DicInfo = malloc (dictionarySize * sizeof (INFO));
  for (Index = 0; Index < dictionarySize; Index++) {
    DicInfo[Index].Str = dictionary[Index];
    DicInfo[Index].Len = strlen (dictionary[Index]);
  }
  qsort (DicInfo, dictionarySize, sizeof (INFO), cmp);

  for (Index = 0; Index < dictionarySize; Index++) {
    if (FoundInDic (s, DicInfo[Index].Str)) {
      RetBuffer = malloc (DicInfo[Index].Len + 1);
      strcpy (RetBuffer, DicInfo[Index].Str);
      free (DicInfo);
      return RetBuffer;
    }
  }
  free (DicInfo);
  RetBuffer = malloc (1);
  RetBuffer[0] = 0;
  return RetBuffer;
}
//
// Example 1:
//
// Input: s = "abpcplea", dictionary = ["ale","apple","monkey","plea"]
// Output: "apple"
// Example 2:
//
// Input: s = "abpcplea", dictionary = ["a","b","c"]
// Output: "a"
//
void
main (
  void
  )
{
  char  *Strs1[4] = {"ale","apple","monkey","plea"};
  char  *Strs2[3] = {"a","b","c"};


  printf ("findLongestWord is %s\n", findLongestWord ("abpcplea", Strs1, 4));
  printf ("findLongestWord is %s\n", findLongestWord ("abpcplea", Strs2, 3));
}



