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
// Given an integer array nums and an integer k, return true if nums has a continuous subarray of
// size at least two whose elements sum up to a multiple of k, or false otherwise.
//
// An integer x is a multiple of k if there exists an integer n such that x = n * k. 0 is always
// a multiple of k.
//
// Runtime: 168 ms
// Memory Usage: 29 MB
//
bool checkSubarraySum(int* nums, int numsSize, int k){
  long long   Total;
  int         Index;
  int         Remainder;
  HASH_DATA   *Data;
  bool        Found;

  //
  // Refer the solution from https://leetcode.com/problems/continuous-subarray-sum/discuss/236976/Python-solution
  // Idea: if sum(nums[i:j]) % k == 0 for some i < j, then sum(nums[:j]) % k == sum(nums[:i]) % k.
  // So we just need to use a dictionary to keep track of sum(nums[:i]) % k and the corresponding index i.
  // Once some later sum(nums[:i']) % k == sum(nums[:i]) % k and i' - i > 1, we return True.
  // Time complexity: O(n), space complexity: O(min(k, n)) if k != 0, else O(n).
  //
  if (numsSize <= 1) {
    return false;
  }
  if (k <= 1) {
    return true;
  }

  t     = NULL;
  Total = 0;
  Found = false;
  AddValue (0, -1);
  for (Index = 0; Index < numsSize; Index++) {
    Total += nums[Index];
    Remainder = (int)(Total % k);
    Data = FindValue (Remainder);
    if (Data == NULL) {
      AddValue (Remainder, Index);
    } else if (Index - Data->Index > 1) {
      Found = true;
      break;
    }
  }
  FreeHash ();
  return Found;
}
//
// Example 1:
//
// Input: nums = [23,2,4,6,7], k = 6
// Output: true
// Explanation: [2, 4] is a continuous subarray of size 2 whose elements sum up to 6.
// Example 2:
//
// Input: nums = [23,2,6,4,7], k = 6
// Output: true
// Explanation: [23, 2, 6, 4, 7] is an continuous subarray of size 5 whose elements sum up to 42.
// 42 is a multiple of 6 because 42 = 7 * 6 and 7 is an integer.
// Example 3:
//
// Input: nums = [23,2,6,4,7], k = 13
// Output: false
//
void
main (
  void
  )
{
   int Nums1[5] = {23,2,4,6,7};
   int Nums2[5] = {23,2,6,4,7};
   int Nums3[5] = {23,2,6,4,7};
   int Nums4[6] = {23,2,6,4,7,13};
   int Nums5[5] = {23,2,4,6,6};


   printf ("checkSubarraySum is %d\n", checkSubarraySum (Nums1, 5, 6));
   printf ("checkSubarraySum is %d\n", checkSubarraySum (Nums2, 5, 6));
   printf ("checkSubarraySum is %d\n", checkSubarraySum (Nums3, 5, 13));
   printf ("checkSubarraySum is %d\n", checkSubarraySum (Nums4, 6, 13));
   printf ("checkSubarraySum is %d\n", checkSubarraySum (Nums5, 5, 7));
}



