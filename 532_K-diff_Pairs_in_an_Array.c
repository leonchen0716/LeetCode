#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

#if 0
typedef struct {
  int            Id;
  int            Count;
  UT_hash_handle hh;
} HASH_DATA;

HASH_DATA    *t;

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

int FindDiffValue (int Diff) {
  HASH_DATA   *Data;
  HASH_DATA   *Temp;
  HASH_DATA   *FoundData;
  int         Count;
  int         Val;

  Count = 0;
  if (Diff != 0) {
    HASH_ITER(hh, t, Data, Temp) {
      Val = Data->Id + Diff;
      HASH_FIND_INT (t, &Val, FoundData);
      if (FoundData != NULL) {
        Count++;
      }
    }
  } else {
    HASH_ITER(hh, t, Data, Temp) {
      if (Data->Count != 1) {
        Count++;
      }
    }
  }
  return Count;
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
// Given an array of integers nums and an integer k, return the number of unique k-diff pairs in the array.
//
// A k-diff pair is an integer pair (nums[i], nums[j]), where the following are true:
//
// 0 <= i < j < nums.length
// |nums[i] - nums[j]| == k
//  Notice that |val| denotes the absolute value of val.
//
// Constraints:
//
// 1 <= nums.length <= 10^4
// -10^7 <= nums[i] <= 10^7
// 0 <= k <= 10^7
//
// Runtime: 29 ms
// Memory Usage: 10.6 MB
//
int findPairs(int* nums, int numsSize, int k){
  //
  // My intuitive idea is using qsort + binary search to resolve this problem.
  // However, this is O(nlogn) time complexity solution. Is it possible to improve this?
  // Using hash table to do this is O(n) time complexity.
  //
  // TODO:
  // Check the submission result, the qsort version seems faster than the hash table verison.
  // Can try to implement qsort version if I have time.
  //

  int Index;
  int Count;

  t = NULL;
  for (Index = 0; Index < numsSize; Index++) {
    AddValue (nums[Index]);
  }
  Count = FindDiffValue (k);
  FreeHash ();
  return Count;
}
#endif


void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

int cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}

bool FindValue (int  *Nums, int Size, int Value) {
  int   Left;
  int   Right;
  int   Mid;

  Left  = 0;
  Right = Size - 1;
  while (Left <= Right) {
    Mid = (Right + Left) / 2;
    if (Nums[Mid] == Value) {
      return true;
    }
    if (Nums[Mid] > Value) {
      Right = Mid - 1;
    } else {
      Left = Mid + 1;
    }
  }
  return false;
}
//
// Given an array of integers nums and an integer k, return the number of unique k-diff pairs in the array.
//
// A k-diff pair is an integer pair (nums[i], nums[j]), where the following are true:
//
// 0 <= i < j < nums.length
// |nums[i] - nums[j]| == k
//  Notice that |val| denotes the absolute value of val.
//
// Constraints:
//
// 1 <= nums.length <= 10^4
// -10^7 <= nums[i] <= 10^7
// 0 <= k <= 10^7
//
// Runtime: 21 ms
// Memory Usage: 6.5 MB
//
int findPairs(int* nums, int numsSize, int k){
  //
  // My intuitive idea is using qsort + binary search to resolve this problem.
  // However, this is O(nlogn) time complexity solution. Is it possible to improve this?
  // Using hash table to do this is O(n) time complexity.
  //
  // TODO:
  // Check the submission result, the qsort version seems faster than the hash table verison.
  // Can try to implement qsort version if I have time.
  //
  int  Index;
  int  Count;
  qsort(nums, numsSize, sizeof(int), cmp);
//  PrintArray (nums, numsSize);
  Count = 0;
  if (k == 0) {
    Index = 0;
    while (Index < numsSize - 1) {
      if (nums[Index] == nums[Index + 1]) {
        Count++;
        while (Index < numsSize - 1 && nums[Index] == nums[Index + 1]) {
          Index++;
        }
      } else {
        Index++;
      }
    }
  } else {
    for (Index = 0; Index < numsSize - 1; Index ++) {
      if (nums[Index] != nums[Index + 1]) {
//        printf ("Try to find value %d in array with Size %d\n", nums[Index] + k, numsSize - Index - 1);
        if (FindValue (&nums[Index + 1], numsSize - Index - 1, nums[Index] + k)) {
//          printf ("found in this case....\n");
          Count++;
        }
      }
    }
  }

  return Count;
}

//
// Example 1:
//
// Input: nums = [3,1,4,1,5], k = 2
// Output: 2
// Explanation: There are two 2-diff pairs in the array, (1, 3) and (3, 5).
// Although we have two 1s in the input, we should only return the number of unique pairs.
// Example 2:
//
// Input: nums = [1,2,3,4,5], k = 1
// Output: 4
// Explanation: There are four 1-diff pairs in the array, (1, 2), (2, 3), (3, 4) and (4, 5).
// Example 3:
//
// Input: nums = [1,3,1,5,4], k = 0
// Output: 1
// Explanation: There is one 0-diff pair in the array, (1, 1).
//
main (
  void
  )
{
  int  Nums1[5] = {3,1,4,1,5};
  int  Nums2[5] = {1,2,3,4,5};
  int  Nums3[5] = {1,3,1,5,4};
  int  Nums4[6] = {1,3,1,5,4,5};

  printf ("findPairs is %d\n", findPairs (Nums1, 5, 2));
  printf ("findPairs is %d\n", findPairs (Nums2, 5, 1));
  printf ("findPairs is %d\n", findPairs (Nums3, 5, 0));
  printf ("findPairs is %d\n", findPairs (Nums4, 6, 0));
}