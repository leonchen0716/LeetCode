#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"
//
// Given an array of positive integers arr, calculate the sum of all possible odd-length subarrays.
//
// A subarray is a contiguous subsequence of the array.
//
// Return the sum of all odd-length subarrays of arr.
//
// Runtime: 0 ms
// Memory Usage: 6.1 MB
//
int sumOddLengthSubarrays(int* arr, int arrSize){
  //
  //  Algorithm: using samle below to describe it.
  //  [1,2,3,4,5]
  //  1 -> 1*1, 2*1, 3*1, 4*1, 5*1
  //  2 -> 1*1, 2*2, 3*2, 4*2, 5*1
  //  3 -> 1*1, 2*2, 3*3, 4*2, 5*1
  //  4 -> 1*1, 2*2, 3*2, 4*2, 5*1
  //  5 -> 1*1, 2*1, 3*1, 4*1, 5*1
  //       total       Odd   Even
  //  1      5          3     2
  //  2      8          4     4
  //  3      9          5     4
  //  4      8          4     4
  //  5      5          3     2
  //
  //  Total = (0 + 1) * (5 - 0) = 5
  //          (1 + 1) * (5 - 1) = 8
  //          (2 + 1) * (5 - 2) = 9
  //          (3 + 1) * (5 - 3) = 8
  //          (4 + 1) * (5 - 4) = 5
  //
  //          (Index + 1) * (ArraySize - Index)
  //  Odd  = Total / 2 + Total % 2;
  //  Even = Total / 2
  //
  int    Index;
  int    Total;
  int    Current;

  Total = 0;
  for (Index = 0; Index < arrSize; Index++) {
    Current = (Index + 1) * (arrSize - Index);
    Current =  Current / 2 + Current % 2;
    Total += Current * arr[Index];
  }
  return Total;

}
//
// Input: arr = [1,4,2,5,3]
// Output: 58
// Explanation: The odd-length subarrays of arr and their sums are:
// [1] = 1
// [4] = 4
// [2] = 2
// [5] = 5
// [3] = 3
// [1,4,2] = 7
// [4,2,5] = 11
// [2,5,3] = 10
// [1,4,2,5,3] = 15
// If we add all these together we get 1 + 4 + 2 + 5 + 3 + 7 + 11 + 10 + 15 = 58
// Example 2:
//
// Input: arr = [1,2]
// Output: 3
// Explanation: There are only 2 subarrays of odd length, [1] and [2]. Their sum is 3.
// Example 3:
//
// Input: arr = [10,11,12]
// Output: 66
//
void
main (
  void
  )
{
  int Nums1[5] = {1,4,2,5,3};
  int Nums2[2] = {1, 2};
  int Nums3[3] = {10,11,12};

  printf ("The sumOddLengthSubarrays is %d\n", sumOddLengthSubarrays (Nums1, 5));
  printf ("The sumOddLengthSubarrays is %d\n", sumOddLengthSubarrays (Nums2, 2));
  printf ("The sumOddLengthSubarrays is %d\n", sumOddLengthSubarrays (Nums3, 3));



}



