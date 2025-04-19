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

  printf ("The array after sorted is....\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}


int Cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}

#if 0
long long GetCountLess (int* nums, int numsSize, int val) {
  int       Left;
  int       Right;
  long long Result;

  Result = 0;
  for (Left = 0, Right = numsSize - 1; Left < numsSize - 1, Left < Right; Left++) {
    while (Right > Left && nums[Left] + nums[Right] > val) {
      Right--;
    }
    Result += Right - Left;
  }
  printf ("Result = %lld\n", Result);
  return Result;
}
//
// Given a 0-indexed integer array nums of size n and two integers lower and upper, return the number of fair pairs.
//
// A pair (i, j) is fair if:
//
// 0 <= i < j < n, and
// lower <= nums[i] + nums[j] <= upper
//
// Runtime  56    ms   Beats  84.62%
// Memory   16.74 MB   Beats  42.31%
//
//
long long countFairPairs(int* nums, int numsSize, int lower, int upper) {
  //
  // The order isn't matter, just need sort it from low to high.
  // Using all of the pair equal or less than upper to sub
  // all of the pair equal or less than lower - 1
  //
  qsort (nums, numsSize, sizeof (int)  , Cmp);
  return GetCountLess (nums, numsSize, upper) - GetCountLess (nums, numsSize, lower - 1);
}
#endif
#if 1
//
// Given a 0-indexed integer array nums of size n and two integers lower and upper, return the number of fair pairs.
//
// A pair (i, j) is fair if:
//
// 0 <= i < j < n, and
// lower <= nums[i] + nums[j] <= upper
//
// Runtime 47 ms     Beats  96.15%
// Memory  16.78 MB  Beats  42.31%
//
//
long long countFairPairs(int* nums, int numsSize, int lower, int upper) {
  int         Index;
  int         Left;
  int         Right;
  long long   Result;
  //
  // The order isn't matter, just need sort it from low to high.
  // Using all of the pair equal or less than upper to sub
  // all of the pair equal or less than lower - 1
  //
  qsort (nums, numsSize, sizeof (int)  , Cmp);
//  PrintArray (nums, numsSize);
  Left   = numsSize - 1;
  Right  = numsSize - 1;
  Result = 0;
  for (Index = 0; Index < numsSize - 1 && Left > Index || Right > Index; Index++) {

    while (Left > Index && nums[Index] + nums[Left] > lower - 1) {
      Left--;
    }

    while (Right > Index && nums[Index] + nums[Right] > upper) {
      Right--;
    }
//    printf ("Index = %d, Left = %d, Right = %d\n", Index, Left, Right);
    Result += Right - (Left < Index ? Index : Left);
  }
  return Result;
}
#endif

int
main (
  void
  )
{
  int  Result;
  int  Logs1[6] = {0,1,7,4,4,5};
  int  Logs2[5] = {1,7,9,2,5};
  int  Logs3[6] = {0,0,0,0,0,0};
  //
  //Example 1:
  //
  //Input: nums = [0,1,7,4,4,5], lower = 3, upper = 6
  //Output: 6
  //Explanation: There are 6 fair pairs: (0,3), (0,4), (0,5), (1,3), (1,4), and (1,5).
  //Example 2:
  //
  //Input: nums = [1,7,9,2,5], lower = 11, upper = 11
  //Output: 1
  //Explanation: There is a single fair pair: (2,3).
  //
  printf ("\n\n");

  Result = countFairPairs (Logs1, sizeof (Logs1) / sizeof (int), 3, 6);
  if (Result == 6) {
    printf ("The countFairPairs value is 6 and result is passed.\n");
  } else {
    printf ("The countFairPairs value is 6 but the result is %d so it is failed.\n", Result);
  }

  Result = countFairPairs (Logs2, sizeof (Logs2) / sizeof (int), 11, 11);
  if (Result == 1) {
    printf ("The countFairPairs value is 1 and result is passed.\n");
  } else {
    printf ("The countFairPairs value is 1 but the result is %d so it is failed.\n", Result);
  }

  Result = countFairPairs (Logs3, sizeof (Logs3) / sizeof (int), 0, 0);
  if (Result == 15) {
    printf ("The countFairPairs value is 15 and result is passed.\n");
  } else {
    printf ("The countFairPairs value is 15 but the result is %d so it is failed.\n", Result);
  }
}