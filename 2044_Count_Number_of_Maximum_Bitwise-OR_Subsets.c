#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"


void Dfs (int* nums, int Index, int numsSize, int CurVal, int MaxVal, int *Result) {
  //
  // Enhance code to return as soon as possible.
  //
  if (Index <= numsSize) {
    if (CurVal == MaxVal) {
      *Result += 1 << (numsSize - Index);
      return;
    } else if (Index == numsSize) {
      return;
    }
  }
  Dfs (nums, Index + 1, numsSize, CurVal | nums[Index], MaxVal, Result);
  Dfs (nums, Index + 1, numsSize, CurVal,               MaxVal, Result);
}
//
// Given an integer array nums, find the maximum possible bitwise OR of a subset of nums and return the
// number of different non-empty subsets with the maximum bitwise OR.
//
// An array a is a subset of an array b if a can be obtained from b by deleting some (possibly zero) elements
//   of b. Two subsets are considered different if the indices of the elements chosen are different.
//
// The bitwise OR of an array a is equal to a[0] OR a[1] OR ... OR a[a.length - 1] (0-indexed).
//
// Constraints:
//
// 1 <= nums.length <= 16
// 1 <= nums[i] <= 10^5
//
//
// Runtime  7    ms  Beats  60.53%
// Memory   7.96 MB  Beats  31.58%
//
int countMaxOrSubsets(int* nums, int numsSize) {
  int  MaxValue;
  int  Index;
  int  Result;

  MaxValue = 0;
  for (Index = 0; Index < numsSize; Index++) {
    MaxValue |= nums[Index];
  }
  Result = 0;
  Dfs (nums, 0, numsSize, 0, MaxValue, &Result);


  return Result;
}

int
main (
  void
  )
{
  int          nums1[] = {3,1};
  int          nums2[] = {2,2,2};
  int          nums3[] = {3,2,1,5};
  int          Result;
  //
  //  Example 1:
  //
  //  Input: nums = [3,1]
  //  Output: 2
  //  Explanation: The maximum possible bitwise OR of a subset is 3. There are 2 subsets with a bitwise OR of 3:
  //  - [3]
  //  - [3,1]
  //  Example 2:
  //
  //  Input: nums = [2,2,2]
  //  Output: 7
  //  Explanation: All non-empty subsets of [2,2,2] have a bitwise OR of 2. There are 23 - 1 = 7 total subsets.
  //  Example 3:
  //
  //  Input: nums = [3,2,1,5]
  //  Output: 6
  //  Explanation: The maximum possible bitwise OR of a subset is 7. There are 6 subsets with a bitwise OR of 7:
  //  - [3,5]
  //  - [3,1,5]
  //  - [3,2,5]
  //  - [3,2,1,5]
  //  - [2,5]
  //  - [2,1,5]
  //
  printf ("\n\n");

  Result = countMaxOrSubsets (nums1, sizeof (nums1) / sizeof (int));
  if (Result == 2) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed and the expected result is %d but the result is %d\n", 2, Result);
  }

  Result = countMaxOrSubsets (nums2, sizeof (nums2) / sizeof (int));
  if (Result == 7) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed and the expected result is %d but the result is %d\n", 7, Result);
  }

  Result = countMaxOrSubsets (nums3, sizeof (nums3) / sizeof (int));
  if (Result == 6) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed and the expected result is %d but the result is %d\n", 6, Result);
  }

}