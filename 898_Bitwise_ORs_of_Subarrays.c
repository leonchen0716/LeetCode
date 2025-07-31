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
  UT_hash_handle hh;
} HASH_DATA;

HASH_DATA    *t;
HASH_DATA    *t2;
HASH_DATA    *tR;

HASH_DATA *FindValue (int Value) {
    HASH_DATA     *Data;
    HASH_FIND_INT(t, &Value, Data);
    return Data;
}


void AddValue (int Value) {
  if (FindValue (Value) != NULL) {
    return;
  }

  HASH_DATA *Data = (HASH_DATA *)malloc (sizeof(HASH_DATA));
  Data->Id = Value;
  HASH_ADD_INT(t, Id, Data);

}


HASH_DATA *FindValue2 (int Value) {
    HASH_DATA     *Data;
    HASH_FIND_INT(t2, &Value, Data);
    return Data;
}


void AddValue2 (int Value) {
  if (FindValue2 (Value) != NULL) {
    return;
  }
  HASH_DATA *Data = (HASH_DATA *)malloc (sizeof(HASH_DATA));
  Data->Id = Value;
  HASH_ADD_INT(t2, Id, Data);

}

HASH_DATA *FindValueR (int Value) {
    HASH_DATA     *Data;
    HASH_FIND_INT(tR, &Value, Data);
    return Data;
}


void AddValueR (int Value) {
  if (FindValueR (Value) != NULL) {
    return;
  }
  HASH_DATA *Data = (HASH_DATA *)malloc (sizeof(HASH_DATA));
  Data->Id = Value;
  HASH_ADD_INT(tR, Id, Data);

}

void FreeHash (void) {
  HASH_DATA   *Data;
  HASH_DATA   *Temp;

  HASH_ITER(hh, t, Data, Temp) {
    HASH_DEL(t, Data);
    free(Data);
  }
}

void PrintBianry (int Val) {
  int R[32] = {0};
  int Index;

  printf ("%d\n", Val);
  for (Index = 0; Val != 0; Index++) {
    R[Index] = (Val & 1);
    Val >>= 1;
  }
  for (Index = 7; Index >= 0; Index--) {
    printf ("%d%d%d%d ", R[Index * 4 + 3], R[Index * 4 + 2], R[Index * 4 + 1], R[Index * 4 + 0]);
  }
  printf ("\n");
}
//
// Given an integer array arr, return the number of distinct bitwise ORs of all the non-empty subarrays of arr.
//
// The bitwise OR of a subarray is the bitwise OR of each integer in the subarray. The bitwise OR of a subarray of one integer is that integer.
//
// A subarray is a contiguous non-empty sequence of elements within an array.
//
// Constraints:
//
// 1 <= arr.length <= 5 * 10^4
// 0 <= arr[i] <= 10^9
//
// Runtime  1542   ms  Beats 100.00%
// Memory   546.44 MB  Beats  -%
//
int subarrayBitwiseORs(int* arr, int arrSize) {
  int       Index;
  int       Cnt;
  HASH_DATA *Data;
  HASH_DATA *Temp;

  //
  // loop 1: 0
  // loop 2: 0,0|1
  // loop 3: 0|1|2,1|2,2
  // loop 4: 0|1|2,3,1|2,3,2|3,3
  // ...
  // loop n    : 0|1...|n - 1, 1|2...|n - 1, ...., n-2|n - 1,
  // loop n + 1: 0|1...|n, 1|2...|n, ...., n-1|n,
  //
  // as the observation, we can use the preveious loop result or the value in this loop and
  // add the value in this loop. Because the maxium bits for an INT value is 31 so the max cnt
  // in t hash table is 31, it will not spend too much time and can pass the test case.
  //

  t     = NULL;
  tR    = NULL;
  Cnt   = 0;
  AddValue (0);
  for (Index = 0; Index < arrSize; Index++) {
    t2    = NULL;
    HASH_ITER(hh, t, Data, Temp) {
      AddValue2 (Data->Id | arr[Index]);
    }
    AddValue2 (arr[Index]);
    HASH_ITER(hh, t, Data, Temp) {
      HASH_DEL(t, Data);
      free(Data);
    }
    t = t2;
    HASH_ITER(hh, t, Data, Temp) {
      AddValueR (Data->Id | arr[Index]);
    }
  }
  HASH_ITER(hh, t2, Data, Temp) {
    HASH_DEL(t2, Data);
    free(Data);
  }
  return HASH_COUNT (tR);
}
#endif

typedef struct {
  int            Id;
  UT_hash_handle hh;
} HASH_DATA;

HASH_DATA    *t;

HASH_DATA *FindValue (int Value) {
    HASH_DATA     *Data;
    HASH_FIND_INT(t, &Value, Data);
    return Data;
}


void AddValue (int Value) {
  if (FindValue (Value) != NULL) {
    return;
  }

  HASH_DATA *Data = (HASH_DATA *)malloc (sizeof(HASH_DATA));
  Data->Id = Value;
  HASH_ADD_INT(t, Id, Data);

}

void AddValueToRecorde (int  *Recrod, int  *Cnt, int Value) {
//  int  Index;
   //
   // Simplify the logic because or a value the result must be equal or larger than original value.
   // Therefore, we just need compare first value.
   //
//  for (Index = 0; Index < *Cnt; Index++) {
    if (*Cnt != 0 && Recrod[*Cnt - 1] == Value) {
      return;
    }
//  }
  Recrod[(*Cnt)++] = Value;
}
#define SWAP_PTR(a, b) {int *MyTempPtr; MyTempPtr = a; a = b; b = MyTempPtr;}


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
// Given an integer array arr, return the number of distinct bitwise ORs of all the non-empty subarrays of arr.
//
// The bitwise OR of a subarray is the bitwise OR of each integer in the subarray. The bitwise OR of a subarray of one integer is that integer.
//
// A subarray is a contiguous non-empty sequence of elements within an array.
//
// Constraints:
//
// 1 <= arr.length <= 5 * 10^4
// 0 <= arr[i] <= 10^9
//
// Runtime  546    ms  Beats 100.00%
// Memory   132.24 MB  Beats 100.00%
//
//
int subarrayBitwiseORs(int* arr, int arrSize) {
  int       Index;
  int       *Record1;
  int       *Record2;
  int       R1Cnt;
  int       R2Cnt;


  //
  // loop 1: 0
  // loop 2: 0|1, 1
  // loop 3: 0|1|2, 1|2, 2
  // loop 4: 0|1|2|3, 1|2|3, 2|3, 3
  // ...
  // loop n    : 0|1...|n - 1, 1|2...|n - 1, ...., n-2|n - 1,
  // loop n + 1: 0|1...|n, 1|2...|n, ...., n-1|n,
  //
  // as the observation, we can use the preveious loop result or the value in this loop and
  // add the value in this loop. Because the maxium bits for an INT value is 31 so the max cnt
  // in t hash table is 31, it will not spend too much time and can pass the test case.
  //
  // Is it possible enhancing solution to only use one hash table?

  t     = NULL;
  R1Cnt = 0;
  Record1 = malloc (31 * sizeof (int));
  Record2 = malloc (31 * sizeof (int));
  for (Index = 0; Index < arrSize; Index++) {
    R2Cnt = 0;
    AddValueToRecorde (Record2, &R2Cnt, arr[Index]);
    for (int j = 0; j < R1Cnt; j++) {
      AddValueToRecorde (Record2, &R2Cnt, arr[Index] | Record1[j]);
    }
    SWAP_PTR (Record1, Record2);
    R1Cnt = R2Cnt;
    for (int j = 0; j < R1Cnt; j++) {
      AddValue (Record1[j]);
    }
  }
  free (Record1);
  free (Record2);
  return HASH_COUNT (t);
}


int
main (
  void
  )
{
  int  nums1[] = {0};
  int  nums2[] = {1,1,2};
  int  nums3[] = {1,2,4};
  int  nums4[] = {31,86,44,78,66,71,44};
  int  Result;
  //
  //Example 1:
  //
  //Input: arr = [0]
  //Output: 1
  //Explanation: There is only one possible result: 0.
  //Example 2:
  //
  //Input: arr = [1,1,2]
  //Output: 3
  //Explanation: The possible subarrays are [1], [1], [2], [1, 1], [1, 2], [1, 1, 2].
  //These yield the results 1, 1, 2, 1, 3, 3.
  //There are 3 unique values, so the answer is 3.
  //Example 3:
  //
  //Input: arr = [1,2,4]
  //Output: 6
  //Explanation: The possible results are 1, 2, 3, 4, 6, and 7.
  //
  printf ("\n\n");




  Result = subarrayBitwiseORs (nums1, sizeof (nums1) / sizeof (int));
  if (Result == 1) {
    printf ("The test reuslt is passed and the result is %d.\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 1, Result);
  }

  Result = subarrayBitwiseORs (nums2, sizeof (nums2) / sizeof (int));
  if (Result == 3) {
    printf ("The test reuslt is passed and the result is %d.\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 3, Result);
  }

  Result = subarrayBitwiseORs (nums3, sizeof (nums3) / sizeof (int));
  if (Result == 6) {
    printf ("The test reuslt is passed and the result is %d.\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 6, Result);
  }

  Result = subarrayBitwiseORs (nums4, sizeof (nums4) / sizeof (int));
  if (Result == 12) {
    printf ("The test reuslt is passed and the result is %d.\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 12, Result);
  }

  return 0;
}