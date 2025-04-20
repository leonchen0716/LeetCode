#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"
#if 0
typedef struct {
  int            Id;
  int            Count;
  UT_hash_handle hh;
} HASH_DATA;

HASH_DATA    *t;

HASH_DATA *FindValue (int Value) {
    HASH_DATA     *Data;
    HASH_FIND_INT(t, &Value, Data);
    return Data;
}

HASH_DATA * AddValue (int Value) {

  if(FindValue(Value) == NULL){
     HASH_DATA *Data = (HASH_DATA *)malloc (sizeof(HASH_DATA));
     Data->Id    = Value;
     Data->Count = 0;
     HASH_ADD_INT(t, Id, Data);
     return Data;
  }
  return NULL;
}

void FreeHash (void) {
  HASH_DATA   *Data;
  HASH_DATA   *Temp;

  HASH_ITER(hh, t, Data, Temp) {
    HASH_DEL(t, Data);
    free(Data);
  }
}
//
// There is a forest with an unknown number of rabbits. We asked n rabbits
// "How many rabbits have the same color as you?" and collected the answers
// in an integer array answers where answers[i] is the answer of the ith rabbit.
//
// Given the array answers, return the minimum number of rabbits that could be in the forest.
//
// Constraints:
//
// 1 <= answers.length <= 1000
// 0 <= answers[i] < 1000
//
//Runtime  0    ms  Beats 100.00%
//Memory   9.76 MB  Beats  -%
//
int numRabbits(int* answers, int answersSize) {
  int         Index;
  int         Result;
  HASH_DATA   *Data;

  //
  // if rabbit say has n same color, once find n + 1 rabbits say has n same color. the minima is n + 1 rabbits.
  // However, the n + rabbit say has n rabbit has same color, it should hasa (n + 1) + (n + 1) rabbits.
  //
  t      = NULL;
  Result = 0;
  for (Index = 0; Index < answersSize; Index++) {
    //
    // 1. Count how many same value in the subarray. (Count in the Data)
    // 2. Count how many pairs in the subarray currently (as Current)
    //
    Data = FindValue (answers[Index]);
    if (Data == NULL) {
      Data = AddValue (answers[Index]);
    }
    if (Data->Count == 0) {
      Result += Data->Id + 1;
    }
    Data->Count++;
    if (Data->Count >= Data->Id + 1) {
      Data->Count = 0;
    }
  }
  return Result;
}
#endif
//
// There is a forest with an unknown number of rabbits. We asked n rabbits
// "How many rabbits have the same color as you?" and collected the answers
// in an integer array answers where answers[i] is the answer of the ith rabbit.
//
// Given the array answers, return the minimum number of rabbits that could be in the forest.
//
// Constraints:
//
// 1 <= answers.length <= 1000
// 0 <= answers[i] < 1000
//
// Runtime 0 ms     Beats  100.00%
// Memory  8.48 MB  Beats  62.50%
//
//
int numRabbits(int* answers, int answersSize) {
  int         Index;
  int         Result;
  int         Record[1000] = {0};

  //
  // if rabbit say has n same color, once find n + 1 rabbits say has n same color. the minima is n + 1 rabbits.
  // However, the n + 2 rabbits say has n rabbit has same color, it should has (n + 1) + (n + 1) rabbits because this
  // rabbit must be another color.
  //
  // Accoding to contraints, using hash table seems using too much memory. just using array to establish map table is enough.
  //
  Result = 0;
  for (Index = 0; Index < answersSize; Index++) {
    if (Record[answers[Index]] == 0) {
      Result += answers[Index] + 1;
    }
    Record[answers[Index]]++;
    if (Record[answers[Index]] >= answers[Index] + 1) {
      Record[answers[Index]] = 0;
    }
  }
  return Result;
}

int
main (
  void
  )
{
  int         Result;
  int         Logs1[3] =   {1,1,2};
  int         Logs2[3] =   {10,10,10};
//
//  Example 1:
//
//  Input: answers = [1,1,2]
//  Output: 5
//  Explanation:
//  The two rabbits that answered "1" could both be the same color, say red.
//  The rabbit that answered "2" can't be red or the answers would be inconsistent.
//  Say the rabbit that answered "2" was blue.
//  Then there should be 2 other blue rabbits in the forest that didn't answer into the array.
//  The smallest possible number of rabbits in the forest is therefore 5: 3 that answered plus 2 that didn't.
//  Example 2:
//
//  Input: answers = [10,10,10]
//  Output: 11
//

  printf ("\n\n");

  Result = numRabbits (Logs1, sizeof (Logs1) / sizeof (int));
  if (Result == 5) {
    printf ("The numRabbits is 5 and result is passed.\n");
  } else {
    printf ("The numRabbits is 5 but the result is %d so it is failed.\n", Result);
  }

  Result = numRabbits (Logs2, sizeof (Logs2) / sizeof (int));
  if (Result == 11) {
    printf ("The numRabbits is 11 and result is passed.\n");
  } else {
    printf ("The numRabbits is 11 but the result is %d so it is failed.\n", Result);
  }

}