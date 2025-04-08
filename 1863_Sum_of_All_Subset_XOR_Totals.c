#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

//
//The XOR total of an array is defined as the bitwise XOR of all its elements, or 0 if the array is empty.
//
//For example, the XOR total of the array [2,5,6] is 2 XOR 5 XOR 6 = 1.
//Given an array nums, return the sum of all XOR totals for every subset of nums.
//
//Note: Subsets with the same elements should be counted multiple times.
//
//An array a is a subset of an array b if a can be obtained from b by deleting some (possibly zero) elements of b.
//
//Constraints:
//
//1 <= nums.length <= 12
//1 <= nums[i] <= 20
//
int subsetXORSum(int* nums, int numsSize) {
  int  Index;
  int  XorIndex;
  int  Total;
  int  Result;
  int  TotalCount;


  TotalCount = 1 << numsSize;
  Result = 0;
  for (Index = 0; Index < TotalCount; Index++) {
    Total = 0;
    for (XorIndex = 0; XorIndex < numsSize; XorIndex++) {
      if ((Index & (1 << XorIndex)) != 0) {
        Total ^= nums[XorIndex];
      }
    }
    Result += Total;
  }


  return Result;
}
int
main (
  void
  )
{
  int  Result;
  int  Logs1[2] = {1,3};
  int  Logs2[3] = {5,1,6};
  int  Logs3[6] = {3,4,5,6,7,8};
  //
  //Example 1:
  //
  //Input: nums = [1,3]
  //Output: 6
  //Explanation: The 4 subsets of [1,3] are:
  //- The empty subset has an XOR total of 0.
  //- [1] has an XOR total of 1.
  //- [3] has an XOR total of 3.
  //- [1,3] has an XOR total of 1 XOR 3 = 2.
  //0 + 1 + 3 + 2 = 6
  //Example 2:
  //
  //Input: nums = [5,1,6]
  //Output: 28
  //Explanation: The 8 subsets of [5,1,6] are:
  //- The empty subset has an XOR total of 0.
  //- [5] has an XOR total of 5.
  //- [1] has an XOR total of 1.
  //- [6] has an XOR total of 6.
  //- [5,1] has an XOR total of 5 XOR 1 = 4.
  //- [5,6] has an XOR total of 5 XOR 6 = 3.
  //- [1,6] has an XOR total of 1 XOR 6 = 7.
  //- [5,1,6] has an XOR total of 5 XOR 1 XOR 6 = 2.
  //0 + 5 + 1 + 6 + 4 + 3 + 7 + 2 = 28
  //Example 3:
  //
  //Input: nums = [3,4,5,6,7,8]
  //Output: 480
  //Explanation: The sum of all XOR totals for every subset is 480.
  //


  printf ("\n\n");

  Result = subsetXORSum (Logs1, sizeof (Logs1) / sizeof (int));
  if (Result == 6) {
    printf ("The subsetXORSum is %d and result is passed.\n", Result);
  } else {
    printf ("The subsetXORSum is 6 but it shows %d, the result is failed.\n", Result);
  }

  Result = subsetXORSum (Logs2, sizeof (Logs2) / sizeof (int));
  if (Result == 28) {
    printf ("The subsetXORSum is %d and result is passed.\n", Result);
  } else {
    printf ("The subsetXORSum is 28 but it shows %d, the result is failed.\n", Result);
  }

  Result = subsetXORSum (Logs3, sizeof (Logs3) / sizeof (int));
  if (Result == 480) {
    printf ("The subsetXORSum is %d and result is passed.\n", Result);
  } else {
    printf ("The subsetXORSum is 480 but it shows %d, the result is failed.\n", Result);
  }



}