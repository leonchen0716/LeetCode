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

void
PrintLongArray (long long  *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3lld", matrix[Row]);
  }
  printf ("\n");
}

//
// Given an array of distinct integers nums and a target integer target,
// return the number of possible combinations that add up to target.
//
// The answer is guaranteed to fit in a 32-bit integer.
//
// Runtime: 0 ms
// Memory Usage: 5.8 MB
//
int combinationSum4(int* nums, int numsSize, int target){
  unsigned long long *Dp;
  int                Index;
  int                TIndex;
  int                Result;

  //
  // Rutime error is using long logn
  // Line 14: Char 20: runtime error: signed integer overflow: 9223372036854775807 + 1 cannot be represented in type '
  // Therefore, using unsigned long long.
  Dp = (unsigned long long *)calloc ((target + 1), sizeof (unsigned long long));
  Dp[0] = 1;
  for (TIndex = 1; TIndex <= target; TIndex ++) {
    for (Index = 0; Index < numsSize; Index++) {
      if (TIndex - nums[Index] >= 0) {
        Dp[TIndex] += Dp[TIndex - nums[Index]];
      }
    }
  }
  Result = (int)Dp[target];
  free (Dp);
  return Result;

}
//
// Input: nums = [1,2,3], target = 4
// Output: 7
// Explanation:
// The possible combination ways are:
// (1, 1, 1, 1)
// (1, 1, 2)
// (1, 2, 1)
// (1, 3)
// (2, 1, 1)
// (2, 2)
// (3, 1)
// Note that different sequences are counted as different combinations.
// Example 2:
//
// Input: nums = [9], target = 3
// Output: 0
//
void
main (
  void
  )
{
  int  Nums1[3] = {1, 2, 3};
  int  Nums2[1] = {9};

  printf ("combinationSum4 is %d\n", combinationSum4 (Nums1, 3, 4));
  printf ("combinationSum4 is %d\n", combinationSum4 (Nums2, 1, 3));
}



