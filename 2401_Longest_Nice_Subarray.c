#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
// 
// You are given an array nums consisting of positive integers.
// 
// We call a subarray of nums nice if the bitwise AND of every pair of elements that are in different positions in 
// the subarray is equal to 0.
// 
// Return the length of the longest nice subarray.
// 
// A subarray is a contiguous part of an array.
// 
// Note that subarrays of length 1 are always considered nice.
// 
// Constraints:
// 
// 1 <= nums.length <= 105
// 1 <= nums[i] <= 109
// 
// Runtime     2 ms      Beats 23.81%
// Memory  15.11 MB      Beats 76.19%
// 
//
int longestNiceSubarray(int* nums, int numsSize) {
  int  Left;
  int  Right;
  int  Result;
  int  Used;
  //
  // (1). According to the definion of sub-array, it should be no any bit appears more than once in this sub-array.
  //      we can use or operation to get the nice sub-array.
  // (2). consider A ^ A == 0, we can use "^" operator to remove item in sub-array. Hence, siding window algorithm can 
  //      be used here. 
  //
  Result = 1;
  Used   = 0;
  Left   = 0;
  for (Right = 0; Right < numsSize; Right++) {
    while ((Used & nums[Right]) != 0) {
      Used ^= nums[Left++];
    }
    Used |= nums[Right];
    if (Right - Left + 1 > Result) {
      Result = Right - Left + 1;
    }
  }
  
  return Result;
}

int
main (
  void
  )
{
  int  Result;
  int  Logs1[5] = {1,3,8,48,10};
  int  Logs2[5] = {3,1,5,11,13};




  printf ("\n\n");

  Result = longestNiceSubarray (Logs1, sizeof (Logs1) / sizeof (int));
  if (Result == 3) {
    printf ("The longest nice subarray is 3 and result is passed.\n");
  } else {
    printf ("The longest nice subarray should be 3 but the result is %d so it is failed.\n", Result);
  }

  Result = longestNiceSubarray (Logs2, sizeof (Logs2) / sizeof (int));
  if (Result == 1) {
    printf ("The longest nice subarray is 1 and result is passed.\n");
  } else {
    printf ("The longest nice subarray should be 1 but the result is %d so it is failed.\n", Result);
  }
}