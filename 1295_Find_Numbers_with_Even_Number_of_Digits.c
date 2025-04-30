#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

//
// Given an array nums of integers, return how many of them contain an even number of digits.
//
// 1 <= nums.length <= 500
// 1 <= nums[i] <= 10^5
//
// Runtime 0    ms  Beats 100.00%
// Memory  8.46 MB  Beats 21.02%
//
int findNumbers(int* nums, int numsSize) {
#if 0
  int  Index;
  int  Result;


  Result = 0;
  for (Index = 0; Index < numsSize; Index++) {
    if ((nums[Index] >= 10 && nums[Index] <= 99) ||
        (nums[Index] >= 1000 && nums[Index] <= 9999) ||
        nums[Index] == 100000) {
      Result++;
    }
  }
  return Result;
#endif

  int  Index;
  int  Result;
  int  Cnt;

  Result = 0;
  for (Index = 0; Index < numsSize; Index++) {
     Cnt = 0;
     while (nums[Index] != 0) {
       nums[Index] /= 10;
       Cnt++;
     }
     if ((Cnt & 1) == 0) {
       Result++;
     }
  }
  return Result;

}


int
main (
  void
  )
{
  int         Result;
  int         Logs1[5] =   {12,345,2,6,7896};
  int         Logs2[4] =   {555,901,482,1771};
  int         Logs3[1] =   {100000};
  //
  //  Example 1:
  //
  //  Input: nums = [12,345,2,6,7896]
  //  Output: 2
  //  Explanation:
  //  12 contains 2 digits (even number of digits).
  //  345 contains 3 digits (odd number of digits).
  //  2 contains 1 digit (odd number of digits).
  //  6 contains 1 digit (odd number of digits).
  //  7896 contains 4 digits (even number of digits).
  //  Therefore only 12 and 7896 contain an even number of digits.
  //  Example 2:
  //
  //  Input: nums = [555,901,482,1771]
  //  Output: 1
  //  Explanation:
  //  Only 1771 contains an even number of digits.
  //
  printf ("\n\n");

  Result = findNumbers (Logs1, sizeof (Logs1) / sizeof (int));
  if (Result == 2) {
    printf ("The countSubarrays is 2 and result is passed.\n");
  } else {
    printf ("The countSubarrays is 2 but the result is %d so it is failed.\n", Result);
  }

  Result = findNumbers (Logs2, sizeof (Logs2) / sizeof (int));
  if (Result == 1) {
    printf ("The countSubarrays is 1 and result is passed.\n");
  } else {
    printf ("The countSubarrays is 1 but the result is %d so it is failed.\n", Result);
  }

  Result = findNumbers (Logs3, sizeof (Logs3) / sizeof (int));
  if (Result == 1) {
    printf ("The countSubarrays is 1 and result is passed.\n");
  } else {
    printf ("The countSubarrays is 1 but the result is %d so it is failed.\n", Result);
  }

}