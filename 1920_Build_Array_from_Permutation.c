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
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

int MyCompareMem (int *Src, int *Des, int Cnt) {
  int  Index;

  for (Index = 0; Index < Cnt; Index++) {
    if (Src[Index] != Des[Index]) {
      return Src[Index] - Des[Index];
    }
  }
  return 0;
}

//
// Given a zero-based permutation nums (0-indexed), build an array ans of the same length
// where ans[i] = nums[nums[i]] for each 0 <= i < nums.length and return it.
//
// A zero-based permutation nums is an array of distinct integers from 0 to nums.length - 1 (inclusive).
//
// Constraints:
//
// 1 <= nums.length <= 1000
// 0 <= nums[i] < nums.length
// The elements in nums are distinct.
//
// Runtime  0     ms  Beats  100.00%
// Memory   14.60 MB  Beats  44.01%
//
//
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* buildArray(int* nums, int numsSize, int* returnSize) {
  int   *Result;
  int   Index;

  Result = malloc (numsSize * sizeof(int));

  for (Index = 0; Index < numsSize; Index++) {
   Result[Index] = nums[nums[Index]];
  }

  *returnSize = numsSize;

  return Result;
}

int
main (
  void
  )
{
  int *Result;
  int ReturnSize;
  int Nums1[] = {0,2,1,5,3,4};
  int ExpectedResult1[] = {0,1,2,4,5,3};
  int Nums2[] = {5,0,1,2,3,4};
  int ExpectedResult2[] = {4,5,0,1,2,3};
  //
  //  Code
  //  Testcase
  //  Test Result
  //  Test Result
  //  1920. Build Array from Permutation
  //  Easy
  //  Topics
  //  Companies
  //  Hint
  //  Given a zero-based permutation nums (0-indexed), build an array ans of the same length where ans[i] = nums[nums[i]] for each 0 <= i < nums.length and return it.
  //
  //  A zero-based permutation nums is an array of distinct integers from 0 to nums.length - 1 (inclusive).
  //
  //
  //
  //  Example 1:
  //
  //  Input: nums = [0,2,1,5,3,4]
  //  Output: [0,1,2,4,5,3]
  //  Explanation: The array ans is built as follows:
  //  ans = [nums[nums[0]], nums[nums[1]], nums[nums[2]], nums[nums[3]], nums[nums[4]], nums[nums[5]]]
  //      = [nums[0], nums[2], nums[1], nums[5], nums[3], nums[4]]
  //      = [0,1,2,4,5,3]
  //  Example 2:
  //
  //  Input: nums = [5,0,1,2,3,4]
  //  Output: [4,5,0,1,2,3]
  //  Explanation: The array ans is built as follows:
  //  ans = [nums[nums[0]], nums[nums[1]], nums[nums[2]], nums[nums[3]], nums[nums[4]], nums[nums[5]]]
  //      = [nums[5], nums[0], nums[1], nums[2], nums[3], nums[4]]
  //      = [4,5,0,1,2,3]
  //
  printf ("\n\n");


  Result = buildArray (Nums1, sizeof(Nums1) / sizeof(int), &ReturnSize);
  if (ReturnSize == 6 && MyCompareMem (Result, ExpectedResult1, 6) == 0) {
    printf ("The buildArray is....\n");
    PrintArray (Result, ReturnSize);
    printf ("And result is passed.\n");
  } else {
    printf ("The expected buildArray is....\n");
    PrintArray (ExpectedResult1, sizeof(ExpectedResult1) / sizeof(int));
    printf ("But the result is....\n");
    PrintArray (Result, ReturnSize);
    printf ("The test result is failed.\n");
  }

  Result = buildArray (Nums2, sizeof(Nums2) / sizeof(int), &ReturnSize);
  if (ReturnSize == 6 && MyCompareMem (Result, ExpectedResult2, 6) == 0) {
    printf ("The buildArray is....\n");
    PrintArray (Result, ReturnSize);
    printf ("And result is passed.\n");
  } else {
    printf ("The expected buildArray is....\n");
    PrintArray (ExpectedResult2, sizeof(ExpectedResult2) / sizeof(int));
    printf ("But the result is....\n");
    PrintArray (Result, ReturnSize);
    printf ("The test result is failed.\n");
  }

}