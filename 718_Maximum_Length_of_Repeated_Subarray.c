#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <limits.h>
#include "uthash.h"
//
//
// Given two integer arrays nums1 and nums2, return the maximum length of a
// subarray that appears in both arrays.
//
// Runtime: 228 ms
// Memory Usage: 102.9 MB
//
int findLength(int* nums1, int nums1Size, int* nums2, int nums2Size){
  int  **Dp;
  int  Row;
  int  Col;
  int  Max;

  if (nums1Size == 0 || nums2Size == 0) {
    return 0;
  }
  Dp = malloc ((nums1Size + 1) * sizeof (int *));
  for (Row = 0; Row <= nums1Size; Row++) {
    Dp[Row] = calloc ((nums2Size + 1), sizeof (int));
  }

  Max = 0;
  for (Row = 1; Row <= nums1Size; Row++) {
    for (Col = 1; Col <= nums2Size; Col++) {
      if (nums1[Row - 1] == nums2[Col - 1]) {
        Dp[Row][Col] = Dp[Row - 1][Col - 1] + 1;
        if (Max < Dp[Row][Col]) {
          Max = Dp[Row][Col];
        }
      }
    }
  }
  return Max;

}
//
//Example 1:
//
//Input: nums1 = [1,2,3,2,1], nums2 = [3,2,1,4,7]
//Output: 3
//Explanation: The repeated subarray with maximum length is [3,2,1].
//Example 2:
//
//Input: nums1 = [0,0,0,0,0], nums2 = [0,0,0,0,0]
//Output: 5
//
void
main (
  void
  )
{
  int  Nums11[] = {1,2,3,2,1};
  int  Nums12[] = {3,2,1,4,7};
  int  Nums21[] = {0,0,0,0,0};
  int  Nums22[] = {0,0,0,0,0};

  printf ("findLength is %d\n", findLength (Nums11, 5, Nums12, 5));
  printf ("findLength is %d\n", findLength (Nums21, 5, Nums22, 5));
}


