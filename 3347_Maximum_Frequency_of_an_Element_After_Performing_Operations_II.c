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


typedef struct {
  long long    Value;
  int          Cnt;
} DATA;


int cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}


//
// You are given an integer array nums and two integers k and numOperations.
//
// You must perform an operation numOperations times on nums, where in each operation you:
//
// Select an index i that was not selected in any previous operations.
// Add an integer in the range [-k, k] to nums[i].
// Return the maximum possible frequency of any element in nums after performing the operations.
//
//
// 1 <= nums.length <= 10^5
// 1 <= nums[i] <= 10^9
// 0 <= k <= 10^9
// 0 <= numOperations <= nums.length
//
// Runtime  55    ms  Beats  100.00%
// Memory   27.81 MB  Beats  100.00%
//
int maxFrequency(int* nums, int numsSize, int k, int numOperations) {
  int   Size;
  DATA   *Record;
  int   Items;
  int   Cnt;
  int   Cnt2;
  int   Res;
  int   Current;
  int   Left;
  int   Right;

  qsort(nums, numsSize, sizeof(int), cmp);
  Record = malloc (numsSize * sizeof (DATA));

  //
  // Create record table to store the Value/Cnt mapping table.
  //
  Items = 1;
  Record[0].Value = nums[0];
  Record[0].Cnt   = 1;
  for (int i = 1; i < numsSize; i++) {
    if (Record[Items - 1].Value == nums[i]) {
      Record[Items - 1].Cnt++;
    } else {
      Record[Items].Value = nums[i];
      Record[Items].Cnt   = 1;
      Items++;
    }
  }
  //
  // Two cases:
  // 1. The maximum possible frequency if the selected item in the array.
  // 2. The maximum possible frequency if the selected item isn't in the array
  //

  //
  // Check case 1 first
  //
  Cnt = 0;
  for (Right = 0; Right < Items && Record[Right].Value <= Record[0].Value + k; Right++) {
    Cnt += Record[Right].Cnt;
  }
  Left  = 0;
  Res   = 0;
  Current = Record[0].Cnt + MIN (Cnt - Record[0].Cnt, numOperations);
  if (Res < Current) {
    Res = Current;
  }
  for (int i = 1; i < Items; i++) {
    while (Left < i && Record[i].Value > Record[Left].Value + k) {
      Cnt -= Record[Left].Cnt;
      Left++;
    }
    while (Right < Items && Record[Right].Value <= Record[i].Value + k) {
      Cnt += Record[Right].Cnt;
      Right++;
    }
    Current = Record[i].Cnt + MIN (Cnt - Record[i].Cnt, numOperations);
    if (Res < Current) {
      Res = Current;
    }
  }
  //
  // Check Case 2:
  //
  Left = 0;
  Cnt = Record[0].Cnt;
  for (Right = 1; Right < Items; Right++) {
    while (Left <= Right && Record[Right].Value > Record[Left].Value + 2 * k) {
      Cnt -= Record[Left].Cnt;
      Left++;
    }
    Cnt += Record[Right].Cnt;
    Current = MIN (Cnt, numOperations);
    if (Res < Current) {
      Res = Current;
    }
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
  int    nums3[] = {2};
  int    nums4[] = {5, 64};
  int    nums5[] = {93, 45};
  int    nums6[] = {76,25,98};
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
  Result = maxFrequency (nums3, sizeof (nums3) / sizeof (int), 5, 0);
  if (Result == 1) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 1, Result);
  }

  Result = maxFrequency (nums4, sizeof (nums4) / sizeof (int), 42, 2);
  if (Result == 2) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 2, Result);
  }

  Result = maxFrequency (nums5, sizeof (nums5) / sizeof (int), 1, 2);
  if (Result == 1) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 1, Result);
  }

  Result = maxFrequency (nums6, sizeof (nums6) / sizeof (int), 34, 3);
  if (Result == 2) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 2, Result);
  }

  return 0;
}