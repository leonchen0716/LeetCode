#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"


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
// Given an integer array nums and an integer k, return the number of non-empty subarrays that have a sum divisible by k.
//
// A subarray is a contiguous part of an array.
//
// Constraints:
//
// 1 <= nums.length <= 3 * 10^4
// -10^4 <= nums[i] <= 10^4
// 2 <= k <= 10^4
//
// Runtime  19    ms  Beats  6.82%
// Memory   14.90 MB  Beats  9.09%
//
int subarraysDivByK(int* nums, int numsSize, int k) {
  int         Result;
  int         Total;
  int         ModValue;
  int         Index;
  HASH_DATA   *Data;

  t      = NULL;
  Result = 0;
  Total  = 0;
  for (Index = 0; Index < numsSize; Index++) {
    Total += nums[Index];
    ModValue = Total % k;
    if (ModValue == 0) {
      Result++;
    } else if (ModValue < 0) {
      ModValue += k;
    }

    Data = FindValue (ModValue);
    if (Data != NULL) {
      Result += Data->Count;
    }
    if (Data == NULL) {
      Data = AddValue (ModValue);
    }
    Data->Count++;
  }
  return Result;
}
#endif


//
// Given an integer array nums and an integer k, return the number of non-empty subarrays that have a sum divisible by k.
//
// A subarray is a contiguous part of an array.
//
// Constraints:
//
// 1 <= nums.length <= 3 * 10^4
// -10^4 <= nums[i] <= 10^4
// 2 <= k <= 10^4
//
// Runtime  4     ms   Beats   13.64%
// Memory   10.74 MB   Beats   38.64%
//
int subarraysDivByK(int* nums, int numsSize, int k) {
  int         Result;
  int         Total;
  int         ModValue;
  int         Index;
  int         *Record;
  //
  // Instead of using hash table, change to use array to do it directly.
  //
  Record = calloc (k, sizeof(int));
  Record[0] = 1;
  Result = 0;
  Total  = 0;
  for (Index = 0; Index < numsSize; Index++) {
    Total += nums[Index];
    ModValue = Total % k;
    if (ModValue < 0) {
      ModValue += k;
    }
    Result += Record[ModValue];
    Record[ModValue]++;
  }
  return Result;
}


int
main (
  void
  )
{
  int         Result;
  int         Logs1[6] =   {4,5,0,-2,-3,1};
  int         Logs2[1] =   {5};

  //
  //  Example 1:
  //
  //  Input: nums = [4,5,0,-2,-3,1], k = 5
  //  Output: 7
  //  Explanation: There are 7 subarrays with a sum divisible by k = 5:
  //  [4, 5, 0, -2, -3, 1], [5], [5, 0], [5, 0, -2, -3], [0], [0, -2, -3], [-2, -3]
  //  Example 2:
  //
  //  Input: nums = [5], k = 9
  //  Output: 0
  //
  printf ("\n\n");

  Result = subarraysDivByK (Logs1, sizeof (Logs1) / sizeof (int), 5);
  if (Result == 7) {
    printf ("The subarraysDivByK is 7 and result is passed.\n");
  } else {
    printf ("The subarraysDivByK is 7 but the result is %d so it is failed.\n", Result);
  }

  Result = subarraysDivByK (Logs2, sizeof (Logs2) / sizeof (int), 9);
  if (Result == 0) {
    printf ("The subarraysDivByK is 0 and result is passed.\n");
  } else {
    printf ("The subarraysDivByK is 0 but the result is %d so it is failed.\n", Result);
  }

}