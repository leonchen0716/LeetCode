#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

#if 0
// Runtime: 195 ms
// Memory Usage: 17.1 MB
int cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}

bool DistanceSmallerThanOrEqualK (int* nums, int numsSize,  int k, int Value, int Count) {
  int    Index;
  int    FoundIndex;

  FoundIndex = -1;

  for (Index = 0; Index < numsSize; Index++) {
    if (nums[Index] == Value) {
      if (FoundIndex != -1 && Index - FoundIndex <= k) {
         return true;
      }
      FoundIndex = Index;
      Count--;
      if (Count == 0) {
        break;
      }
    }
  }
  return false;
}

//
// Given an integer array nums and an integer k, return true if there are two distinct indices
// i and j in the array such that nums[i] == nums[j] and abs(i - j) <= k.
//
// Input: nums = [1,2,3,1], k = 3
// Output: true
//
// Input: nums = [1,0,1,1], k = 1
// Output: true
//
// Input: nums = [1,2,3,1,2,3], k = 2
// Output: false
//
// Runtime: 195 ms
// Memory Usage: 17.1 MB
//
bool containsNearbyDuplicate(int* nums, int numsSize,  int k){
  int Index;
  int *SortedNums;
  bool Found;
  int  Count;

  //
  // Can use qsort to sorr the array and then check if the array has duplicated value.
  // I use quick sort method this time.
  // or use hash table. Before adding a member to hash table, try to getting it. If
  // found, it should have dulicated value. If cannot find any, all of the member in
  // array are unique.
  //
  if (numsSize < 2) {
    return false;
  }

  SortedNums = (int *)malloc (numsSize * sizeof (int));
  memcpy (SortedNums, nums, numsSize * sizeof (int));
  qsort(SortedNums, numsSize, sizeof(int), cmp);
  Found = false;
  for (Index = 0; Index < numsSize - 1; Index++) {
    if (SortedNums[Index] == SortedNums[Index + 1]) {
      Count = 2;
      for (Index = Index + 1; Index < numsSize - 1; Index++) {
        if (SortedNums[Index] != SortedNums[Index + 1]) {
          break;
        }
        Count++;
      }
      if (DistanceSmallerThanOrEqualK (nums,  numsSize, k, SortedNums[Index], Count)) {
        Found = true;
        break;
      }
    }
  }
  free (SortedNums);
  return Found;
}
#endif


#if 0
typedef struct {
  int  Value;
  int  Index;
} DATA;

void
PrintArray (DATA *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d   %3d\n", matrix[Row].Value, matrix[Row].Index);
  }
  printf ("\n");
}

int cmp(const void *a, const void *b)
{
  DATA  *A;
  DATA  *B;

  A = (DATA *)a;
  B = (DATA *)b;
  if (A->Value == B->Value) {
    return A->Index - B->Index;
  }
  return A->Value - B->Value;
}

//
// Given an integer array nums and an integer k, return true if there are two distinct indices
// i and j in the array such that nums[i] == nums[j] and abs(i - j) <= k.
//
// Input: nums = [1,2,3,1], k = 3
// Output: true
//
// Input: nums = [1,0,1,1], k = 1
// Output: true
//
// Input: nums = [1,2,3,1,2,3], k = 2
// Output: false
//
// Runtime: 172 ms
// Memory Usage: 21.9 MB
//
bool containsNearbyDuplicate(int* nums, int numsSize,  int k){
  int  Index;
  DATA *SortedNums;
  bool Found;
  int  Count;

  //
  // Define an array has value and Index member and then using
  // quick sort according to value. if value is same than according
  // to Index. And then we can compare them. if finding same value,
  // we can calculate teh distance according to the difference between
  // Index;
  //
  if (numsSize < 2) {
    return false;
  }

  SortedNums = (DATA *)malloc (numsSize * sizeof (DATA));
  for (Index = 0; Index < numsSize; Index++) {
    SortedNums[Index].Value = nums[Index];
    SortedNums[Index].Index = Index;
  }
  qsort(SortedNums, numsSize, sizeof(DATA), cmp);
  Found = false;
  for (Index = 0; Index < numsSize - 1; Index++) {
    if (SortedNums[Index].Value == SortedNums[Index + 1].Value && SortedNums[Index + 1].Index - SortedNums[Index].Index <= k) {
      Found = true;
      break;
    }
  }
  free (SortedNums);
  return Found;
}
#endif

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

//void FreeHash (void) {
//  HASH_DATA   *Data;
//  HASH_DATA   *Temp;
//
//  HASH_ITER(hh, t, Data, Temp) {
//    HASH_DEL(t, Data);
//    free(Data);
//  }
//}

//
// Given an integer array nums and an integer k, return true if there are two distinct indices
// i and j in the array such that nums[i] == nums[j] and abs(i - j) <= k.
//
// Input: nums = [1,2,3,1], k = 3
// Output: true
//
// Input: nums = [1,0,1,1], k = 1
// Output: true
//
// Input: nums = [1,2,3,1,2,3], k = 2
// Output: false
//
// Runtime 118 ms
// Beats   62.37%
// Memory  43.01 MB
// Beats   17.21%
//
bool containsNearbyDuplicate(int* nums, int numsSize,  int k){
  int          Index;
  HASH_DATA    *HashData;

  t = NULL;
  for (Index = 0; Index < numsSize; Index++) {
    HashData = FindValue (nums[Index]);
    if (HashData != NULL) {
      if (Index - HashData->Index <= k) {
        return true;
      }
      HashData->Index = Index;
      continue;
    }
    AddValue (nums[Index], Index);
  }

  return false;
}


int
main (
  void
  )
{
  int  num1s[4] = {1,2,3,1};
  int  num2s[4] = {1,0,1,1};
  int  num3s[6] = {1,2,3,1,2,3};

  printf ("Contain duplciate? %d\n", containsNearbyDuplicate (num1s, 4, 3));
  printf ("Contain duplciate? %d\n", containsNearbyDuplicate (num2s, 4, 1));
  printf ("Contain duplciate? %d\n", containsNearbyDuplicate (num3s, 6, 2));

  return 0;
}