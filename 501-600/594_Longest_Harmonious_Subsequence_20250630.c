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

#if 0
int cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}


//
//  We define a harmonious array as an array where the difference between its maximum value and its minimum value is exactly 1.
//
//  Given an integer array nums, return the length of its longest harmonious subsequence among all its possible subsequences.
//
//  Constraints:
//
//  1 <= nums.length <= 2 * 10^4
//  -10^9 <= nums[i] <= 10^9
//
// Runtime 23    ms  Beats  63.83%
// Memory  10.92 MB  Beats  73.40%
//
int findLHS(int* nums, int numsSize) {
  int  Cur;
  int  PlusOne;
  bool InPlusOne;
  int  Max;
  int  Index;

  //
  // Sort array from small to high.
  //
  qsort (nums, numsSize, sizeof (int), cmp);
  InPlusOne = false;
  Cur       = 1;
  Max       = 0;

  for (Index = 1; Index < numsSize; Index++) {

    if (!InPlusOne) {
      //
      // Not in plus one region.
      // 1. Same with previous value, just increast current value.
      // 2. Value == Previous Value + 1. Set entering plus one region and set the plus one value to 1.
      // 3. Value != Previous Value + 1. Still not in plus one region and set Current value to 1.
      //
      if (nums[Index] == nums[Index - 1]) {
        Cur++;
      } else if (nums[Index] == nums[Index - 1] + 1) {
        InPlusOne = true;
        PlusOne   = 1;
      } else {
        Cur = 1;
      }
      //
      // In plus one region.
      // 1. Same with previous value, just increast plus one value.
      // 2. If Value != Previous Value, check if the "Max < Cur + PlusOne" and update Max if it is true.
      // 2. Value == Previous Value + 1. Still in plus one region. Set Plus one value to current value and set plus one value to 1.
      // 3. Value != Previous Value + 1. Exitting plus one region and set current value to 1.
      //
    } else {
      if (nums[Index] == nums[Index - 1]) {
        PlusOne++;
        continue;
      }
      if (Max < Cur + PlusOne) {
        Max = Cur + PlusOne;
      }
      if (nums[Index] == nums[Index - 1] + 1) {
        Cur = PlusOne;
        PlusOne = 1;
      } else {
        InPlusOne = false;
        Cur = 1;
      }
    }
  }
  //
  // Update Max if it is still in plus one region.
  //
  if (InPlusOne && Max < Cur + PlusOne) {
    Max = Cur + PlusOne;
  }

  return Max;
}
#endif

int cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}
//
//  We define a harmonious array as an array where the difference between its maximum value and its minimum value is exactly 1.
//
//  Given an integer array nums, return the length of its longest harmonious subsequence among all its possible subsequences.
//
//  Constraints:
//
//  1 <= nums.length <= 2 * 10^4
//  -10^9 <= nums[i] <= 10^9
//
// Runtime 12    ms  Beats  98.94%
// Memory  10.99 MB  Beats  73.40%
//
//
int findLHS(int* nums, int numsSize) {
  int  End;
  int  Start;
  int  Max;

  //
  // Sort array from small to high.
  //
  qsort (nums, numsSize, sizeof (int), cmp);

  //
  // Simplify this logic by using two pointer.
  //
  Max = 0;
  Start = 0;
  for (End = 1; End < numsSize; End++) {
    while (nums[End] - nums[Start] > 1) {
      Start++;
    }
    if (nums[End] - nums[Start] == 1) {
      if (Max < End - Start + 1) {
        Max = End - Start + 1;
      }
    }
  }
  return Max;
}




int
main (
  void
  )
{
  int   nums1[] = {1,3,2,2,5,2,3,7};
  int   nums2[] = {1,2,3,4};
  int   nums3[] = {1,1,1,1};
  int   nums4[] = {1,2,2,1};
  int   Result;
  //
  // Example 1:
  //
  // Input: nums = [1,3,2,2,5,2,3,7]
  //
  // Output: 5
  //
  // Explanation:
  //
  // The longest harmonious subsequence is [3,2,2,2,3].
  //
  // Example 2:
  //
  // Input: nums = [1,2,3,4]
  //
  // Output: 2
  //
  // Explanation:
  //
  // The longest harmonious subsequences are [1,2], [2,3], and [3,4], all of which have a length of 2.
  //
  // Example 3:
  //
  // Input: nums = [1,1,1,1]
  //
  // Output: 0
  //
  // Explanation:
  //
  // No harmonic subsequence exists.
  //
  printf ("\n\n");

  Result = findLHS (nums1, sizeof (nums1) / sizeof (int));
  if (Result == 5) {
    printf ("The test result is passed and the reuslt is %d\n", Result);
  } else {
    printf ("The test result is failed. The expected reuslt is %d but the result is %d\n", 5, Result);
  }

  Result = findLHS (nums2, sizeof (nums2) / sizeof (int));
  if (Result == 2) {
    printf ("The test result is passed and the reuslt is %d\n", Result);
  } else {
    printf ("The test result is failed. The expected reuslt is %d but the result is %d\n", 2, Result);
  }

  Result = findLHS (nums3, sizeof (nums3) / sizeof (int));
  if (Result == 0) {
    printf ("The test result is passed and the reuslt is %d\n", Result);
  } else {
    printf ("The test result is failed. The expected reuslt is %d but the result is %d\n", 0, Result);
  }

  Result = findLHS (nums4, sizeof (nums4) / sizeof (int));
  if (Result == 4) {
    printf ("The test result is passed and the reuslt is %d\n", Result);
  } else {
    printf ("The test result is failed. The expected reuslt is %d but the result is %d\n", 4, Result);
  }

  return 0;
}