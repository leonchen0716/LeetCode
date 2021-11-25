#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

typedef  struct _MY_DATA    MY_DATA;

struct _MY_DATA {
  int Count;
  int Value;
};

int Cmp1(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}


int Cmp2(const void *a, const void *b)
{
 return ((MY_DATA *)b)->Count - ((MY_DATA *)a)->Count;
}

//
//Given an integer array nums and an integer k, return the k most frequent elements.
//You may return the answer in any order.
//
// Runtime: 16 ms
// Memory Usage: 8.6 MB
//
int* topKFrequent(int* nums, int numsSize, int k, int* returnSize){
  int      Index;
  int      UsedSize;
  MY_DATA  *Record;
  int      *ReturnBuffer;

  //
  // C language doesn't have existing container to do this.
  // What I can think is using qsort twice to get the Top K
  // frequent value.
  // 1. Sort the number from low to high
  // 2. Calculate appears count
  // 3. Sort appears count for high low.
  // 4. Copy the top K frequent value to return buffer.
  //
  qsort (nums, numsSize, sizeof (int), Cmp1);
  Record = calloc (numsSize, sizeof (MY_DATA));
  UsedSize = 0;
  Record[0].Count = 1;
  Record[0].Value = nums[0];
  for (Index = 1; Index < numsSize; Index++) {
    if (Record[UsedSize].Value == nums[Index]) {
      Record[UsedSize].Count++;
    } else  {
      UsedSize++;
      Record[UsedSize].Count = 1;
      Record[UsedSize].Value = nums[Index];
    }
  }
  UsedSize++;
  qsort (Record, UsedSize, sizeof (MY_DATA), Cmp2);
  ReturnBuffer = (int *)malloc (k * sizeof (int));
  for (Index = 0; Index < k; Index++) {
    ReturnBuffer[Index] = Record[Index].Value;
  }
  free (Record);
  *returnSize = k;
  return ReturnBuffer;
}

void
main (
  void
  )
{
  //
  // Example 1:
  //
  // Input: nums = [1,1,1,2,2,3], k = 2
  // Output: [1,2]
  // Example 2:
  //
  // Input: nums = [1], k = 1
  // Output: [1]
  //
  int  Nums1[6] = {1,1,1,2,2,3};
  int  Nums2[1] = {1};
  int  ReturnSize;
  int  *ReturnBuffer;

  ReturnBuffer = topKFrequent (Nums1, 6, 2, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = topKFrequent (Nums2, 1, 1, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
}




