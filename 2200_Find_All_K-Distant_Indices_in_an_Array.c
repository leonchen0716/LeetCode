#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

PrintTwoDimensionalArray (int ** matrix, int matrixSize, int matrixColSize) {

  int Row;
  int Col;

  printf ("\n ");
  for (Row = 0; Row < matrixSize; Row++) {
     printf ("    %c", Row + 'a');
  }
  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    printf ("%c", Row + 'a');
    for (Col = 0; Col < matrixColSize; Col++) {
       printf ("  %3d", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");

}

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
  int Diff;
  int Start;
  int End;
} DIFF;


void
PrintArray2 (DIFF *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  Diff=%d, Start=%d, End=%d\n", matrix[Row].Diff, matrix[Row].Start, matrix[Row].End);
  }
  printf ("\n");
}
//
// You are given a 0-indexed integer array nums and two integers key and k. A k-distant index is an index i of nums for
// which there exists at least one index j such that |i - j| <= k and nums[j] == key.
//
// Return a list of all k-distant indices sorted in increasing order.
//
// Constraints:
//
// 1 <= nums.length <= 1000
// 1 <= nums[i] <= 1000
// key is an integer from the array nums.
// 1 <= k <= nums.length
//
// Runtime  0     ms   Beats  100.00%
// Memory   11.52 MB   Beats  45.83%
//
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* findKDistantIndices(int* nums, int numsSize, int key, int k, int* returnSize) {
  int PreKey;
  int NextKey;
  int *Buffer;
  int Cnt;
  int Offset;
  int Index;

  //
  // Set NextKey to small enough to simplify algorithm.
  //
  Buffer  = malloc (numsSize * sizeof(int));
  NextKey = -3000;
  Offset  = 0;
  Cnt     = 0;
  //
  // Only check find the Index is Key case:
  // If value is NextKey - Offset <= k || Offset - PreKey <= k.
  // Add it to Buffer.
  //
  for (Index = 0; Index < numsSize; Index++) {
    if (nums[Index] != key) {
      continue;
    }
    PreKey = NextKey;
    NextKey = Index;
    for ( ;Offset <= NextKey; Offset++) {
      if (NextKey - Offset <= k || Offset - PreKey <= k) {
        Buffer[Cnt++] = Offset;
      }
    }
  }
  //
  // Add remaining part to buffer.
  //
  for ( ;Offset < numsSize; Offset++) {
    if (Offset - NextKey <= k) {
      Buffer[Cnt++] = Offset;
    }
  }

  *returnSize = Cnt;
  return Buffer;
}

int
main (
  void
  )
{
  int  nums1[] = {3,4,9,1,3,9,5};
  int  nums2[] = {2,2,2,2,2};
  int  Result1[]={1,2,3,4,5,6};
  int  Result2[]={0,1,2,3,4};
  int  RetSize;
  int  *Buffer;
  //
  // Example 1:
  //
  // Input: nums = [3,4,9,1,3,9,5], key = 9, k = 1
  // Output: [1,2,3,4,5,6]
  // Explanation: Here, nums[2] == key and nums[5] == key.
  // - For index 0, |0 - 2| > k and |0 - 5| > k, so there is no j where |0 - j| <= k and nums[j] == key. Thus, 0 is not a k-distant index.
  // - For index 1, |1 - 2| <= k and nums[2] == key, so 1 is a k-distant index.
  // - For index 2, |2 - 2| <= k and nums[2] == key, so 2 is a k-distant index.
  // - For index 3, |3 - 2| <= k and nums[2] == key, so 3 is a k-distant index.
  // - For index 4, |4 - 5| <= k and nums[5] == key, so 4 is a k-distant index.
  // - For index 5, |5 - 5| <= k and nums[5] == key, so 5 is a k-distant index.
  // - For index 6, |6 - 5| <= k and nums[5] == key, so 6 is a k-distant index.
  // Thus, we return [1,2,3,4,5,6] which is sorted in increasing order.
  // Example 2:
  //
  // Input: nums = [2,2,2,2,2], key = 2, k = 2
  // Output: [0,1,2,3,4]
  // Explanation: For all indices i in nums, there exists some index j such that |i - j| <= k and nums[j] == key, so every index is a k-distant index.
  // Hence, we return [0,1,2,3,4].
  //
  printf ("\n\n");

  Buffer = findKDistantIndices (nums1, sizeof(nums1) / sizeof(int), 9, 1, &RetSize);
  if (RetSize == sizeof(Result1) / sizeof(int) && memcmp (Buffer, Result1, RetSize * sizeof(int)) == 0) {
    printf ("The test result is passed and the findKDistantIndices () is:\n");
    PrintArray (Result1, RetSize);
  } else {
    printf ("The test result is failed. the expected result of findKDistantIndices () is :");
    PrintArray (Result1, sizeof(Result1) / sizeof(int));
    printf ("But the result is:\n");
    PrintArray (Buffer, RetSize);
  }


  Buffer = findKDistantIndices (nums2, sizeof(nums2) / sizeof(int), 2, 2, &RetSize);
  if (RetSize == sizeof(Result2) / sizeof(int) && memcmp (Buffer, Result2, RetSize * sizeof(int)) == 0) {
    printf ("The test result is passed and the findKDistantIndices () is:\n");
    PrintArray (Result2, RetSize);
  } else {
    printf ("The test result is failed. the expected result of findKDistantIndices () is :");
    PrintArray (Result2, sizeof(Result2) / sizeof(int));
    printf ("But the result is:\n");
    PrintArray (Buffer, RetSize);
  }


  return 0;
}