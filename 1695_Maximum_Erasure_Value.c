#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

//
// You are given an array of positive integers nums and want to erase a subarray containing unique
// elements. The score you get by erasing the subarray is equal to the sum of its elements.
//
// Return the maximum score you can get by erasing exactly one subarray.
//
// An array b is called to be a subarray of a if it forms a contiguous subsequence of a, that is, if it
// is equal to a[l],a[l+1],...,a[r] for some (l,r).
//
// 1 <= nums.length <= 10^5
// 1 <= nums[i] <= 10^4
//
//
// Runtim 4     ms  Beats  55.00%
// Memory 16.29 MB  Beats  30.00%
//
int maximumUniqueSubarray(int* nums, int numsSize) {
  int Record[10001] = {0};
  int Cur;
  int Max;
  int Index;
  int Left;


  Cur  = 0;
  Max  = 0;
  Left = 0;
  for (Index = 0; Index < numsSize; Index++) {
    Record[nums[Index]] += 1;
    Cur += nums[Index];
    while (Record[nums[Index]] > 1) {
      Cur -= nums[Left];
      Record[nums[Left]] -= 1;
      Left++;
    }
    if (Max < Cur) {
      Max = Cur;
    }
  }

  return Max;
}


int
main (
  void
  )
{
  int  nums1[] = {4,2,4,5,6};
  int  nums2[] = {5,2,1,2,5,2,1,2,5};
  int  Result;
  //
  //Example 1:
  //
  //Input: nums = [4,2,4,5,6]
  //Output: 17
  //Explanation: The optimal subarray here is [2,4,5,6].
  //Example 2:
  //
  //Input: nums = [5,2,1,2,5,2,1,2,5]
  //Output: 8
  //Explanation: The optimal subarray here is [5,2,1] or [1,2,5].
  //
  //
  printf ("\n\n");




  Result = maximumUniqueSubarray (nums1, sizeof (nums1) / sizeof (int));
  if (Result == 17) {
    printf ("The test reuslt is passed and the result is %d.\n", Result);
  } else {
    printf ("The test result is failed. The expected value is %d but the value is %d\n", 17, Result);
  }

  Result = maximumUniqueSubarray (nums2, sizeof (nums2) / sizeof (int));
  if (Result == 8) {
    printf ("The test reuslt is passed and the result is %d.\n", Result);
  } else {
    printf ("The test result is failed. The expected value is %d but the value is %d\n", 8, Result);
  }

  return 0;
}