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

//
// You are given an integer array nums and two integers k and numOperations.
//
// You must perform an operation numOperations times on nums, where in each operation you:
//
// Select an index i that was not selected in any previous operations.
// Add an integer in the range [-k, k] to nums[i].
// Return the maximum possible frequency of any element in nums after performing the operations.
//
// 1 <= nums.length <= 10^5
// 1 <= nums[i] <= 10^5
// 0 <= k <= 10^5
// 0 <= numOperations <= nums.length
//
int maxFrequency(int* nums, int numsSize, int k, int numOperations) {
  int  Min;
  int  Max;
  int  Size;
  int  *Record;
  int  Cnt;
  int  Res;
  int  Current;

  //
  // Using sliding window to resolve this problem.
  // 1. Calculate the min and max value to allocate memory for bucket. the size should be Max + 2 + 2 * k.
  //    Allocte more memory simplify the logic to needn't check boundary.
  // 2. Initialize the value number in the Record table.
  // 3. Preparing data for sliding window.
  //    (1) Calculate the total Cnt at the first point.
  //    (2) Calculate the maximum possible frequency at every point.
  //        The Count of this value + MIN (Except for this value, the value count in this bounary, numOperations).
  //    (3) Sub left item and add right item in every loop.
  //

  Min = nums[0];
  Max = nums[0];
  for (int i = 1; i < numsSize; i++) {
    if (Min > nums[i]) {
      Min = nums[i];
    }
    if (Max < nums[i]) {
      Max = nums[i];
    }
  }
  Size = Max + 2 + 2 * k;
  Record = calloc (Size , sizeof (int));

  for (int i = 0; i < numsSize; i++) {
    Record[nums[i] + k]++;
  }
  Cnt = 0;
  for (int i = Min + k; i <= Min + 2 * k; i++) {
    Cnt += Record[i];
  }
  Res = 0;
  for (int i = Min + k; i <= Max + k; i++) {
    Current = Record[i] + MIN (Cnt - Record[i], numOperations);
    if (Res < Current) {
      Res = Current;
    }
    Cnt -= Record[i - k];
    Cnt += Record[i + k + 1];
  }

  free (Record);
  return Res;

}


int
main (
  void
  )
{
  int    Result;
  int    nums1[] = {1,4,5};
  int    nums2[] = {5,11,20,20};

  //
  // Example 1:
  //
  // Input: nums = [1,4,5], k = 1, numOperations = 2
  //
  // Output: 2
  //
  // Explanation:
  //
  // We can achieve a maximum frequency of two by:
  //
  // Adding 0 to nums[1]. nums becomes [1, 4, 5].
  // Adding -1 to nums[2]. nums becomes [1, 4, 4].
  // Example 2:
  //
  // Input: nums = [5,11,20,20], k = 5, numOperations = 1
  //
  // Output: 2
  //
  // Explanation:
  //
  // We can achieve a maximum frequency of two by:
  //
  // Adding 0 to nums[1].
  //
  printf ("\n\n");
  Result = maxFrequency (nums1, sizeof (nums1) / sizeof (int), 1, 2);
  if (Result == 2) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 2, Result);
  }
  Result = maxFrequency (nums2, sizeof (nums2) / sizeof (int), 5, 1);
  if (Result == 2) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 2, Result);
  }


  return 0;
}