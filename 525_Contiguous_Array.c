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
//
// Given a binary array nums, return the maximum length of a contiguous subarray
// with an equal number of 0 and 1.
//
// Runtime: 120 ms
// Memory Usage: 18 MB
//
int findMaxLength(int* nums, int numsSize){
  int         Index;
  int         Sum;
  int         Res;
  HASH_DATA   *Data;

  t = NULL;
  Sum = 0;
  Res = 0;
  AddValue (0, -1);
  for (Index = 0; Index < numsSize; Index++) {
    if (nums[Index] == 0) {
      Sum--;
    } else {
      Sum++;
    }
    Data = FindValue (Sum);
    if (Data != NULL) {
      if (Res < Index - Data->Index) {
        Res = Index - Data->Index;
      }
    } else {
      AddValue (Sum, Index);
    }
  }
  FreeHash ();
  return Res;
}

//
// Example 1:
//
// Input: nums = [0,1]
// Output: 2
// Explanation: [0, 1] is the longest contiguous subarray with an equal number of 0 and 1.
// Example 2:
//
// Input: nums = [0,1,0]
// Output: 2
// Explanation: [0, 1] (or [1, 0]) is a longest contiguous subarray with equal number of 0 and 1.
//
void
main (
  void
  )
{
  int  Nums1[2] = {0,1};
  int  Nums2[3] = {0,1,0};
  int  Nums3[8] = {0, 0, 1, 0, 0, 0, 1, 1};


  printf ("findMaxLength is %d\n", findMaxLength (Nums1, 2));
  printf ("findMaxLength is %d\n", findMaxLength (Nums2, 3));
  printf ("findMaxLength is %d\n", findMaxLength (Nums3, 8));
}



