#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

//
// Given an array of integers nums and an integer k, return the total number of
// continuous subarrays whose sum equals to k.
//
#if 0
int subarraySum(int* nums, int numsSize, int k){
  int Start;
  int End;
  int Result;
  int Count;

  //
  // Brute force solution and it should TLE (I think)
  //
  Count = 0;
  for (Start = 0; Start < numsSize; Start++) {
    Result = 0;
    for (End = Start; End < numsSize; End++) {
      Result += nums[End];
      if (Result == k) {
        Count++;
      }
    }
  }
  return Count;
}
#endif

typedef struct {
  int            Id;
  int            Count;
  UT_hash_handle hh;
} HASH_DATA;

HASH_DATA    *t;

int FindValue (int Value) {
  HASH_DATA        *Data;
  HASH_FIND_INT(t, &Value, Data);

  if (Data == NULL) {
    return 0;
  }
  return Data->Count;
}


void AddValue (int Value) {
  HASH_DATA *Data;

  HASH_FIND_INT(t, &Value, Data);
  if(Data == NULL){
     Data = (HASH_DATA *)malloc (sizeof(HASH_DATA));
     Data->Id    = Value;
     Data->Count = 1;
     HASH_ADD_INT(t, Id, Data);
  } else {
    Data->Count++;
  }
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
// Given an array of integers nums and an integer k, return the total number of
// continuous subarrays whose sum equals to k.
//
//
// Runtime: 167 ms
// Memory Usage: 26.5 MB
//
int subarraySum(int* nums, int numsSize, int k){
  int    Index;
  int    Total;
  int    Count;

  t = NULL;
  Count = 0;
  Total = 0;


  for (Index = 0; Index < numsSize; Index++) {
    Total += nums[Index];
    if (Total == k) {
      Count++;
    }
    Count += FindValue (Total - k);
    AddValue (Total);
  }
  FreeHash ();
  return Count;
}

//
// Example 1:
//
// Input: nums = [1,1,1], k = 2
// Output: 2
// Example 2:
//
// Input: nums = [1,2,3], k = 3
// Output: 2
//
void
main (
  void
  )
{
  int  Nums1[3] = {1,1,1};
  int  Nums2[3] = {1,2,3};


  printf ("subarraySum is %d\n", subarraySum (Nums1, 3, 2));
  printf ("subarraySum is %d\n", subarraySum (Nums2, 3, 3));

}