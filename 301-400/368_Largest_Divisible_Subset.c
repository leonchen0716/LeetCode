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
// Given a set of distinct positive integers nums, return the largest subset answer such that
// every pair (answer[i], answer[j]) of elements in this subset satisfies:
//
// answer[i] % answer[j] == 0, or
// answer[j] % answer[i] == 0
// If there are multiple solutions, return any of them.
//
// Runtime: 20 ms
// Memory Usage: 6.1 MB
//
int* largestDivisibleSubset(int* nums, int numsSize, int* returnSize){
  int  *Dp;
  int  *Next;
  int  Max;
  int  Start;
  int  End;
  int  MaxIndex;
  int  *Result;
  int  Index;

  qsort (nums, numsSize, sizeof (int), cmp);
  Dp    = (int *)calloc (numsSize, sizeof (int));
  Next  = (int *)calloc (numsSize, sizeof (int));
  Max      = 0;
  MaxIndex = 0;
  for (Start = numsSize - 1; Start >= 0; Start--) {
    for (End = Start; End < numsSize; End++) {
      if (nums[End] % nums[Start] == 0 && Dp[Start] < Dp[End] + 1) {
        Dp[Start] = Dp[End] + 1;
        Next[Start] = End;
        if (Max < Dp[Start]) {
          Max      = Dp[Start];
          MaxIndex = Start;
        }
      }
    }
  }
  *returnSize = Max;
  Result = (int *)malloc (Max * sizeof (int));

  for (Index = 0; Index < Max; Index++) {
    Result[Index] = nums[MaxIndex];
    MaxIndex = Next[MaxIndex];
  }
  free (Dp);
  free (Next);
  //
  // Can use the print result to check algorithm.
  //
//  PrintArray (Dp, numsSize);
//  printf ("The max is %d\n", Max);
//  printf ("The MaxIndex is %d\n", MaxIndex);
//  PrintArray (Next, numsSize);

  return Result;
}
//
// Example 1:
//
// Input: nums = [1,2,3]
// Output: [1,2]
// Explanation: [1,3] is also accepted.
// Example 2:
//
// Input: nums = [1,2,4,8]
// Output: [1,2,4,8]
//
void
main (
  void
  )
{
  int  Nums1[3] = {1, 2, 3};
  int  Nums2[4] = {1,2,4,8};
  int  ReturnSize;
  int  *ReturnBuffer;

  ReturnBuffer = largestDivisibleSubset (Nums1, 3, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = largestDivisibleSubset (Nums2, 4, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
}



