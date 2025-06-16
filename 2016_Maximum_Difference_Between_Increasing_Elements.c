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




typedef struct {
  int Diff;
  int Start;
  int End;
} DIFF;


void
PrintArray2 (DIFF *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  Diff=%d, Start=%d, End=%d\n", matrix[Row].Diff, matrix[Row].Start, matrix[Row].End);
  }
  printf ("\n");
}

int cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}

//
// Given a 0-indexed integer array nums of size n, find the maximum difference between nums[i] and nums[j] (i.e., nums[j] - nums[i]),
// such that 0 <= i < j < n and nums[i] < nums[j].
//
// Return the maximum difference. If no such i and j exists, return -1.
//
// Constraints:
//
// n == nums.length
// 2 <= n <= 1000
// 1 <= nums[i] <= 10^9
//
// Runtime   0    ms   Beats  100.00%
// Memory    8.12 MB   Beats  80.72%
//
int maximumDifference(int* nums, int numsSize) {
  int  Min;
  int  MaxDiff;
  int  Diff;
  int  Index;

  Min = nums[0];
  MaxDiff = -1;
  for (Index = 1; Index < numsSize; Index++) {
    if (nums[Index] < Min) {
      Min = nums[Index];
    } else if (nums[Index] > Min){
      Diff = nums[Index] - Min;
      if (Diff > MaxDiff) {
        MaxDiff = Diff;
      }
    }
  }
  return MaxDiff;
}


int
main (
  void
  )
{
  int  nums1[] = {7,1,5,4};
  int  nums2[] = {9,4,3,2};
  int  nums3[] = {1,5,2,10};
  int  nums4[] = {999,997,980,976,948,940,938,928,924,917,907,907,881,878,864,862,859,857,848,840,824,824,824,805,802,798,788,777,775,766,755,748,735,732,727,705,700,697,693,679,676,644,634,624,599,596,588,583,562,558,553,539,537,536,509,491,485,483,454,449,438,425,403,368,345,327,287,285,270,263,255,248,235,234,224,221,201,189,187,183,179,168,155,153,150,144,107,102,102,87,80,57,55,49,48,45,26,26,23,15};
  int  Result;
  //
  // Example 1:
  //
  // Input: nums = [7,1,5,4]
  // Output: 4
  // Explanation:
  // The maximum difference occurs with i = 1 and j = 2, nums[j] - nums[i] = 5 - 1 = 4.
  // Note that with i = 1 and j = 0, the difference nums[j] - nums[i] = 7 - 1 = 6, but i > j, so it is not valid.
  // Example 2:
  //
  // Input: nums = [9,4,3,2]
  // Output: -1
  // Explanation:
  // There is no i and j such that i < j and nums[i] < nums[j].
  // Example 3:
  //
  // Input: nums = [1,5,2,10]
  // Output: 9
  // Explanation:
  // The maximum difference occurs with i = 0 and j = 3, nums[j] - nums[i] = 10 - 1 = 9.
  //
  printf ("\n\n");

  Result = maximumDifference (nums1, sizeof(nums1) / sizeof(int));
  if (Result == 4) {
    printf ("The test result is passed and the maximumDifference () is %d\n", Result);
  } else {
    printf ("The test result is failed. the expected result of maximumDifference () is %d but the result is %d\n",4, Result);
  }

  Result = maximumDifference (nums2, sizeof(nums2) / sizeof(int));
  if (Result == -1) {
    printf ("The test result is passed and the maximumDifference () is %d\n", Result);
  } else {
    printf ("The test result is failed. the expected result of maximumDifference () is %d but the result is %d\n", -1, Result);
  }

  Result = maximumDifference (nums3, sizeof(nums3) / sizeof(int));
  if (Result == 9) {
    printf ("The test result is passed and the maximumDifference () is %d\n", Result);
  } else {
    printf ("The test result is failed. the expected result of maximumDifference () is %d but the result is %d\n", 9, Result);
  }

  Result = maximumDifference (nums4, sizeof(nums4) / sizeof(int));
  if (Result == -1) {
    printf ("The test result is passed and the maximumDifference () is %d\n", Result);
  } else {
    printf ("The test result is failed. the expected result of maximumDifference () is %d but the result is %d\n", -1, Result);
  }
  return 0;
}