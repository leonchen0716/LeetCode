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
bool IsVowels (char c) {
  if (c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U' ||
      c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
    return true;
  }
  return false;
}


int cmp(const void *a, const void *b)
{
 return *(char *)a - *(char *)b;
}

//
//Given a 0-indexed string s, permute s to get a new string t such that:
//
//All consonants remain in their original places. More formally, if there is an index i with 0 <= i < s.length such
//  that s[i] is a consonant, then t[i] = s[i].
//The vowels must be sorted in the nondecreasing order of their ASCII values. More formally, for pairs of indices i, j
//with 0 <= i < j < s.length such that s[i] and s[j] are vowels, then t[i] must not have a higher ASCII value than t[j].
//Return the resulting string.
//
//The vowels are 'a', 'e', 'i', 'o', and 'u', and they can appear in lowercase or uppercase. Consonants comprise all
//letters that are not vowels.
//
//Constraints:
//
//1 <= s.length <= 105
//s consists only of letters of the English alphabet in uppercase and lowercase.
//
// Runtime  45    ms  Beats  65.71%
// Memory   13.06 MB  Beats  28.57%
//
char* sortVowels(char* s) {
  int         VowelsCnt;
  int         *IndexRecord;
  char        *CharRecord;

  //
  // Check other solutions, it seems that we can use method without sorting to do this.
  // Let me try it.
  //
  VowelsCnt = 0;

  for (int i = 0; s[i] != 0; i++) {
    if (IsVowels (s[i])) {
     VowelsCnt++;
    }
  }
  if (VowelsCnt == 0) {
    return s;
  }

  IndexRecord = malloc (VowelsCnt * sizeof (int));
  CharRecord = malloc (VowelsCnt * sizeof (char));
  VowelsCnt = 0;
  for (int i = 0; s[i] != 0; i++) {
    if (IsVowels (s[i])) {
      IndexRecord[VowelsCnt] = i;
      CharRecord[VowelsCnt] = s[i];
      VowelsCnt++;
    }
  }
  qsort(CharRecord, VowelsCnt, sizeof(char), cmp);

  for (int i = 0; i < VowelsCnt; i++) {
    s[IndexRecord[i]] =  CharRecord[i];
  }
  free (IndexRecord);
  free (CharRecord);
  return s;
}
#endif

#if 0
bool IsVowels (char c) {
  if (c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U' ||
      c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u') {
    return true;
  }
  return false;
}

//
//Given a 0-indexed string s, permute s to get a new string t such that:
//
//All consonants remain in their original places. More formally, if there is an index i with 0 <= i < s.length such
//  that s[i] is a consonant, then t[i] = s[i].
//The vowels must be sorted in the nondecreasing order of their ASCII values. More formally, for pairs of indices i, j
//with 0 <= i < j < s.length such that s[i] and s[j] are vowels, then t[i] must not have a higher ASCII value than t[j].
//Return the resulting string.
//
//The vowels are 'a', 'e', 'i', 'o', and 'u', and they can appear in lowercase or uppercase. Consonants comprise all
//letters that are not vowels.
//
//Constraints:
//
//1 <= s.length <= 105
//s consists only of letters of the English alphabet in uppercase and lowercase.
//
// Runtime  9     ms   Beats  77.14%
// Memory   10.31 MB   Beats  97.14%
//
char* sortVowels(char* s) {
  int         Record[10] = {0};
  char        *VowelStr = "AEIOUaeiou";
  int         Index;

  //
  // Check other solutions, it seems that we can use method without sorting to do this.
  // Let me try it.
  //
  for (int i = 0; s[i] != 0; i++) {
    for (int j = 0; j < 10; j++) {
      if (s[i] == VowelStr[j]) {
        Record[j]++;
        break;
      }
    }
  }
  Index = 0;
  for (int i = 0; i < 10; i++) {
    while (Record[i] != 0) {
      if (IsVowels (s[Index])) {
        s[Index] = VowelStr[i];
        Record[i]--;
      }
      Index++;
    }
  }
  return s;
}
#endif
//
//Given a 0-indexed string s, permute s to get a new string t such that:
//
//All consonants remain in their original places. More formally, if there is an index i with 0 <= i < s.length such
//  that s[i] is a consonant, then t[i] = s[i].
//The vowels must be sorted in the nondecreasing order of their ASCII values. More formally, for pairs of indices i, j
//with 0 <= i < j < s.length such that s[i] and s[j] are vowels, then t[i] must not have a higher ASCII value than t[j].
//Return the resulting string.
//
//The vowels are 'a', 'e', 'i', 'o', and 'u', and they can appear in lowercase or uppercase. Consonants comprise all
//letters that are not vowels.
//
//Constraints:
//
//1 <= s.length <= 105
//s consists only of letters of the English alphabet in uppercase and lowercase.
//
//Runtime 13    ms   Beats  71.43%
//Memory  12.70 MB   Beats  28.57%
//
char* sortVowels(char* s) {
  int         Record[10] = {0};
  char        *VowelStr = "AEIOUaeiou";
  int         *IndexRecord;
  int         VowelCnt;


  IndexRecord = malloc (strlen (s) * sizeof (int));
  VowelCnt = 0;
  //
  // Check other solutions, it seems that we can use method without sorting to do this.
  // Let me try it.
  //
  for (int i = 0; s[i] != 0; i++) {
    for (int j = 0; j < 10; j++) {
      if (s[i] == VowelStr[j]) {
        Record[j]++;
        IndexRecord[VowelCnt++] = i;
        break;
      }
    }
  }
  VowelCnt = 0;
  for (int i = 0; i < 10; i++) {
    while (Record[i] != 0) {
      s[IndexRecord[VowelCnt++]] = VowelStr[i];
      Record[i]--;
    }
  }
  free (IndexRecord);
  return s;
}

int
main (
  void
  )
{
  char  *Result;
  char  *Result1 = "lEOtcede";
  char  *Result2 = "lYmpH";
  char  *Str1 = "lEetcOde";
  char  *Str2 = "lYmpH";
  //
  //Example 1:
  //
  //Input: s = "lEetcOde"
  //Output: "lEOtcede"
  //Explanation: 'E', 'O', and 'e' are the vowels in s; 'l', 't', 'c', and 'd' are all consonants. The vowels are sorted according to their ASCII values, and the consonants remain in the same places.
  //Example 2:
  //
  //Input: s = "lYmpH"
  //Output: "lYmpH"
  //Explanation: There are no vowels in s (all characters in s are consonants), so we return "lYmpH".
  //
  printf ("\n\n");

  Result = sortVowels (Str1);
  if (strcmp (Result, Result1) == 0) {
    printf ("The test reuslt is passed and the result is \"%s\"\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is \"%s\" but the result is \"%s\"\n", Result1, Result);
  }


  Result = sortVowels (Str2);
  if (strcmp (Result, Result2) == 0) {
    printf ("The test reuslt is passed and the result is \"%s\"\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is \"%s\" but the result is \"%s\"\n", Result2, Result);
  }

  return 0;
}