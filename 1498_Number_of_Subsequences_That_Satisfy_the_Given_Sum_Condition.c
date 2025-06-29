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
    printf ("  %d", matrix[Row]);
  }
  printf ("\n");
}

int cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}

#define MOD 1000000007

//
// You are given an array of integers nums and an integer target.
//
// Return the number of non-empty subsequences of nums such that the sum of the minimum and maximum element on it is less or equal to target. Since the answer may be too large, return it modulo 109 + 7.
//
// Constraints:
//
// 1 <= nums.length <= 10^5
// 1 <= nums[i] <= 10^6
// 1 <= target <= 10^6
//
// Runtime 39    ms  Beats 100.00%
// Memory  17.90 MB  Beats 22.22%
//
int numSubseq (int* nums, int numsSize, int target) {
  //
  // Refer to https://leetcode.com/problems/number-of-subsequences-that-satisfy-the-given-sum-condition/solutions/709227/java-c-python-two-sum/
  //
  // Sort input A first,
  // For each A[i], find out the maximum A[j]
  // that A[i] + A[j] <= target.
  //
  // For each elements in the subarray A[i+1] ~ A[j],
  // we can pick or not pick,
  // so there are 2 ^ (j - i) subsequences in total.
  // So we can update res = (res + 2 ^ (j - i)) % mod.
  //
  // We don't care the original elements order,
  // we only want to know the count of sub sequence.
  // So we can sort the original A, and the result won't change.
  //
  int  *Pows;
  int  Index;
  int  Res;
  int  Left;
  int  Right;

  qsort (nums, numsSize, sizeof (int), cmp);

  Pows = malloc (numsSize * sizeof (int));
  Pows[0] = 1;
  for (Index = 1; Index < numsSize; Index++) {
    Pows[Index] = (Pows[Index - 1] * 2) % MOD;
  }
  Right = numsSize - 1;
  Left  = 0;
  Res   = 0;
  while (Left <= Right) {
    if (nums[Left] + nums[Right] > target) {
      Right--;
    } else {
      Res = (Res + Pows [Right - Left++]) % MOD;
    }
  }
  return Res;

}

int
main (
  void
  )
{
  int nums1[] = {3,5,6,7};
  int nums2[] = {3,3,6,8};
  int nums3[] = {2,3,3,4,6,7};
  int Result;
  //
  // Example 1:
  //
  // Input: nums = [3,5,6,7], target = 9
  // Output: 4
  // Explanation: There are 4 subsequences that satisfy the condition.
  // [3] -> Min value + max value <= target (3 + 3 <= 9)
  // [3,5] -> (3 + 5 <= 9)
  // [3,5,6] -> (3 + 6 <= 9)
  // [3,6] -> (3 + 6 <= 9)
  // Example 2:
  //
  // Input: nums = [3,3,6,8], target = 10
  // Output: 6
  // Explanation: There are 6 subsequences that satisfy the condition. (nums can have repeated numbers).
  // [3] , [3] , [3,3], [3,6] , [3,6] , [3,3,6]
  // Example 3:
  //
  // Input: nums = [2,3,3,4,6,7], target = 12
  // Output: 61
  // Explanation: There are 63 non-empty subsequences, two of them do not satisfy the condition ([6,7], [7]).
  // Number of valid subsequences (63 - 2 = 61).
  //

  Result = numSubseq (nums1, sizeof (nums1) / sizeof (int), 9);
  if (Result == 4) {
    printf ("The test result is passed and the result is %d\n", Result);
  } else {
    printf ("The test result is failed. The expected result is %d but the result is %d\n", 4, Result);
  }

  Result = numSubseq (nums2, sizeof (nums2) / sizeof (int), 10);
  if (Result == 6) {
    printf ("The test result is passed and the result is %d\n", Result);
  } else {
    printf ("The test result is failed. The expected result is %d but the result is %d\n", 6, Result);
  }

  Result = numSubseq (nums3, sizeof (nums3) / sizeof (int), 12);
  if (Result == 61) {
    printf ("The test result is passed and the result is %d\n", Result);
  } else {
    printf ("The test result is failed. The expected result is %d but the result is %d\n", 61, Result);
  }
}