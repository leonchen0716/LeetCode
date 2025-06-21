#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

PrintTwoDimensionalArray (int ** matrix, int matrixSize, int matrixColSize) {

  int Row;
  int Col;

  printf ("\n ");
  for (Row = 0; Row < matrixSize; Row++) {
     printf ("    %c", Row + 'a');
  }
  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    printf ("%c", Row + 'a');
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
    printf ("  %d", matrix[Row]);
  }
  printf ("\n");
}


#if 0
typedef struct {
  int   Frequency;
  int   Cnt;
} PAIR;

void
PrintArrayPare (PAIR *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("Frequency=%d, Cnt=%d\n", matrix[Row].Frequency, matrix[Row].Cnt);
  }
  printf ("\n");
}

int cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}

//
// You are given a string word and an integer k.
//
// We consider word to be k-special if |freq(word[i]) - freq(word[j])| <= k for all indices i and j in the string.
//
// Here, freq(x) denotes the frequency of the character x in word, and |y| denotes the absolute value of y.
//
// Return the minimum number of characters you need to delete to make word k-special.
//
// Constraints:
//
// 1 <= word.length <= 10^5
// 0 <= k <= 10^5
//
// word consists only of lowercase English letters.
//
// Runtime  7     ms  Beats  33.33%
// Memory   11.30 MB  Beats  100.00
//
//
int minimumDeletions(char* word, int k) {
  int   Index;
  int   Record[26] = {0};
  int   Cnt;
  int   Offset;
  PAIR  *PairRecord;
  int  Res;
  int  Ans;
  int  Deleted;
  int  End;
  int  MinFreq;


  for (Index = 0; word[Index] != 0; Index++) {
    Record[word[Index] - 'a']++;
  }

  //
  // Sort appear frequency from low to high.
  //
  qsort (Record, 26, sizeof(int), cmp);
//  PrintArray (Record, 26);
  //
  // Build the pair record data to use brute force to check it.
  //
  Cnt = Record [0] == 0 ? 0 : 1;
  for (Index = 1; Index < 26; Index++) {
    if (Record[Index] != Record[Index - 1]) {
      Cnt++;
    }
  }
//  printf ("Cnt is %d\n", Cnt);
  PairRecord = calloc (Cnt, sizeof(PAIR));

  Offset = -1;
  if (Record [0] != 0) {
    Offset++;
    PairRecord[Offset].Frequency = Record[0];
    PairRecord[Offset].Cnt = 1;
  }
//  printf ("Offset is %d\n", Offset);
  for (Index = 1; Index < 26; Index++) {
    if (Record[Index] == 0) {
      continue;
    }
//    printf ("Index is %d\n", Index);
    if (Record[Index] != Record[Index - 1]) {
      Offset++;
      PairRecord[Offset].Frequency = Record[Index];
      PairRecord[Offset].Cnt = 1;
    } else {
//      printf ("Offset is %d\n", Offset);
      PairRecord[Offset].Cnt++;
    }
  }
//  PrintArrayPare (PairRecord, Cnt);
  Deleted = 0;
  Ans     = INT_MAX;
  for (Index = 0; Index < Cnt; Index++) {
    Res = Deleted;
    MinFreq = PairRecord[Index].Frequency;
    for (End = Cnt - 1; End > Index; End--) {
      if (PairRecord[End].Frequency - MinFreq <= k) {
        break;
      }
      Res += (PairRecord[End].Frequency - MinFreq - k) * PairRecord[End].Cnt;
    }
    if (Ans > Res) {
      Ans = Res;
    }
    Deleted += PairRecord[Index].Frequency * PairRecord[Index].Cnt;
  }

  return Ans;
}
#endif

//
// You are given a string word and an integer k.
//
// We consider word to be k-special if |freq(word[i]) - freq(word[j])| <= k for all indices i and j in the string.
//
// Here, freq(x) denotes the frequency of the character x in word, and |y| denotes the absolute value of y.
//
// Return the minimum number of characters you need to delete to make word k-special.
//
// Constraints:
//
// 1 <= word.length <= 10^5
// 0 <= k <= 10^5
//
// word consists only of lowercase English letters.
//
// Runtime  7     ms  Beats  33.33%
// Memory   11.30 MB  Beats  100.00
//
//
// Runtime  3     ms     Beats  66.67%
// Memory   11.44 MB     Beats  33.33%
//
int minimumDeletions(char* word, int k) {
  int   Index;
  int   Record[26] = {0};
  int  Ans;
  int  Deleted;
  int  Start;


  //
  // Simplify code to needn't use sort and extra structure.
  //
  for (Index = 0; word[Index] != 0; Index++) {
    Record[word[Index] - 'a']++;
  }
  Ans = INT_MAX;
  for (Index = 0; Index < 26; Index++) {
    if (Record[Index] == 0) {
      continue;
    }
    Deleted = 0;
    for (Start = 0; Start < 26; Start++) {
      if (Start == Index || Record[Start] == 0) {
        continue;
      }
      if (Record[Start] < Record[Index]) {
        Deleted +=  Record[Start];
      } else if (Record[Start] - Record[Index] > k) {
        Deleted += Record[Start] - Record[Index] - k;
      }
    }
    if (Deleted < Ans) {
      Ans = Deleted;
    }
  }

  return Ans;

}

int
main (
  void
  )
{
  char *Str1 = "aabcaba";
  char *Str2 = "dabdcbdcdcd";
  char *Str3 = "aaabaaa";
  char *Str4 = "uzzezzuzenzu";
  int Result;
  //
  // Example 1:
  //
  // Input: word = "aabcaba", k = 0
  //
  // Output: 3
  //
  // Explanation: We can make word 0-special by deleting 2 occurrences of "a" and 1 occurrence of "c". Therefore, word becomes equal to "baba" where freq('a') == freq('b') == 2.
  //
  // Example 2:
  //
  // Input: word = "dabdcbdcdcd", k = 2
  //
  // Output: 2
  //
  // Explanation: We can make word 2-special by deleting 1 occurrence of "a" and 1 occurrence of "d". Therefore, word becomes equal to "bdcbdcdcd" where freq('b') == 2, freq('c') == 3, and freq('d') == 4.
  //
  // Example 3:
  //
  // Input: word = "aaabaaa", k = 2
  //
  // Output: 1
  //
  // Explanation: We can make word 2-special by deleting 1 occurrence of "b". Therefore, word becomes equal to "aaaaaa" where each letter's frequency is now uniformly 6.
  //
  printf ("\n\n");

  Result = minimumDeletions (Str1, 0);
  if (Result == 3) {
    printf ("The test result is passed and the return value of minimumDeletions () is %d\n", Result);
  } else {
    printf ("The test result is failed. the expected return value of minimumDeletions () is %d, but the result is %d\n",3, Result);
  }

  Result = minimumDeletions (Str2, 2);
  if (Result == 2) {
    printf ("The test result is passed and the return value of minimumDeletions () is %d\n", Result);
  } else {
    printf ("The test result is failed. the expected return value of minimumDeletions () is %d, but the result is %d\n",2, Result);
  }

  Result = minimumDeletions (Str3, 2);
  if (Result == 1) {
    printf ("The test result is passed and the return value of minimumDeletions () is %d\n", Result);
  } else {
    printf ("The test result is failed. the expected return value of minimumDeletions () is %d, but the result is %d\n",1, Result);
  }

  Result = minimumDeletions (Str4, 0);
  if (Result == 6) {
    printf ("The test result is passed and the return value of minimumDeletions () is %d\n", Result);
  } else {
    printf ("The test result is failed. the expected return value of minimumDeletions () is %d, but the result is %d\n",6, Result);
  }

  return 0;
}