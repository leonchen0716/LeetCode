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

int Gcd (int a, int b) {
 return b > 0 ? Gcd (b, a % b) : a;
}

//
//
// You are given an array of integers nums. Perform the following steps:
//
// Find any two adjacent numbers in nums that are non-coprime.
// If no such numbers are found, stop the process.
// Otherwise, delete the two numbers and replace them with their LCM (Least Common Multiple).
// Repeat this process as long as you keep finding two adjacent non-coprime numbers.
// Return the final modified array. It can be shown that replacing adjacent non-coprime numbers in any arbitrary order will lead to the same result.
//
// The test cases are generated such that the values in the final array are less than or equal to 108.
//
// Two values x and y are non-coprime if GCD(x, y) > 1 where GCD(x, y) is the Greatest Common Divisor of x and y.
//
// Constraints:
//
// 1 <= nums.length <= 10^5
// 1 <= nums[i] <= 10^5
// The test cases are generated such that the values in the final array are less than or equal to 108.
//
// Runtime  11    ms   Beats  100.00%
// Memory   54.64 MB   Beats  100.00%
//
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* replaceNonCoprimes(int* nums, int numsSize, int* returnSize) {
  int  *Result;
  int   Top;
  int   Value;
  int   Last;
  int   Current;

  Top = 0;
  Result = malloc (numsSize * sizeof (int));
  for (int i = 0; i < numsSize; i++) {
    Current = nums[i];
    while (Top != 0) {
      Last  = Result[Top - 1];
      Value = Gcd (Last, Current);
      if (Value == 1) {
        break;
      }
      Current *= Last / Value;
      Top--;
    }

    Result[Top++] = Current;
  }
  *returnSize = Top;
  return Result;
}

bool IsMatch (int *Result1, int *Result2, int Size1, int Size2) {
  if (Size1 != Size2) {
    return false;
  }
  for (int i = 0; i < Size1; i++) {
    if (Result1[i] != Result2[i]) {
      return false;
    }
  }
  return true;

}

int
main (
  void
  )
{
  int  Size;
  int  *Result;
  int  nums1[] = {6,4,3,2,7,6,2};
  int  nums2[] = {2,2,1,1,3,3,3};
  int  Result1[] = {12,7,6};
  int  Result2[] = {2,1,1,3};
  //
  // Example 1:
  //
  // Input: nums = [6,4,3,2,7,6,2]
  // Output: [12,7,6]
  // Explanation:
  // - (6, 4) are non-coprime with LCM(6, 4) = 12. Now, nums = [12,3,2,7,6,2].
  // - (12, 3) are non-coprime with LCM(12, 3) = 12. Now, nums = [12,2,7,6,2].
  // - (12, 2) are non-coprime with LCM(12, 2) = 12. Now, nums = [12,7,6,2].
  // - (6, 2) are non-coprime with LCM(6, 2) = 6. Now, nums = [12,7,6].
  // There are no more adjacent non-coprime numbers in nums.
  // Thus, the final modified array is [12,7,6].
  // Note that there are other ways to obtain the same resultant array.
  // Example 2:
  //
  // Input: nums = [2,2,1,1,3,3,3]
  // Output: [2,1,1,3]
  // Explanation:
  // - (3, 3) are non-coprime with LCM(3, 3) = 3. Now, nums = [2,2,1,1,3,3].
  // - (3, 3) are non-coprime with LCM(3, 3) = 3. Now, nums = [2,2,1,1,3].
  // - (2, 2) are non-coprime with LCM(2, 2) = 2. Now, nums = [2,1,1,3].
  // There are no more adjacent non-coprime numbers in nums.
  // Thus, the final modified array is [2,1,1,3].
  // Note that there are other ways to obtain the same resultant array.
  //
  printf ("\n\n");
  printf ("Gcd (6,4) is %d\n", Gcd (6, 4));

  Result = replaceNonCoprimes (nums1, sizeof (nums1) / sizeof (int), &Size);
  if (IsMatch (Result1, Result, sizeof (Result1) / sizeof (int), Size)) {
    printf ("The test reuslt is passed and the data is:\n");
    PrintArray (Result, Size);
  } else {
    printf ("The test reuslt is failed, The expected result is:\n");
    PrintArray (Result1, sizeof (Result1) / sizeof (int));
    printf ("But the result is:\n");
    PrintArray (Result, Size);
  }

  Result = replaceNonCoprimes (nums2, sizeof (nums2) / sizeof (int), &Size);
  if (IsMatch (Result2, Result, sizeof (Result2) / sizeof (int), Size)) {
    printf ("The test reuslt is passed and the data is:\n");
    PrintArray (Result, Size);
  } else {
    printf ("The test reuslt is failed, The expected result is:\n");
    PrintArray (Result2, sizeof (Result2) / sizeof (int));
    printf ("But the result is:\n");
    PrintArray (Result, Size);
  }

  return 0;
}