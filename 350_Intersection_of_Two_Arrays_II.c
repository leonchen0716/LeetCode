#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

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

//
//
// Given two integer arrays nums1 and nums2, return an array of their intersection. Each element in
// the result must appear as many times as it shows in both arrays and you may return the result in any order.
// Runtime: 4 ms
// Memory Usage: 6.1 MB
//
int* intersection(int* nums1, int nums1Size, int* nums2, int nums2Size, int* returnSize){
  int  AllocatedCnt;
  int  UsedCnt;
  int  *ReturnBuffer;
  int  Index;
  int  Bucket[1001] = {0};

  UsedCnt = 0;
  AllocatedCnt = nums1Size;
  if (AllocatedCnt > nums2Size) {
    AllocatedCnt = nums2Size;
  }
  ReturnBuffer = (int *)malloc (AllocatedCnt * sizeof (int));
  //
  // Set index in bucket to 1 to indicate the value in num1
  //
  for (Index = 0; Index < nums1Size; Index++) {
    Bucket[nums1[Index]]++;
  }

  //
  // Find the vlaue if it is already in bucket. Once found,
  // put it to buffer and clear it from 1 to 0 to prevent from
  // check it twice.
  //
  for (Index = 0; Index < nums2Size; Index++) {
    if (Bucket[nums2[Index]] > 0) {
      Bucket[nums2[Index]]--;
      ReturnBuffer[UsedCnt++] = nums2[Index];
    }
  }
  *returnSize = UsedCnt;
  return ReturnBuffer;
}

void
main (
  void
  )
{
  //
  //Example 1:
  //
  //Input: nums1 = [1,2,2,1], nums2 = [2,2]
  //Output: [2]
  //Example 2:
  //
  //Input: nums1 = [4,9,5], nums2 = [9,4,9,8,4]
  //Output: [9,4]
  //Explanation: [4,9] is also accepted.
  //
  int    Nums1[4] = {1,2,2,1};
  int    Nums2[2] = {2,2};
  int    Nums3[3] = {4,9,5};
  int    Nums4[5] = {9,4,9,8,4};
  int    ReturnSize;
  int    *ReturnBuffer;

  ReturnBuffer = intersection (Nums1, 4, Nums2, 2, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = intersection (Nums3, 3, Nums4, 5, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
}



