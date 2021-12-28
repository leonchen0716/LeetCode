#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "uthash.h"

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

  if(FindValue(Value) == NULL){
     HASH_DATA *Data = (HASH_DATA *)malloc (sizeof(HASH_DATA));
     Data->Id = Value;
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

//
//
// Given an unsorted array of integers nums, return the length of the longest consecutive
// elements sequence.
// You must write an algorithm that runs in O(n) time.
//
// Input: nums = [100,4,200,1,3,2]
// Output: 4
// Explanation: The longest consecutive elements sequence is [1, 2, 3, 4]. Therefore its length is 4.
//
// Input: nums = [0,3,7,2,5,8,4,6,0,1]
// Output: 9
//
int longestConsecutive(int* nums, int numsSize){
  //
  // In fact, I don't think we could really implement an algorithm can run in O(n) time.
  // For C, what I can think is using qsort to sort the array and check the longest consecutive.
  // For C++ or python, we could use map or set to store all of the members to storage and then
  // checking them in this storage. Looks it can run in O(n) time. But I don't think search the members
  // from map or set can run O(1) time.
  //
  // For this reason, I give up writing solution for this question. Once I find a good way to do this,
  // I will come back to resolve this question.
  // Now, it's time to study hash table. I choose third party uthash to implment the function.
  //
  //
  // Runtime: 884 ms
  //
  int         Index;
  int         Max;
  int         Count;
  int         Value;

  if (numsSize <= 1) {
    return  numsSize;
  }
  t = NULL;
  for (Index = 0; Index < numsSize; Index++) {
    AddValue (nums[Index]);
  }

  Max = 1;
  for (Index = 0; Index < numsSize; Index++) {
    if (FindValue (nums[Index] - 1) == NULL) {
//      printf ("Enter not found case and the value is %d\n", nums[Index] - 1);
      Count = 1;
      Value = nums[Index] + 1;
      while (FindValue (Value++) != NULL) {
        Count++;
      }
      if (Max < Count) {
        Max = Count;
      }
    }
  }
  FreeHash ();
  return Max;
}

/**
 * Your LRUCache struct will be instantiated and called as such:
 * LRUCache* obj = lRUCacheCreate(capacity);
 * int param_1 = lRUCacheGet(obj, key);

 * lRUCachePut(obj, key, value);

 * lRUCacheFree(obj);
*/
//
// Time Limit Exceeded -- using double link list to store the cache.
// need try to use other method to store the data. Maybe it's the time
// to study hash table.
//
int
main (
  void
  )
{
  int  Nums[10] = {0,3,7,2,5,8,4,6,0,1};
  int  Nums2[6] = {100,4,200,1,3,2};

  printf ("the longeseet consective is %d\n", longestConsecutive (Nums, 10));
  printf ("the longeseet consective is %d\n", longestConsecutive (Nums2, 6));
}


