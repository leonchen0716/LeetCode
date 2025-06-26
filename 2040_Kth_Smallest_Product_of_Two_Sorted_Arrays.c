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

long long CountProducts(int* nums1, int nums1Size, int* nums2, int nums2Size, long long Target) {
  long long Count;
  int       Index;
  int       Low;
  int       High;
  int       Mid;
  long long Products;

  Count = 0;
  for (Index = 0; Index < nums1Size; Index++) {
    if (nums1[Index] == 0) {
      if (Target >= 0) {
        Count +=  nums2Size;
        continue;
      }
    }

    //
    // Using bisect_right () to get value and the value is exactly the count which smaller or equal than target.
    //
    Low  = 0;
    High = nums2Size;
    while (Low < High) {
      Mid = Low + (High - Low) / 2;
      Products = (long long) nums1[Index] * nums2[Mid];
      if (nums1[Index] > 0) {
        if (Products <= Target) {
          Low = Mid + 1;
        } else {
          High = Mid;
        }
      } else {
        if (Products <= Target) {
          High = Mid;
        } else {
          Low = Mid + 1;
        }
      }
    }
    Count += (nums1[Index] > 0) ? Low : nums2Size - Low;
  }

  return Count;
}

//
// Given two sorted 0-indexed integer arrays nums1 and nums2 as well as an integer k, return the kth (1-based) smallest product of
// nums1[i] * nums2[j] where 0 <= i < nums1.length and 0 <= j < nums2.length.
//
//
// Constraints:
//
// 1 <= nums1.length, nums2.length <= 5 * 10^4
// -10^5 <= nums1[i], nums2[j] <= 10^5
// 1 <= k <= nums1.length * nums2.length
// nums1 and nums2 are sorted.
//
// Runtime  613   ms Beats 50.00%
// Memory   14.85 MB Beats 66.67%
//
long long kthSmallestProduct(int* nums1, int nums1Size, int* nums2, int nums2Size, long long k) {
  long long  Left;
  long long  Right;
  long long  Mid;


  Left  = -10000000000LL;
  Right =  10000000000LL;

  //
  // Refer to https://leetcode.com/problems/kth-smallest-product-of-two-sorted-arrays/solutions/6881305/beginner-freindly-java-c-python-js/?envType=daily-question&envId=2025-06-25
  //

  while (Left < Right) {
    Mid = Left + (Right - Left) / 2;
//    printf ("Mid=%lld, Left=%lld, Right=%lld\n", Mid, Left, Right);
    if (CountProducts(nums1, nums1Size, nums2, nums2Size, Mid) < k) {
      Left = Mid + 1;
    } else {
      Right = Mid;
    }
  }

  return Left;
}

int
main (
  void
  )
{
  int        nums11[] = {2,5};
  int        nums12[] = {3,4};
  int        nums21[] = {-4,-2,0,3};
  int        nums22[] = {2,4};
  int        nums31[] = {-2,-1,0,1,2};
  int        nums32[] = {-3,-1,2,4,5};
  long long  Result;
  //
  // Example 1:
  //
  // Input: nums1 = [2,5], nums2 = [3,4], k = 2
  // Output: 8
  // Explanation: The 2 smallest products are:
  // - nums1[0] * nums2[0] = 2 * 3 = 6
  // - nums1[0] * nums2[1] = 2 * 4 = 8
  // The 2nd smallest product is 8.
  // Example 2:
  //
  // Input: nums1 = [-4,-2,0,3], nums2 = [2,4], k = 6
  // Output: 0
  // Explanation: The 6 smallest products are:
  // - nums1[0] * nums2[1] = (-4) * 4 = -16
  // - nums1[0] * nums2[0] = (-4) * 2 = -8
  // - nums1[1] * nums2[1] = (-2) * 4 = -8
  // - nums1[1] * nums2[0] = (-2) * 2 = -4
  // - nums1[2] * nums2[0] = 0 * 2 = 0
  // - nums1[2] * nums2[1] = 0 * 4 = 0
  // The 6th smallest product is 0.
  // Example 3:
  //
  // Input: nums1 = [-2,-1,0,1,2], nums2 = [-3,-1,2,4,5], k = 3
  // Output: -6
  // Explanation: The 3 smallest products are:
  // - nums1[0] * nums2[4] = (-2) * 5 = -10
  // - nums1[0] * nums2[3] = (-2) * 4 = -8
  // - nums1[4] * nums2[0] = 2 * (-3) = -6
  // The 3rd smallest product is -6.
  //

  printf ("\n\n");

  Result = kthSmallestProduct (nums11, sizeof(nums11) / sizeof(int), nums12, sizeof(nums12) / sizeof(int), 2);
  if (Result == 8) {
    printf ("The test result is passed and the kthSmallestProduct () is %lld\n", Result);
  } else {
    printf ("The test result is failed. the expected result of findKDistantIndices () is %lld, but it is %lld\n", 8ll, Result);
  }


//  Result = kthSmallestProduct (nums21, sizeof(nums21) / sizeof(int), nums22, sizeof(nums22) / sizeof(int), 6);
//  if (Result == 0) {
//    printf ("The test result is passed and the kthSmallestProduct () is %lld\n", Result);
//  } else {
//    printf ("The test result is failed. the expected result of findKDistantIndices () is %lld, but it is %lld\n", 0ll, Result);
//  }
//
//
//  Result = kthSmallestProduct (nums31, sizeof(nums31) / sizeof(int), nums32, sizeof(nums32) / sizeof(int), 3);
//  if (Result == -6) {
//    printf ("The test result is passed and the kthSmallestProduct () is %lld\n", Result);
//  } else {
//    printf ("The test result is failed. the expected result of findKDistantIndices () is %lld, but it is %lld\n", 0ll, Result);
//  }

  return 0;
}