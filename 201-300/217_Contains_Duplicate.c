#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"
#if 0
int cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}
//
// Given an integer array nums, return true if any value appears at least twice
// in the array, and return false if every element is distinct.
//
// Input: nums = [1,2,3,1]
// Output: true
//
// Input: nums = [1,2,3,4]
// Output: false
//
// Input: nums = [1,1,1,3,3,4,3,2,4,2]
// Output: true
//
// Runtime: 33 ms
// Memory Usage: 8.4 MB
//
bool containsDuplicate(int* nums, int numsSize){

  int Index;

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
  qsort(nums, numsSize, sizeof(int), cmp);
  for (Index = 0; Index < numsSize - 1; Index++) {
    if (nums[Index] == nums[Index + 1]) {
      return true;
    }
  }
  return false;
}
#endif
typedef struct {
  int            Id;
  UT_hash_handle hh;
} HASH_DATA;

HASH_DATA   *t;

HASH_DATA *FindValue (int Value) {
    HASH_DATA     *Data;
    HASH_FIND_INT(t, &Value, Data);
    return Data;
}


void AddValue (int Value) {
     HASH_DATA *Data = (HASH_DATA *)malloc (sizeof(HASH_DATA));
     Data->Id = Value;
     HASH_ADD_INT(t, Id, Data);
}

//
// Given an integer array nums, return true if any value appears at least twice
// in the array, and return false if every element is distinct.
//
// Input: nums = [1,2,3,1]
// Output: true
//
// Input: nums = [1,2,3,4]
// Output: false
//
// Input: nums = [1,1,1,3,3,4,3,2,4,2]
// Output: true
//
// Runtime: 33 ms
// Memory Usage: 8.4 MB
//
bool containsDuplicate(int* nums, int numsSize){
  int         Index;


  t = NULL;
  for (Index = 0; Index < numsSize; Index++) {
    if (FindValue (nums[Index]) != NULL) {
      return true;
    }
    AddValue (nums[Index]);
  }
  return false;
}



int
main (
  void
  )
{
  int  num1s[4] = {1,2,3,1};
  int  num2s[4] = {1,2,3,4};
  int  num3s[10] = {1,1,1,3,3,4,3,2,4,2};

  printf ("Contain duplciate? %d\n", containsDuplicate (num1s, 4));
  printf ("Contain duplciate? %d\n", containsDuplicate (num2s, 4));
  printf ("Contain duplciate? %d\n", containsDuplicate (num3s, 10));

  return 0;
}