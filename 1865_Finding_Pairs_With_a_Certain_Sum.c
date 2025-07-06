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
    printf ("  %d", matrix[Row]);
  }
  printf ("\n");
}




typedef struct {
  int            Id;
  int            Count;
  UT_hash_handle hh;
} HASH_DATA;

HASH_DATA  *t;

HASH_DATA *FindValue (int Value) {
    HASH_DATA     *Data;
    HASH_FIND_INT(t, &Value, Data);
    return Data;
}


void AddValue (int Value) {

  if(FindValue(Value) == NULL){
     HASH_DATA *Data = (HASH_DATA *)malloc (sizeof(HASH_DATA));
     Data->Id     = Value;
     Data->Count  = 1;
     HASH_ADD_INT(t, Id, Data);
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


typedef struct {
  int        *Num1;
  int        Num1Size;
  int        *Num2;
  int        Num2Size;
} FindSumPairs;




FindSumPairs* findSumPairsCreate(int* nums1, int nums1Size, int* nums2, int nums2Size) {
  FindSumPairs  *SumPair;
  int            Index;
  HASH_DATA      *Data;

  SumPair = malloc (sizeof (FindSumPairs));
  SumPair->Num1     = nums1;
  SumPair->Num1Size = nums1Size;
  SumPair->Num2     = nums2;
  SumPair->Num2Size = nums2Size;
  t                 = NULL;


  for (Index = 0; Index < nums2Size; Index++) {
    Data = FindValue (nums2[Index]);
    if (Data != NULL) {
      Data->Count++;
//      printf ("Found. Value %d, Count is %d\n", nums2[Index], Data->Count);
    } else {
      AddValue (nums2[Index]);
//      printf ("Not Found. Value %d, Count is %d\n", nums2[Index], 1);
    }
  }
  return SumPair;
}

void findSumPairsAdd(FindSumPairs* obj, int index, int val) {
  HASH_DATA      *Data;



  Data = FindValue (obj->Num2[index]);
  if (Data != NULL) {
    Data->Count--;
  }
  obj->Num2[index] += val;
  Data = FindValue (obj->Num2[index]);
  if (Data != NULL) {
    Data->Count++;
  } else {
    AddValue (obj->Num2[index]);
  }
}

int findSumPairsCount(FindSumPairs* obj, int tot) {
  int            Index;
  int            Cnt;
  HASH_DATA      *Data;

  Cnt = 0;
  for (Index = 0; Index < obj->Num1Size; Index++) {
    Data = FindValue (tot - obj->Num1[Index]);
    if (Data != NULL) {
      Cnt += Data->Count;
    }
  }
  return Cnt;
}

void findSumPairsFree(FindSumPairs* obj) {
  FreeHash ();
  free (obj);
}

/**
 * Your FindSumPairs struct will be instantiated and called as such:
 * FindSumPairs* obj = findSumPairsCreate(nums1, nums1Size, nums2, nums2Size);
 * findSumPairsAdd(obj, index, val);

 * int param_2 = findSumPairsCount(obj, tot);

 * findSumPairsFree(obj);
*/
//
// You are given two integer arrays nums1 and nums2. You are tasked to implement a data structure that supports queries of two types:
//
// Add a positive integer to an element of a given index in the array nums2.
// Count the number of pairs (i, j) such that nums1[i] + nums2[j] equals a given value (0 <= i < nums1.length and 0 <= j < nums2.length).
// Implement the FindSumPairs class:
//
// FindSumPairs(int[] nums1, int[] nums2) Initializes the FindSumPairs object with two integer arrays nums1 and nums2.
// void add(int index, int val) Adds val to nums2[index], i.e., apply nums2[index] += val.
// int count(int tot) Returns the number of pairs (i, j) such that nums1[i] + nums2[j] == tot.
//
// Runtime  403   ms  Beats  23.08%
// Memory   52.27 MB  Beats  30.77%
//
int
main (
  void
  )
{
  int Num1[] = {1, 1, 2, 2, 2, 3};
  int Num2[] = {1, 4, 5, 2, 5, 4};
  FindSumPairs *Pairs;

  //
  //   Example 1:
  //
  //   Input
  //   ["FindSumPairs", "count", "add", "count", "count", "add", "add", "count"]
  //   [[[1, 1, 2, 2, 2, 3], [1, 4, 5, 2, 5, 4]], [7], [3, 2], [8], [4], [0, 1], [1, 1], [7]]
  //   Output
  //   [null, 8, null, 2, 1, null, null, 11]
  //
  //   Explanation
  //   FindSumPairs findSumPairs = new FindSumPairs([1, 1, 2, 2, 2, 3], [1, 4, 5, 2, 5, 4]);
  //   findSumPairs.count(7);  // return 8; pairs (2,2), (3,2), (4,2), (2,4), (3,4), (4,4) make 2 + 5 and pairs (5,1), (5,5) make 3 + 4
  //   findSumPairs.add(3, 2); // now nums2 = [1,4,5,4,5,4]
  //   findSumPairs.count(8);  // return 2; pairs (5,2), (5,4) make 3 + 5
  //   findSumPairs.count(4);  // return 1; pair (5,0) makes 3 + 1
  //   findSumPairs.add(0, 1); // now nums2 = [2,4,5,4,5,4]
  //   findSumPairs.add(1, 1); // now nums2 = [2,5,5,4,5,4]
  //   findSumPairs.count(7);  // return 11; pairs (2,1), (2,2), (2,4), (3,1), (3,2), (3,4), (4,1), (4,2), (4,4) make 2 + 5 and pairs (5,3), (5,5) make 3 + 4
  //
  Pairs = findSumPairsCreate (Num1, sizeof (Num1) / sizeof (int), Num2, sizeof (Num2) / sizeof (int));
  printf ("%d\n", findSumPairsCount(Pairs, 7));
  findSumPairsAdd (Pairs, 3, 2);
  printf ("%d\n", findSumPairsCount(Pairs, 8));
  printf ("%d\n", findSumPairsCount(Pairs, 4));
  findSumPairsAdd (Pairs, 0, 1);
  findSumPairsAdd (Pairs, 1, 1);
  printf ("%d\n", findSumPairsCount(Pairs, 7));
}