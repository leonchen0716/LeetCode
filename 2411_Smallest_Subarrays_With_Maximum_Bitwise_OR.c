#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

#if 0
void IncreaseRecord (int *Cur, int Value) {
  int Index;

  for (Index = 0; Index < 31; Index++) {
    Cur[Index] += ((Value & 1) == 0) ? 0 : 1;
    Value >>= 1;
  }
}

void DecreaseRecord (int *Cur, int Value) {
  int Index;

  for (Index = 0; Index < 31; Index++) {
    Cur[Index] -= ((Value & 1) == 0) ? 0 : 1;
    Value >>= 1;
  }
}

bool IsZero (int *Max) {
  int  Index;

  for (Index = 0; Index < 31; Index++) {
    if (Max[Index] != 0) {
      return false;
    }
  }
  return true;
}

bool LargeOrEuqalMax (int *Cur, int *Max) {
  int  Index;

  for (Index = 0; Index < 31; Index++) {
    if (Max[Index] != 0 && Cur[Index] == 0) {
      return false;
    }
  }
  return true;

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

#if 0
//
// You are given a 0-indexed array nums of length n, consisting of non-negative integers. For each
// index i from 0 to n - 1, you must determine the size of the minimum sized non-empty subarray of
// nums starting at i (inclusive) that has the maximum possible bitwise OR.
//
// In other words, let Bij be the bitwise OR of the subarray nums[i...j]. You need to find the smallest
// subarray starting at i, such that bitwise OR of this subarray is equal to max(Bik) where i <= k <= n - 1.
// The bitwise OR of an array is the bitwise OR of all the numbers in it.
//
// Return an integer array answer of size n where answer[i] is the length of the minimum sized subarray
// starting at i with maximum bitwise OR.
//
// A subarray is a contiguous non-empty sequence of elements within an array.
//
// Constraints:
//
// n == nums.length
// 1 <= n <= 10^5
// 0 <= nums[i] <= 10^9
//
// Runtime 76 ms    Beats 10.00%
// Memory  46.66 MB Beats 10.00%
//
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* smallestSubarrays(int* nums, int numsSize, int* returnSize) {
  int  MaxOr;
  int  Max[31] = {0};
  int  Cur[31] = {0};
  int  Index;
  int  Left;
  int  Right;
  int  *Result;


  Result = malloc (numsSize * sizeof (int));
  for (Index = 0; Index < numsSize; Index++) {
    IncreaseRecord (Max, nums[Index]);
  }

  for (Left = 0, Right = 0; Left < numsSize; Left++) {
    Index = Right;
    while (Right <= Left || (Right < numsSize && !IsZero (Max) && !LargeOrEuqalMax (Cur, Max))) {
      IncreaseRecord (Cur, nums[Right++]);
    }
    Result[Left] = Right - Left;
    DecreaseRecord (Cur, nums[Left]);
    DecreaseRecord (Max, nums[Left]);
  }
  *returnSize = numsSize;

  return Result;
}
#endif

#if 0
void IncreaseRecord (int *Cur, int Value) {
  int Index;

  for (Index = 0; Value != 0; Index++) {
    Cur[Index] += (Value & 1);
    Value >>= 1;
  }
}

void DecreaseRecord (int *Cur, int Value) {
  int Index;

  for (Index = 0; Value != 0; Index++) {
    Cur[Index] -= (Value & 1);
    Value >>= 1;
  }
}


bool MatchMax (int *Cur, int *Max, int MaxBit) {
  int  Index;

  for (Index = 0; Index < MaxBit + 1; Index++) {
    if (Max[Index] != 0 && Cur[Index] == 0) {
      return false;
    }
  }
  return true;


//
// You are given a 0-indexed array nums of length n, consisting of non-negative integers. For each
// index i from 0 to n - 1, you must determine the size of the minimum sized non-empty subarray of
// nums starting at i (inclusive) that has the maximum possible bitwise OR.
//
// In other words, let Bij be the bitwise OR of the subarray nums[i...j]. You need to find the smallest
// subarray starting at i, such that bitwise OR of this subarray is equal to max(Bik) where i <= k <= n - 1.
// The bitwise OR of an array is the bitwise OR of all the numbers in it.
//
// Return an integer array answer of size n where answer[i] is the length of the minimum sized subarray
// starting at i with maximum bitwise OR.
//
// A subarray is a contiguous non-empty sequence of elements within an array.
//
// Constraints:
//
// n == nums.length
// 1 <= n <= 10^5
// 0 <= nums[i] <= 10^9
//
// Runtime 31    ms  Beats  100.00%
// Memory  46.64 MB  Beats  10.00%
//
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* smallestSubarrays(int* nums, int numsSize, int* returnSize) {
  int  Max[31] = {0};
  int  Cur[31] = {0};
  int  Index;
  int  Left;
  int  Right;
  int  *Result;
  int  MaxBit;


  Result = malloc (numsSize * sizeof (int));
  for (Index = 0; Index < numsSize; Index++) {
    IncreaseRecord (Max, nums[Index]);
  }
  for (MaxBit = 30; MaxBit > 0; MaxBit--) {
    if (Max[MaxBit] != 0) {
      break;
    }
  }
  for (Left = 0, Right = 0; Left < numsSize; Left++) {
    Index = Right;
    while (Right <= Left || (Right < numsSize && !MatchMax (Cur, Max, MaxBit))) {
      IncreaseRecord (Cur, nums[Right++]);
    }
    Result[Left] = Right - Left;
    DecreaseRecord (Cur, nums[Left]);
    DecreaseRecord (Max, nums[Left]);
  }
  *returnSize = numsSize;

  return Result;
}
#endif

//
// You are given a 0-indexed array nums of length n, consisting of non-negative integers. For each
// index i from 0 to n - 1, you must determine the size of the minimum sized non-empty subarray of
// nums starting at i (inclusive) that has the maximum possible bitwise OR.
//
// In other words, let Bij be the bitwise OR of the subarray nums[i...j]. You need to find the smallest
// subarray starting at i, such that bitwise OR of this subarray is equal to max(Bik) where i <= k <= n - 1.
// The bitwise OR of an array is the bitwise OR of all the numbers in it.
//
// Return an integer array answer of size n where answer[i] is the length of the minimum sized subarray
// starting at i with maximum bitwise OR.
//
// A subarray is a contiguous non-empty sequence of elements within an array.
//
// Constraints:
//
// n == nums.length
// 1 <= n <= 10^5
// 0 <= nums[i] <= 10^9
//
// Runtime 31    ms  Beats  100.00%
// Memory  46.64 MB  Beats  10.00%
//
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* smallestSubarrays(int* nums, int numsSize, int* returnSize) {
  int  Cur[31] = {0};
  int  Index;
  int  Bits;
  int  *Result;

  //
  // Refer to https://leetcode.com/problems/smallest-subarrays-with-maximum-bitwise-or/solutions/2588015/java-c-python-bit-solution-with-explanation/?envType=daily-question&envId=2025-07-29
  //

  Result = malloc (numsSize * sizeof (int));
  for (Index = numsSize - 1; Index >= 0; Index--) {
    Result[Index] = 1;
    for (Bits = 0; Bits < 31; Bits++) {
      if (((nums[Index] >> Bits) & 1) == 1) {
        Cur[Bits] = Index;
      }
      if (Result[Index] < Cur[Bits] - Index + 1) {
        Result[Index] = Cur[Bits] - Index + 1;
      }
    }
  }

  *returnSize = numsSize;

  return Result;
}


bool IsMatch (int *Res, int ResSize, int *ExpectedRes, int ExpectedResSize) {
  int  Index;

  if (ResSize != ExpectedResSize) {
    return false;
  }
  for (Index = 0; Index < ResSize; Index++) {
    if (Res[Index] != ExpectedRes[Index]) {
      return false;
    }
  }
  return true;
}

int
main (
  void
  )
{
  int  nums1[] = {1,0,2,1,3};
  int  nums1Res[] = {3,3,2,2,1};
  int  nums2[] = {1,2};
  int  nums2Res[] = {2,1};
  int  nums3[] = {4,0,5,6,3,2};
  int  nums3Res[] = {4,3,2,2,1,1};
  int  nums4[] = {0};
  int  nums4Res[] = {1};
  int  nums5[] = {0,0,0,0,0,0,0,0,0,0,0,0,0,8,0,0,0,0,0,0,0,0,0,0,0,0,0,16,0,0,1,0,2,0,16,0,0,0,0,0,0,0,0,4,32,16,0,0,0,32,0,0,0,0,10,0,0,0,0,0,0,0,0,0,0,0,0,0,4,0,1,0,0,0,0,16,0,0,0,0,0,0,0,32,0,0,0,0,1,4,0};
  int  nums5Res[] = {45,44,43,42,41,40,39,38,37,36,35,34,33,32,41,40,39,38,37,36,35,34,33,32,31,30,29,28,27,26,25,40,39,38,37,36,35,34,33,32,31,30,29,28,27,26,30,29,28,27,34,33,32,31,30,29,28,27,26,25,24,23,22,21,20,19,18,17,16,21,20,19,18,17,16,15,14,13,12,11,10,9,8,7,6,5,4,3,2,1,1};
  int  nums6[] = {0,0,0,0,0,0,0,0,0,8,0,0,0,0,0,0,0,32,2,0,0,0,0,0,0,28,16,32,0,0,0,0,0,0,0,1,0,8,0,0,0,0,0,0,0,0,0,32,0,0,0,0,0,0,0,0,16,0,0,0,0,2,0,0,32,0,0,0,4,16,0,4,0,32,0,0,8,0,1,1,0,0,0,0,0};
  int  nums6Res[] = {36,35,34,33,32,31,30,29,28,27,26,25,24,23,22,21,20,19,18,43,42,41,40,39,38,37,43,42,41,40,39,38,37,36,35,34,43,42,41,40,39,38,37,36,35,34,33,32,31,30,29,28,27,26,25,24,23,22,21,20,19,18,17,16,15,14,13,12,11,10,9,8,7,6,5,4,3,2,1,1,1,1,1,1,1};
  int  *Result;
  int  ResultSize;
  //
  // Example 1:
  //
  // Input: nums = [1,0,2,1,3]
  // Output: [3,3,2,2,1]
  // Explanation:
  // The maximum possible bitwise OR starting at any index is 3.
  // - Starting at index 0, the shortest subarray that yields it is [1,0,2].
  // - Starting at index 1, the shortest subarray that yields the maximum bitwise OR is [0,2,1].
  // - Starting at index 2, the shortest subarray that yields the maximum bitwise OR is [2,1].
  // - Starting at index 3, the shortest subarray that yields the maximum bitwise OR is [1,3].
  // - Starting at index 4, the shortest subarray that yields the maximum bitwise OR is [3].
  // Therefore, we return [3,3,2,2,1].
  // Example 2:
  //
  // Input: nums = [1,2]
  // Output: [2,1]
  // Explanation:
  // Starting at index 0, the shortest subarray that yields the maximum bitwise OR is of length 2.
  // Starting at index 1, the shortest subarray that yields the maximum bitwise OR is of length 1.
  // Therefore, we return [2,1].
  //
  printf ("\n\n");




  Result = smallestSubarrays (nums1, sizeof (nums1) / sizeof (int), &ResultSize);
  if (IsMatch (Result, ResultSize, nums1Res, sizeof (nums1Res) / sizeof (int))) {
    printf ("The test reuslt is passed and the result is :\n");
    PrintArray (Result, ResultSize);
  } else {
    printf ("The test reuslt is failed and the expected result is :\n");
    PrintArray (nums1Res, sizeof (nums1Res) / sizeof (int));
    printf ("But the result is :\n");
    PrintArray (Result, ResultSize);
  }

  Result = smallestSubarrays (nums2, sizeof (nums2) / sizeof (int), &ResultSize);
  if (IsMatch (Result, ResultSize, nums2Res, sizeof (nums2Res) / sizeof (int))) {
    printf ("The test reuslt is passed and the result is :\n");
    PrintArray (Result, ResultSize);
  } else {
    printf ("The test reuslt is failed and the expected result is :\n");
    PrintArray (nums2Res, sizeof (nums2Res) / sizeof (int));
    printf ("But the result is :\n");
    PrintArray (Result, ResultSize);
  }

  Result = smallestSubarrays (nums3, sizeof (nums3) / sizeof (int), &ResultSize);
  if (IsMatch (Result, ResultSize, nums3Res, sizeof (nums3Res) / sizeof (int))) {
    printf ("The test reuslt is passed and the result is :\n");
    PrintArray (Result, ResultSize);
  } else {
    printf ("The test reuslt is failed and the expected result is :\n");
    PrintArray (nums3Res, sizeof (nums3Res) / sizeof (int));
    printf ("But the result is :\n");
    PrintArray (Result, ResultSize);
  }

  Result = smallestSubarrays (nums4, sizeof (nums4) / sizeof (int), &ResultSize);
  if (IsMatch (Result, ResultSize, nums4Res, sizeof (nums4Res) / sizeof (int))) {
    printf ("The test reuslt is passed and the result is :\n");
    PrintArray (Result, ResultSize);
  } else {
    printf ("The test reuslt is failed and the expected result is :\n");
    PrintArray (nums4Res, sizeof (nums4Res) / sizeof (int));
    printf ("But the result is :\n");
    PrintArray (Result, ResultSize);
  }

  Result = smallestSubarrays (nums5, sizeof (nums5) / sizeof (int), &ResultSize);
  if (IsMatch (Result, ResultSize, nums5Res, sizeof (nums5Res) / sizeof (int))) {
    printf ("The test reuslt is passed and the result is :\n");
    PrintArray (Result, ResultSize);
  } else {
    printf ("The test reuslt is failed and the expected result is :\n");
    PrintArray (nums5Res, sizeof (nums5Res) / sizeof (int));
    printf ("But the result is :\n");
    PrintArray (Result, ResultSize);
  }

  Result = smallestSubarrays (nums6, sizeof (nums6) / sizeof (int), &ResultSize);
  if (IsMatch (Result, ResultSize, nums6Res, sizeof (nums6Res) / sizeof (int))) {
    printf ("The test reuslt is passed and the result is :\n");
    PrintArray (Result, ResultSize);
  } else {
    printf ("The test reuslt is failed and the expected result is :\n");
    PrintArray (nums6Res, sizeof (nums6Res) / sizeof (int));
    printf ("But the result is :\n");
    PrintArray (Result, ResultSize);
  }

  return 0;
}