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
#if 0
//
// You are given an integer array nums and two integers minK and maxK.
//
// A fixed-bound subarray of nums is a subarray that satisfies the following conditions:
//
// The minimum value in the subarray is equal to minK.
// The maximum value in the subarray is equal to maxK.
// Return the number of fixed-bound subarrays.
//
// A subarray is a contiguous part of an array.
//
// Constraints:
//
// 2 <= nums.length <= 10^5
// 1 <= nums[i], minK, maxK <= 10^6
//
// Runtime    4     ms  Beats  54.55%
// Memory     15.85 MB  Beats  27.27%
//
long long countSubarrays(int* nums, int numsSize, int minK, int maxK) {
  int        MaxCount;
  int        MinCount;
  int        Left;
  int        Right;
  int        NotInRegion;
  int        Index;
  long long  Result;

  //
  // Find not In region Idex first
  //
  NotInRegion = numsSize;
  for (Index = 0; Index < numsSize; Index++) {
    if (nums[Index] < minK || nums[Index] > maxK) {
      NotInRegion = Index;
      break;
    }
  }
  MaxCount    = 0;
  MinCount    = 0;
  Result      = 0;
  for (Left = 0, Right = 0; Right < numsSize; Right++) {
    //
    // Reset Left, Right, MinCount, MaxCount if find not in region value.
    //
    if (nums[Right] < minK || nums[Right] > maxK) {
      Left  = Right + 1;
      MinCount = 0;
      MaxCount = 0;
      continue;
    }
    //
    // Add MinCount or MaxCount by condition.
    //
    if (nums[Right] == minK) {
      MinCount++;
    }
    if (nums[Right] == maxK) {
      MaxCount++;
    }
    //
    // Update NotInRegion if it is smaller than Right.
    //
    if (NotInRegion < Right) {
      NotInRegion = numsSize;
      for (Index = Right + 1; Index < numsSize; Index++) {
        if (nums[Index] < minK || nums[Index] > maxK) {
          NotInRegion = Index;
          break;
        }
      }
    }
    //
    // Using sliding window and NotInRegion to calculate value.
    //
    while (MaxCount != 0 &&  MinCount != 0) {
      Result += NotInRegion - Right;
      if (nums[Left] == minK) {
        MinCount--;
      }
      if (nums[Left] == maxK) {
        MaxCount--;
      }
      Left++;
    }
  }

  return Result;
}
#endif
//
// You are given an integer array nums and two integers minK and maxK.
//
// A fixed-bound subarray of nums is a subarray that satisfies the following conditions:
//
// The minimum value in the subarray is equal to minK.
// The maximum value in the subarray is equal to maxK.
// Return the number of fixed-bound subarrays.
//
// A subarray is a contiguous part of an array.
//
// Constraints:
//
//  2 <= nums.length <= 10^5
//  1 <= nums[i], minK, maxK <= 10^6
//
// Runtime 0     ms    Beats  100.00%
// Memory  15.85 MB    Beats  27.27%
//
long long countSubarrays(int* nums, int numsSize, int minK, int maxK) {
  long long Result;
  int       MinIndex;
  int       MaxIndex;
  int       MinValidIndex;
  int       InvalidIndex;
  int       Index;
  //
  // The score of my origial isn't goot in all of solutions.
  // Check other solution, I found we needn't count the mink and maxk number,
  // instead, we just need remember the max index of the them.
  // When we have these information, we can use min of them, and not in region index
  // to clacluate the count of subarray from left side do reduce extra effort to get not in region index
  //
  Result       = 0;
  MinIndex     = -1;
  MaxIndex     = -1;
  InvalidIndex = -1;
  for (Index = 0; Index < numsSize; Index++) {
    if (nums[Index] < minK || nums[Index] > maxK) {
      InvalidIndex = Index;
    }
    if (nums[Index] == minK) {
      MinIndex =  Index;
    }
    if (nums[Index] == maxK) {
      MaxIndex =  Index;
    }
    MinValidIndex = MinIndex < MaxIndex ? MinIndex : MaxIndex;
    if (MinValidIndex > InvalidIndex) {
      Result += MinValidIndex - InvalidIndex;
    }
  }
  return Result;
}
int
main (
  void
  )
{
  long long   Result;
  int         Logs1[6] =   {1,3,5,2,7,5};
  int         Logs2[4] =   {1,1,1,1};
  int         Logs3[2] =   {4,3};
  //
  //  Example 1:
  //
  //  Input: nums = [1,3,5,2,7,5], minK = 1, maxK = 5
  //  Output: 2
  //  Explanation: The fixed-bound subarrays are [1,3,5] and [1,3,5,2].
  //  Example 2:
  //
  //  Input: nums = [1,1,1,1], minK = 1, maxK = 1
  //  Output: 10
  //  Explanation: Every subarray of nums is a fixed-bound subarray. There are 10 possible subarrays.
  //
  printf ("\n\n");

  Result = countSubarrays (Logs1, sizeof (Logs1) / sizeof (int), 1, 5);
  if (Result == 2) {
    printf ("The countSubarrays is 2 and result is passed.\n");
  } else {
    printf ("The countSubarrays is 2 but the result is %lld so it is failed.\n", Result);
  }

  Result = countSubarrays (Logs2, sizeof (Logs2) / sizeof (int), 1, 1);
  if (Result == 10) {
    printf ("The countSubarrays is 10 and result is passed.\n");
  } else {
    printf ("The countSubarrays is 10 but the result is %lld so it is failed.\n", Result);
  }
  Result = countSubarrays (Logs3, sizeof (Logs3) / sizeof (int), 3, 3);
  if (Result == 1) {
    printf ("The countSubarrays is 1 and result is passed.\n");
  } else {
    printf ("The countSubarrays is 1 but the result is %lld so it is failed.\n", Result);
  }
}