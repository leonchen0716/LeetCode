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
PrintStrings (char **matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %s", matrix[Row]);
  }
  printf ("\n");
}
//
// You are given an array nums consisting of positive integers.
//
// Return the total frequencies of elements in nums such that those elements all have the maximum frequency.
//
// The frequency of an element is the number of occurrences of that element in the array.
//
// Constraints:
//
// 1 <= nums.length <= 100
// 1 <= nums[i] <= 100
//
//
// Runtime  0    ms  Beats  100.00%
// Memory   9.45 MB  Beats  12.77%
//
int maxFrequencyElements(int* nums, int numsSize) {
  int Record[101] = {0};
  int Res = 0;
  int Max = 0;

  for (int i = 0; i < numsSize; i++) {
    Record[nums[i]]++;
    if (Max < Record[nums[i]]) {
      Max =  Record[nums[i]];
      Res = Max;
    } else if (Max == Record[nums[i]]) {
      Res += Max;
    }
  }
  return Res;
}


int
main (
  void
  )
{
  int    Result;
  int    nums1[] = {1,2,2,3,1,4};
  int    nums2[] = {1,2,3,4,5};
  //
  // Example 1:
  //
  // Input: nums = [1,2,2,3,1,4]
  // Output: 4
  // Explanation: The elements 1 and 2 have a frequency of 2 which is the maximum frequency in the array.
  // So the number of elements in the array with maximum frequency is 4.
  // Example 2:
  //
  // Input: nums = [1,2,3,4,5]
  // Output: 5
  // Explanation: All elements of the array have a frequency of 1 which is the maximum.
  // So the number of elements in the array with maximum frequency is 5.
  //
  printf ("\n\n");

  Result = maxFrequencyElements (nums1, sizeof (nums1) / sizeof (int));
  if (Result == 4) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but it is %d\n", 4, Result);
  }

  Result = maxFrequencyElements (nums2, sizeof (nums2) / sizeof (int));
  if (Result == 5) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but it is %d\n", 5, Result);
  }

  return 0;
}