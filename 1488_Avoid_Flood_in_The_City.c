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

typedef struct {
  int            Id;
  int            Index;
  UT_hash_handle hh;
} HASH_DATA;

HASH_DATA    *t;

HASH_DATA *FindValue (int Value) {
    HASH_DATA     *Data;
    HASH_FIND_INT(t, &Value, Data);
    return Data;
}


void AddValue (int Value, int Index) {

  HASH_DATA *Data = (HASH_DATA *)malloc (sizeof(HASH_DATA));
  Data->Id    = Value;
  Data->Index = Index;
  HASH_ADD_INT(t, Id, Data);

}

void FreeHash (void) {
  HASH_DATA   *Data;
  HASH_DATA   *Temp;

  HASH_ITER(hh, t, Data, Temp) {
    HASH_DEL(t, Data);
    free(Data);
  }
}

#if 0
//
// Your country has an infinite number of lakes. Initially, all the lakes are empty, but when it rains over the nth lake,
// the nth lake becomes full of water. If it rains over a lake that is full of water, there will be a flood. Your goal is to avoid floods in any lake.
//
// Given an integer array rains where:
//
// rains[i] > 0 means there will be rains over the rains[i] lake.
// rains[i] == 0 means there are no rains this day and you can choose one lake this day and dry it.
// Return an array ans where:
//
// ans.length == rains.length
// ans[i] == -1 if rains[i] > 0.
// ans[i] is the lake you choose to dry in the ith day if rains[i] == 0.
// If there are multiple valid answers return any of them. If it is impossible to avoid flood return an empty array.
//
// Notice that if you chose to dry a full lake, it becomes empty, but if you chose to dry an empty lake, nothing changes.
//
// Constraints:
//
// 1 <= rains.length <= 1^5
// 0 <= rains[i] <= 10^9
//
//
// Time Limit Exceeded
//
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* avoidFlood(int* rains, int rainsSize, int* returnSize) {
  int       *Buffer;
  int       *Record;
  HASH_DATA *Data;
  bool      Found;

  t = NULL;

  *returnSize = rainsSize;
  Buffer = malloc (rainsSize * sizeof (int));
  Record = calloc (rainsSize, sizeof (int));

  for (int i = 0; i < rainsSize; i++) {
    if (rains[i] == 0) {
      Record[i] = 1;
      Buffer[i] = 1;
      continue;
    }
    Buffer[i] = -1;
    Data = FindValue (rains[i]);
    if (Data == NULL) {
      AddValue (rains[i], i);
      continue;
    }
    Found = false;
    for (int j = Data->Index + 1; j < i; j++) {
      if (Record[j] == 1) {
        Buffer[j] = Data->Id;
        Record[j] = 0;
        Found = true;
        break;
      }
    }
    if (!Found) {
      *returnSize = 0;
      free (Buffer);
      Buffer = NULL;
      break;
    }
    Data->Index = i;
  }
  FreeHash ();

  return Buffer;
}

//
// Your country has an infinite number of lakes. Initially, all the lakes are empty, but when it rains over the nth lake,
// the nth lake becomes full of water. If it rains over a lake that is full of water, there will be a flood. Your goal is to avoid floods in any lake.
//
// Given an integer array rains where:
//
// rains[i] > 0 means there will be rains over the rains[i] lake.
// rains[i] == 0 means there are no rains this day and you can choose one lake this day and dry it.
// Return an array ans where:
//
// ans.length == rains.length
// ans[i] == -1 if rains[i] > 0.
// ans[i] is the lake you choose to dry in the ith day if rains[i] == 0.
// If there are multiple valid answers return any of them. If it is impossible to avoid flood return an empty array.
//
// Notice that if you chose to dry a full lake, it becomes empty, but if you chose to dry an empty lake, nothing changes.
//
// Constraints:
//
// 1 <= rains.length <= 1^5
// 0 <= rains[i] <= 10^9
//
//
// Runtime  194    ms  Beats  100.00%
// Memory   82.13  MB  Beats  100.00%
//
//
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* avoidFlood(int* rains, int rainsSize, int* returnSize) {
  int       *Buffer;
  int       *Record;
  HASH_DATA *Data;
  bool      Found;
  int       Cnt;

  //
  // Change to only record sunny day index. magically, it passes the test.
  //
  t = NULL;

  *returnSize = rainsSize;
  Buffer = malloc (rainsSize * sizeof (int));
  Record = malloc (rainsSize * sizeof (int));
  Cnt = 0;
  for (int i = 0; i < rainsSize; i++) {
    if (rains[i] == 0) {
      Record[Cnt++] = i;
      Buffer[i] = 1;
      continue;
    }
    Buffer[i] = -1;
    Data = FindValue (rains[i]);
    if (Data == NULL) {
      AddValue (rains[i], i);
      continue;
    }
    Found = false;
    for (int j = 0; j < Cnt; j++) {
      if (Record[j] >= Data->Index) {
        Buffer[Record[j]] = Data->Id;
        memcpy (&Record[j], &Record[j + 1], (Cnt - j - 1) * sizeof (int));
        Cnt--;
        Found = true;
        break;
      }
    }
    if (!Found) {
      *returnSize = 0;
      free (Buffer);
      Buffer = NULL;
      break;
    }
    Data->Index = i;
  }
  FreeHash ();
  free (Record);
  return Buffer;
}
#endif

int Parent[100001];

int find(int x) {
    if (Parent[x] != x)
        Parent[x] = find(Parent[x]);
    return Parent[x];
}

void use_day(int x) {
    Parent[x] = x + 1;
}

//
// Your country has an infinite number of lakes. Initially, all the lakes are empty, but when it rains over the nth lake,
// the nth lake becomes full of water. If it rains over a lake that is full of water, there will be a flood. Your goal is to avoid floods in any lake.
//
// Given an integer array rains where:
//
// rains[i] > 0 means there will be rains over the rains[i] lake.
// rains[i] == 0 means there are no rains this day and you can choose one lake this day and dry it.
// Return an array ans where:
//
// ans.length == rains.length
// ans[i] == -1 if rains[i] > 0.
// ans[i] is the lake you choose to dry in the ith day if rains[i] == 0.
// If there are multiple valid answers return any of them. If it is impossible to avoid flood return an empty array.
//
// Notice that if you chose to dry a full lake, it becomes empty, but if you chose to dry an empty lake, nothing changes.
//
// Constraints:
//
// 1 <= rains.length <= 1^5
// 0 <= rains[i] <= 10^9
//
//
// Time Limit Exceeded
//
// Runtime  87    ms  Beats  100.00%
// Memory   81.34 MB  Beats  100.00%
//
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* avoidFlood(int* rains, int rainsSize, int* returnSize) {
  int       *Buffer;
  HASH_DATA *Data;
  int       Days;
  int       Pre;

  t = NULL;
  //
  // Using hash table + union find to resolve this problem.
  //
  *returnSize = rainsSize;
  Buffer = malloc (rainsSize * sizeof (int));

  //
  // Init sunny day pool first.
  //
  Parent[rainsSize] = rainsSize;
  Pre = rainsSize;
  for (int i = rainsSize - 1; i >= 0; i--) {
    if (rains[i] == 0) {
      Parent[i] = i;
      Pre = i;
    } else {
      Parent[i] = Pre;
    }
  }

  for (int i = 0; i < rainsSize; i++) {
    if (rains[i] == 0) {
      Buffer[i] = 1;
      continue;
    }
    Buffer[i] = -1;
    Data = FindValue (rains[i]);
    if (Data == NULL) {
      AddValue (rains[i], i);
      continue;
    }
    //
    // Find first suuny day which is larger than Data->Index + 1.
    //
    Days = find (Data->Index + 1);
    //
    // If the day is larger than current day, flood.
    //
    if (Days >= i) {
      *returnSize = 0;
      free (Buffer);
      Buffer = NULL;
      break;
    }
    //
    // Mark this sunny day as used.
    //
    use_day (Days);
    Buffer[Days] = Data->Id;
    Data->Index = i;
  }
  FreeHash ();

  return Buffer;
}

bool IsMatch (int *R1, int *R2, int Size) {

  for (int i = 0; i < Size; i++) {
    if (R1[i] != R2[i]) {
      return false;
    }
  }
  return true;
}

int
main (
  void
  )
{
  int  *Result;
  int  ResSize;
  int  rains1[] = {1,2,3,4};
  int  rains2[] = {1,2,0,0,2,1};
  int  rains3[] = {1,2,0,1,2};
  int  rains4[] = {3,1,0,2,0,2,0,1,3};
  int  ans1[] = {-1,-1,-1,-1};
  int  ans2[] = {-1,-1,2,1,-1,-1};



  //
  // Example 1:
  //
  // Input: rains = [1,2,3,4]
  // Output: [-1,-1,-1,-1]
  // Explanation: After the first day full lakes are [1]
  // After the second day full lakes are [1,2]
  // After the third day full lakes are [1,2,3]
  // After the fourth day full lakes are [1,2,3,4]
  // There's no day to dry any lake and there is no flood in any lake.
  // Example 2:
  //
  // Input: rains = [1,2,0,0,2,1]
  // Output: [-1,-1,2,1,-1,-1]
  // Explanation: After the first day full lakes are [1]
  // After the second day full lakes are [1,2]
  // After the third day, we dry lake 2. Full lakes are [1]
  // After the fourth day, we dry lake 1. There is no full lakes.
  // After the fifth day, full lakes are [2].
  // After the sixth day, full lakes are [1,2].
  // It is easy that this scenario is flood-free. [-1,-1,1,2,-1,-1] is another acceptable scenario.
  // Example 3:
  //
  // Input: rains = [1,2,0,1,2]
  // Output: []
  // Explanation: After the second day, full lakes are  [1,2]. We have to dry one lake in the third day.
  // After that, it will rain over lakes [1,2]. It's easy to prove that no matter which lake you choose to dry in the 3rd day, the other one will flood.
  //
  printf ("\n\n");
  Result = avoidFlood (rains1, sizeof (rains1) / sizeof (int), &ResSize);
  if (ResSize == 4 && IsMatch (Result, ans1, ResSize)) {
    printf ("The test reuslt is passed and the result is..\n");
    PrintArray (Result, ResSize);
  } else {
    printf ("The test reuslt is failed and the expected result is..\n");
    PrintArray (ans1, sizeof (ans1) / sizeof (int));
    printf ("But the result is..\n");
    PrintArray (Result, ResSize);
  }


  Result = avoidFlood (rains2, sizeof (rains2) / sizeof (int), &ResSize);
  if (ResSize == 6 && IsMatch (Result, ans2, ResSize)) {
    printf ("The test reuslt is passed and the result is..\n");
    PrintArray (Result, ResSize);
  } else {
    printf ("The test reuslt is failed and the expected result is..\n");
    PrintArray (ans2, sizeof (ans2) / sizeof (int));
    printf ("But the result is..\n");
    PrintArray (Result, ResSize);
  }

  Result = avoidFlood (rains3, sizeof (rains3) / sizeof (int), &ResSize);
  if (ResSize == 0) {
    printf ("The test reuslt is passed and the result is..\n");
    PrintArray (Result, ResSize);
  } else {
    printf ("The test reuslt is failed and the expected result is..\n");
    printf ("But the result is..\n");
    PrintArray (Result, ResSize);
  }

  Result = avoidFlood (rains4, sizeof (rains4) / sizeof (int), &ResSize);
  if (ResSize == 0) {
    printf ("The test reuslt is passed and the result is..\n");
    PrintArray (Result, ResSize);
  } else {
    printf ("The test reuslt is failed and the expected result is..\n");
    printf ("But the result is..\n");
    PrintArray (Result, ResSize);
  }

  return 0;
}