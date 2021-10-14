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


typedef struct {
  int            Id;
  UT_hash_handle hh;
} HASH_DATA;


//
// Given an integer array nums, in which exactly two elements appear only once and
// all the other elements appear exactly twice. Find the two elements that appear
// only once. You can return the answer in any order.
//
// You must write an algorithm that runs in linear runtime complexity and uses
// only constant extra space.
//
// Input: nums = [1,2,1,3,2,5]
// Output: [3,5]
// Explanation:  [5, 3] is also a valid answer.
//
// Input: nums = [-1,0]
// Output: [-1,0]
//
// Input: nums = [0,1]
// Output: [1,0]
//
//
// Runtime: 8 ms
// Memory Usage: 8.4 MB
//
// Runtime: 4 ms
// Memory Usage: 7.2 MB
//
int* singleNumber(int* nums, int numsSize, int* returnSize){
  //
  //
  //
  int    XorResult;
  int    Index;
  unsigned int    EnableBit;
  int    *Rets;

  //
  // Runtime: 4 ms
  // Memory Usage: 7.2 MB
  //
  // Using xor to implement the solution.
  // The idea is A^A^B^B^X^Y = X^Y
  // Therefore, we can get X^Y first. Because X and Y is different value, it must exist a bit
  // in these two values is different. And we can separate all of the values to two group.
  // one is this bit is enabled and another is this bit is disabled. XOR there two group of
  // values then the result is what we want.
  // NOTE: must use unsigned int for EnableBit to resolve runtime error issue.
  // "left shift of 1073741824 by 1 places cannot be represented in type 'int'"
  // Interestint solution. and the performance is very good.

  XorResult = 0;
  for (Index = 0; Index < numsSize; Index++) {
    XorResult ^= nums[Index];
  }
  EnableBit = 1;
  while ((EnableBit & XorResult) == 0) {
    EnableBit <<= 1;
  }
  *returnSize = 2;
  Rets = calloc (2, sizeof (int));
  for (Index = 0; Index < numsSize; Index++) {
    if ((nums[Index] & EnableBit) == 0) {
      Rets[0] ^= nums[Index];
    } else {
      Rets[1] ^= nums[Index];
    }
  }
  return Rets;
#if 0
  HASH_DATA      *Table;
  HASH_DATA      *Data;
  int            Index;
  int            *Rets;

  //
  // My naive idea is using hash table to implement solution.
  // However, C language doesn't support native hash table.
  // Using third party uthash to implement hash table.
  // How to find the single item?
  // If item isn't in hash table. add item to hash table
  // if item is in hash table, delete this item
  // The item in hash table is what we want.
  //
  Table = NULL;
  for (Index = 0; Index < numsSize; Index++) {
    HASH_FIND_INT(Table, &nums[Index], Data);
    if (Data == NULL) {
      Data = (HASH_DATA *)malloc (sizeof(HASH_DATA));
      Data->Id = nums[Index];
      HASH_ADD_INT(Table, Id, Data);
    } else {
      HASH_DEL (Table, Data);
    }
  }
  *returnSize = 0;
  Rets = malloc ( 2 * sizeof (int));
  for(Data = Table; Data != NULL; Data = Data->hh.next) {
    Rets [(*returnSize)++] = Data->Id;
  }
  return Rets;
#endif

}

int
main (
  void
  )
{
  int  nums[6] = {1,2,1,3,2,5};
  int  nums1[2] = {-1,0};
  int  nums2[2] = {0,1};
  int  ReturnSize;
  int  *ReturnBuffer;

  ReturnBuffer = singleNumber (nums, 6, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = singleNumber (nums1, 2, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = singleNumber (nums2, 2, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);

}



