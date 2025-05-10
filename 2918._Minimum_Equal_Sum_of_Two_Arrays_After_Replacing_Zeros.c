#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"
//
// 2918. Minimum Equal Sum of Two Arrays After Replacing Zeros
// Medium
// Topics
// Companies
// Hint
// You are given two arrays nums1 and nums2 consisting of positive integers.
//
// You have to replace all the 0's in both arrays with strictly positive integers such that the sum of elements of both arrays becomes equal.
//
// Return the minimum equal sum you can obtain, or -1 if it is impossible.
//
// Constraints:
//
// 1 <= nums1.length, nums2.length <= 10^5
// 0 <= nums1[i], nums2[i] <= 10^6
//
// Runtime  135   ms   Beats   100.00%
// Memory   18.62 MB   Beats   14.29%
//
long long minSum(int* nums1, int nums1Size, int* nums2, int nums2Size) {
  long long  Total1Org = 0;
  long long  Total1Min = 0;
  int        Num1Zeros = 0;
  long long  Total2Org = 0;
  long long  Total2Min = 0;
  int        Num2Zeros = 0;
  int        Index;

  for (Index = 0; Index < nums1Size; Index++) {
    Total1Org += nums1[Index];
    if (nums1[Index] == 0) {
      Num1Zeros++;
    }
  }
  Total1Min = Total1Org + Num1Zeros;

  for (Index = 0; Index < nums2Size; Index++) {
    Total2Org += nums2[Index];
    if (nums2[Index] == 0) {
      Num2Zeros++;
    }
  }
  Total2Min = Total2Org + Num2Zeros;

  if ((Num1Zeros == 0 && Total1Org < Total2Min) ||
      (Num2Zeros == 0 && Total2Org < Total1Min)) {
    return -1;
  }


  return Total1Min > Total2Min ? Total1Min : Total2Min;
}

int
main (
  void
  )
{
  int        Logs11[] = {3,2,0,1,0};
  int        Logs12[] = {6,5,0};
  int        Logs21[] = {2,0,2,0};
  int        Logs22[] = {1,4};
  long long  Result;

  //
  // Example 1:
  //
  // Input: nums1 = [3,2,0,1,0], nums2 = [6,5,0]
  // Output: 12
  // Explanation: We can replace 0's in the following way:
  // - Replace the two 0's in nums1 with the values 2 and 4. The resulting array is nums1 = [3,2,2,1,4].
  // - Replace the 0 in nums2 with the value 1. The resulting array is nums2 = [6,5,1].
  // Both arrays have an equal sum of 12. It can be shown that it is the minimum sum we can obtain.
  // Example 2:
  //
  // Input: nums1 = [2,0,2,0], nums2 = [1,4]
  // Output: -1
  // Explanation: It is impossible to make the sum of both arrays equal.
  //
  printf ("\n\n");


  Result = minSum (Logs11, sizeof(Logs11) / sizeof(int), Logs12, sizeof(Logs12) / sizeof(int));
  if (Result == 12) {
    printf ("The minSum is 12 and result is passed.\n");
  } else {
    printf ("The minSum expected value is 12 but the result is %lld so it is failed.\n", Result);
  }

  Result = minSum (Logs21, sizeof(Logs21) / sizeof(int), Logs22, sizeof(Logs22) / sizeof(int));
  if (Result == -1) {
    printf ("The minSum is -1 and result is passed.\n");
  } else {
    printf ("The minSum expected value is -1 but the result is %lld so it is failed.\n", Result);
  }

}