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
#if 0
//
//Given an array nums of n integers and an integer k, determine whether there exist two adjacent subarrays of
//length k such that both subarrays are strictly increasing. Specifically, check if there are two subarrays starting
//at indices a and b (a < b), where:
//
//Both subarrays nums[a..a + k - 1] and nums[b..b + k - 1] are strictly increasing.
//The subarrays must be adjacent, meaning b = a + k.
//Return true if it is possible to find two such subarrays, and false otherwise.
//
// Constraints:
//
// 2 <= nums.length <= 100
// 1 < 2 * k <= nums.length
// -1000 <= nums[i] <= 1000
//
//
// Runtime 4    ms  Beats  100.00%
// Memory  9.11  MB  Beats  50.00%
//
bool hasIncreasingSubarrays(int* nums, int numsSize, int k) {
  int  C;
  int  Last;
  bool Found;
  int  Offset;

  Last = numsSize - 2 * k;
  C    = 0;

  for (int C = 0; C <= Last; C++) {
    Found = true;
    for (int i = 0; i < 2; i++) {
      int j = C + i * k;
      for (Offset = j + 1; Offset < j + k; Offset++) {
        if (nums[Offset] <= nums[Offset - 1]) {
          Found = false;
          break;
        }
      }
      if (!Found) {
        break;
      }
    }
    if (Found) {
      return true;
    }
  }
  return false;

}
#endif
#if 0
//
//Given an array nums of n integers and an integer k, determine whether there exist two adjacent subarrays of
//length k such that both subarrays are strictly increasing. Specifically, check if there are two subarrays starting
//at indices a and b (a < b), where:
//
//Both subarrays nums[a..a + k - 1] and nums[b..b + k - 1] are strictly increasing.
//The subarrays must be adjacent, meaning b = a + k.
//Return true if it is possible to find two such subarrays, and false otherwise.
//
// Constraints:
//
// 2 <= nums.length <= 100
// 1 < 2 * k <= nums.length
// -1000 <= nums[i] <= 1000
//
// Runtime  4    ms  Beats  100.00%
// Memory  9.08  MB  Beats  50.00%
//
bool hasIncreasingSubarrays(int* nums, int numsSize, int k) {
  int  Up1;
  int  Up2;
  bool In2;

  if (k == 1 && numsSize >= 2) {
    return true;
  }

  Up1 = 1;
  In2 = false;
  for (int i = 1; i < numsSize; i++) {
    if (nums[i] > nums[i - 1]) {
      if (In2) {
        Up2++;
        if (Up2 >= k) {
          return true;
        }
      } else {
        Up1++;
        if (Up1 >= 2 * k) {
          return true;
        }
      }
    } else {
      if (In2) {
        In2 = false;
        Up1 = 1;
      } else if (Up1 >= k) {
        In2 = true;
        Up2 = 1;
      } else {
        Up1 = 1;
      }
    }
  }
  return false;
}
#endif
//
//Given an array nums of n integers and an integer k, determine whether there exist two adjacent subarrays of
//length k such that both subarrays are strictly increasing. Specifically, check if there are two subarrays starting
//at indices a and b (a < b), where:
//
//Both subarrays nums[a..a + k - 1] and nums[b..b + k - 1] are strictly increasing.
//The subarrays must be adjacent, meaning b = a + k.
//Return true if it is possible to find two such subarrays, and false otherwise.
//
// Constraints:
//
// 2 <= nums.length <= 100
// 1 < 2 * k <= nums.length
// -1000 <= nums[i] <= 1000
//
// Runtime  3    ms  Beats  100.00%
// Memory   9.10 MB  Beats  40.00%
//
bool hasIncreasingSubarrays(int* nums, int numsSize, int k) {
  int  Inc;
  int  PreInc;

  //
  // 1. Simplify the logic to only use two local variables Inc and PreInc to do this.
  // 2. Common code to needn't check "if (k == 1 && numsSize >= 2) {" special case by moving
  //    check code out of "if (nums[i] > nums[i - 1]) {" condition.
  //
  Inc    = 1;
  PreInc = 0;
  for (int i = 1; i < numsSize; i++) {
    if (nums[i] > nums[i - 1]) {
      Inc++;
    } else {
      PreInc = Inc;
      Inc    = 1;
    }
    if (Inc >= 2 * k || (Inc >= k && PreInc >= k)) {
      return true;
    }
  }
  return false;
}

int
main (
  void
  )
{
  bool   Result;
  int    nums1[] = {2,5,7,8,9,2,3,4,3,1};
  int    nums2[] = {1,2,3,4,4,4,4,5,6,7};
  int    nums3[] = {19, 5};
  int    nums4[] = {6,13,-17,-20,2};
  //
  // Example 1:
  //
  // Input: nums = [2,5,7,8,9,2,3,4,3,1], k = 3
  //
  // Output: true
  //
  // Explanation:
  //
  // The subarray starting at index 2 is [7, 8, 9], which is strictly increasing.
  // The subarray starting at index 5 is [2, 3, 4], which is also strictly increasing.
  // These two subarrays are adjacent, so the result is true.
  // Example 2:
  //
  // Input: nums = [1,2,3,4,4,4,4,5,6,7], k = 5
  //
  // Output: false
  //
  printf ("\n\n");
  Result = hasIncreasingSubarrays (nums1, sizeof (nums1) / sizeof (int), 3);
  if (Result) {
    printf ("The test reuslt is passed and the result is true\n");

  } else {
    printf ("The test reuslt is failed. The expected result is true but the result is false\n");
  }

  Result = hasIncreasingSubarrays (nums2, sizeof (nums2) / sizeof (int), 5);
  if (!Result) {
    printf ("The test reuslt is passed and the result is false\n");

  } else {
    printf ("The test reuslt is failed. The expected result is false but the result is true\n");
  }

  Result = hasIncreasingSubarrays (nums3, sizeof (nums3) / sizeof (int), 1);
  if (Result) {
    printf ("The test reuslt is passed and the result is true\n");
  } else {
    printf ("The test reuslt is failed. The expected result is true but the result is false\n");
  }

  Result = hasIncreasingSubarrays (nums4, sizeof (nums4) / sizeof (int), 2);
  if (!Result) {
    printf ("The test reuslt is passed and the result is false\n");
  } else {
    printf ("The test reuslt is failed. The expected result is false but the result is true\n");
  }
  return 0;
}