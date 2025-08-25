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

#if 0
//
//Given a binary array nums, you should delete one element from it.
//
//Return the size of the longest non-empty subarray containing only 1's in the
//resulting array. Return 0 if there is no such subarray.
//
//Constraints:
//
//1 <= nums.length <= 10^5
//nums[i] is either 0 or 1.
//
//
// Runtime  0     ms  Beats  100.00%
// Memory   13.47 MB  Beats  60.90%
//

int longestSubarray(int* nums, int numsSize) {
  bool  AllOne;
  int   ZeroCnt;
  int   FirstCnt;
  int   SencondCnt;
  bool  InSecond;
  int   Res;
  int   Index;

  AllOne     = true;
  InSecond   = false;
  Res        = 0;
  FirstCnt   = 0;
  SencondCnt = 0;
  ZeroCnt    = 0;

  //
  // Simple to check condition if find the value is 0.
  // Do specific check if all of members are 1.
  //
  for (Index = 0; Index < numsSize; Index++) {
    if (nums[Index] == 1) {
      ZeroCnt = 0;
      if (InSecond) {
        SencondCnt++;
      } else {
        FirstCnt++;
      }
      if (Res < FirstCnt + SencondCnt) {
        Res =  FirstCnt + SencondCnt;
      }
    } else {
      AllOne = false;
      ZeroCnt++;
      if (ZeroCnt == 1) {
        if (InSecond) {
          FirstCnt   = SencondCnt;
        } else {
          InSecond = true;
        }
        SencondCnt = 0;
      } else if (ZeroCnt == 2) {
        InSecond = false;
        FirstCnt = 0;
      }
    }
  }
  if (AllOne) {
    return numsSize - 1;
  }

  return Res;
}
#endif
//
// Given a binary array nums, you should delete one element from it.
//
// Return the size of the longest non-empty subarray containing only 1's in the
// resulting array. Return 0 if there is no such subarray.
//
// Constraints:
//
// 1 <= nums.length <= 10^5
// nums[i] is either 0 or 1.
//
// Runtime  0     ms  Beats  100.00%
// Memory   13.49 MB  Beats  61.36%
//
int longestSubarray(int* nums, int numsSize) {
  int Left;
  int Right;
  int ZeroCnt;
  int Res;
  //
  // Using sliding window to resovle this problem.
  // 1. The most number of 1 in a subarray if it contains at most 1 "0" value.
  // 1. If all of the item is all 1, the size is  numsSize - 1.
  //
  ZeroCnt = 0;
  Res     = 0;
  for (Left = 0, Right = 0; Right < numsSize; Right++) {
    if (nums[Right] == 0) {
      ZeroCnt++;
    }
    while (ZeroCnt > 1) {
      if (nums[Left++] == 0) {
        ZeroCnt--;
      }
    }
    if (Res < Right - Left + 1 - ZeroCnt) {
      Res = Right - Left + 1 - ZeroCnt;
    }
  }
  if (ZeroCnt == 0) {
    return numsSize - 1;
  }

  return Res;

}

int
main (
  void
  )
{
  int  Result;
  int  nums1[] = {1,1,0,1};
  int  nums2[] = {0,1,1,1,0,1,1,0,1};
  int  nums3[] = {1,1,1};
  int  nums4[] = {1,1,0,0,1,1,1,0,1};
  int  **nums;
  int  Row;
  int  Col;
  //
  //Example 1:
  //
  //Input: nums = [1,1,0,1]
  //Output: 3
  //Explanation: After deleting the number in position 2, [1,1,1] contains 3 numbers with value of 1's.
  //Example 2:
  //
  //Input: nums = [0,1,1,1,0,1,1,0,1]
  //Output: 5
  //Explanation: After deleting the number in position 4, [0,1,1,1,1,1,0,1] longest subarray with value of 1's is [1,1,1,1,1].
  //Example 3:
  //
  //Input: nums = [1,1,1]
  //Output: 2
  //Explanation: You must delete one element.
  //
  printf ("\n\n");


  Result = longestSubarray (nums1, sizeof (nums1) / sizeof (int));
  if (Result == 3) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 3, Result);
  }


  Result = longestSubarray (nums2, sizeof (nums2) / sizeof (int));
  if (Result == 5) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 5, Result);
  }

  Result = longestSubarray (nums3, sizeof (nums3) / sizeof (int));
  if (Result == 2) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 2, Result);
  }

  Result = longestSubarray (nums4, sizeof (nums4) / sizeof (int));
  if (Result == 4) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 4, Result);
  }

  return 0;
}