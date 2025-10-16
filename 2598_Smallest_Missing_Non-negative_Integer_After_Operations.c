#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

PrintTwoDimensionalArray (int ** matrix, int matrixSize, int matrixColSize) {

  int Row;
  int Col;

  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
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
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

void
PrintlldArray (long long  *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3lld", matrix[Row]);
  }
  printf ("\n");
}

#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))

int mod(int a, int b) {
  int r = a % b;
  return (r < 0) ? r + b : r;
}

//
// You are given a 0-indexed integer array nums and an integer value.
//
// In one operation, you can add or subtract value from any element of nums.
//
// For example, if nums = [1,2,3] and value = 2, you can choose to subtract value from nums[0] to make nums = [-1,2,3].
// The MEX (minimum excluded) of an array is the smallest missing non-negative integer in it.
//
// For example, the MEX of [-1,2,3] is 0 while the MEX of [1,0,3] is 2.
// Return the maximum MEX of nums after applying the mentioned operation any number of times.
//
// Constraints:
//
// 1 <= nums.length, value <= 10^5
// -10^9 <= nums[i] <= 10^9
//
// Runtime  2     ms  Beats  80.00%
// Memory   20.26 MB  Beats  20.00%
//
int findSmallestInteger(int* nums, int numsSize, int value) {
  int  *Record;
  int  Index;
  int  Min;

  //
  // In the first skim, I think we may need sort nums. After rethink again,
  // we just need use mapping table to store the count of modulo.
  // modulo and remainder are different.
  // ex: -9 % 4 = 3 is modulo but -9 % 4 = -1 is remainder.
  //     remainder keeps the negative symbol.
  // An enhancement to return ASAP if the Min is 0.
  //
  Record = calloc (value, sizeof (int));
  for (int i = 0; i < numsSize; i++) {
    Record[mod (nums[i], value)]++;
  }

  Min   = INT_MAX;
  Index = 0;
  for (int i = 0; i < value; i++) {
    if (Min > Record[i]) {
      Min = Record[i];
      Index = i;
      if (Min == 0) {
        break;
      }
    }
  }
  free (Record);
  return Min * value + Index;

}

int
main (
  void
  )
{
  int    Result;
  int    nums1[] = {1,-10,7,13,6,8};
  int    nums2[] = {1,-10,7,13,6,8};
  //
  //Example 1:
  //
  //Input: nums = [1,-10,7,13,6,8], value = 5
  //Output: 4
  //Explanation: One can achieve this result by applying the following operations:
  //- Add value to nums[1] twice to make nums = [1,0,7,13,6,8]
  //- Subtract value from nums[2] once to make nums = [1,0,2,13,6,8]
  //- Subtract value from nums[3] twice to make nums = [1,0,2,3,6,8]
  //The MEX of nums is 4. It can be shown that 4 is the maximum MEX we can achieve.
  //Example 2:
  //
  //Input: nums = [1,-10,7,13,6,8], value = 7
  //Output: 2
  //Explanation: One can achieve this result by applying the following operation:
  //- subtract value from nums[2] once to make nums = [1,-10,0,13,6,8]
  //The MEX of nums is 2. It can be shown that 2 is the maximum MEX we can achieve.
  //
  //
  printf ("\n\n");
  Result = findSmallestInteger (nums1, sizeof (nums1) / sizeof (int), 5);
  if (Result == 4) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 4, Result);
  }

  Result = findSmallestInteger (nums2, sizeof (nums2) / sizeof (int), 7);
  if (Result == 2) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 2, Result);
  }

  return 0;
}