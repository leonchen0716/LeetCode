#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"



#if 0
int GetNum (int Num) {
  int Result;
  int Index;

  Result = 0;
  for (Index = 1; Index < Num; Index++) {
    Result += Index;
  }
  return Result;
}
//
// Given a list of dominoes, dominoes[i] = [a, b] is equivalent to dominoes[j] = [c, d] if and only if either (a == c and b == d),
//   or (a == d and b == c) - that is, one domino can be rotated to be equal to another domino.
//
// Return the number of pairs (i, j) for which 0 <= i < j < dominoes.length, and dominoes[i] is equivalent to dominoes[j].
//
// Constraints:
//
// 1 <= dominoes.length <= 4 * 10^4
// dominoes[i].length == 2
// 1 <= dominoes[i][j] <= 9
//
// Runtime 2      ms Beats  25.00%
// Memory  15.07  MB Beats  62.50%
//
//
int numEquivDominoPairs(int** dominoes, int dominoesSize, int* dominoesColSize) {
  int  Row;
  int  Col;
  int  **Record;
  int  Result;


  Record = malloc (10 * sizeof (int *));
  for (Row = 0; Row < 10; Row++) {
    Record[Row] = calloc (10, sizeof(int));
  }
  for (Row = 0; Row < dominoesSize; Row++) {
    if (dominoes[Row][0] >= dominoes[Row][1]) {
      Record[dominoes[Row][0]][dominoes[Row][1]]++;
    } else {
      Record[dominoes[Row][1]][dominoes[Row][0]]++;
    }
  }
  Result = 0;
  for (Row = 1; Row < 10; Row++) {
    for (Col = 1; Col <= Row; Col++) {
      if (Record[Row][Col] > 1) {
        Result += GetNum (Record[Row][Col]);
      }
    }
  }
  return Result;
}
#endif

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
     Data->Count = 1;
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
// Given a list of dominoes, dominoes[i] = [a, b] is equivalent to dominoes[j] = [c, d] if and only if either (a == c and b == d),
//   or (a == d and b == c) - that is, one domino can be rotated to be equal to another domino.
//
// Return the number of pairs (i, j) for which 0 <= i < j < dominoes.length, and dominoes[i] is equivalent to dominoes[j].
//
// Constraints:
//
// 1 <= dominoes.length <= 4 * 10^4
// dominoes[i].length == 2
// 1 <= dominoes[i][j] <= 9

int numEquivDominoPairs(int** dominoes, int dominoesSize, int* dominoesColSize) {
  int       Row;
  int       Result;
  int       Value;
  HASH_DATA *Data;

  t = NULL;
  Result = 0;
  for (Row = 0; Row < dominoesSize; Row++) {
    if (dominoes[Row][0] >= dominoes[Row][1]) {
      Value = dominoes[Row][0] * 10 + dominoes[Row][1];
    } else {
      Value = dominoes[Row][1] * 10 + dominoes[Row][0];
    }
    Data = FindValue (Value);
    if (Data == NULL) {
      AddValue (Value);
    } else {
      Result += Data->Count;
      Data->Count++;
    }
  }

  return Result;
}

int
main (
  void
  )
{
  int Logs1[4][2] = {{1,2},{2,1},{3,4},{5,6}};
  int Logs2[5][2] = {{1,2},{1,2},{1,1},{1,2},{2,2}};
  int **Logs;;
  int Result;
  int ColSize;
  int Index;
  //
  //  Example 1:
  //
  //  Input: dominoes = [[1,2],[2,1],[3,4],[5,6]]
  //  Output: 1
  //  Example 2:
  //
  //  Input: dominoes = [[1,2],[1,2],[1,1],[1,2],[2,2]]
  //  Output: 3
  //
  printf ("\n\n");

  Logs = malloc (4 * sizeof (int *));
  for (Index = 0; Index < 4; Index++) {
    Logs[Index] = malloc (2 * sizeof (int));
    memcpy (Logs[Index], Logs1[Index], sizeof (int) * 2);
  }
  ColSize = 2;
  Result = numEquivDominoPairs (Logs, 4, &ColSize);
  if (Result == 1) {
    printf ("The numEquivDominoPairs is 1 and result is passed.\n");
  } else {
    printf ("The numEquivDominoPairs expected value is 1 but the result is %d so it is failed.\n", Result);
  }

  Logs = malloc (5 * sizeof (int *));
  for (Index = 0; Index < 5; Index++) {
    Logs[Index] = malloc (2 * sizeof (int));
    memcpy (Logs[Index], Logs2[Index], sizeof (int) * 2);
  }
  ColSize = 2;
  Result = numEquivDominoPairs (Logs, 5, &ColSize);
  if (Result == 3) {
    printf ("The numEquivDominoPairs is 3 and result is passed.\n");
  } else {
    printf ("The numEquivDominoPairs expected value is 3 but the result is %d so it is failed.\n", Result);
  }

}