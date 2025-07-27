#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

void
PrintArray (long long  *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("Row=%d  %lld\n", Row, matrix[Row]);
  }
  printf ("\n");
}

void
PrintintArray (int  *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("Row=%d  %d\n", Row, matrix[Row]);
  }
  printf ("\n");
}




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

void PrintFolders (char** folder, int folderSize) {
  int  Index;

  for (Index = 0; Index < folderSize; Index++) {
    printf ("  %s\n", folder[Index]);
  }

}
//
// You are given a 0-indexed integer array nums. An index i is part of a hill in nums if
// the closest non-equal neighbors of i are smaller than nums[i]. Similarly, an index i
// is part of a valley in nums if the closest non-equal neighbors of i are larger than nums[i].
// Adjacent indices i and j are part of the same hill or valley if nums[i] == nums[j].
//
// Note that for an index to be part of a hill or valley, it must have a non-equal neighbor on
// both the left and right of the index.
//
// Return the number of hills and valleys in nums.
//
// Constraints:
//
// 3 <= nums.length <= 100
// 1 <= nums[i] <= 100
//
// Runtime 0    ms  Beats 100.00%
// Memory  8.22 MB  Beats 48.15%
//
int countHillValley(int* nums, int numsSize) {
  int  Cnt;
  int  Left;
  int  Right;

  Left = 0;
  Cnt  = 0;
  for (Right = 1; Right < numsSize - 1; Right++) {
    if (nums[Right] == nums[Right + 1]) {
      continue;
    }
    if ((nums[Left] > nums[Right] && nums[Right + 1] > nums[Right]) ||
        (nums[Left] < nums[Right] && nums[Right + 1] < nums[Right])) {
      Cnt++;
    }
    Left = Right;
  }

  return Cnt;
}
int
main (
  void
  )
{
  int          nums1[] = {2,4,1,1,6,5};
  int          nums2[] = {6,6,5,5,4,1};
  int          Result;
  //
  //Example 1:
  //
  //Input: nums = [2,4,1,1,6,5]
  //Output: 3
  //Explanation:
  //At index 0: There is no non-equal neighbor of 2 on the left, so index 0 is neither a hill nor a valley.
  //At index 1: The closest non-equal neighbors of 4 are 2 and 1. Since 4 > 2 and 4 > 1, index 1 is a hill.
  //At index 2: The closest non-equal neighbors of 1 are 4 and 6. Since 1 < 4 and 1 < 6, index 2 is a valley.
  //At index 3: The closest non-equal neighbors of 1 are 4 and 6. Since 1 < 4 and 1 < 6, index 3 is a valley, but note that it is part of the same valley as index 2.
  //At index 4: The closest non-equal neighbors of 6 are 1 and 5. Since 6 > 1 and 6 > 5, index 4 is a hill.
  //At index 5: There is no non-equal neighbor of 5 on the right, so index 5 is neither a hill nor a valley.
  //There are 3 hills and valleys so we return 3.
  //Example 2:
  //
  //Input: nums = [6,6,5,5,4,1]
  //Output: 0
  //Explanation:
  //At index 0: There is no non-equal neighbor of 6 on the left, so index 0 is neither a hill nor a valley.
  //At index 1: There is no non-equal neighbor of 6 on the left, so index 1 is neither a hill nor a valley.
  //At index 2: The closest non-equal neighbors of 5 are 6 and 4. Since 5 < 6 and 5 > 4, index 2 is neither a hill nor a valley.
  //At index 3: The closest non-equal neighbors of 5 are 6 and 4. Since 5 < 6 and 5 > 4, index 3 is neither a hill nor a valley.
  //At index 4: The closest non-equal neighbors of 4 are 5 and 1. Since 4 < 5 and 4 > 1, index 4 is neither a hill nor a valley.
  //At index 5: There is no non-equal neighbor of 1 on the right, so index 5 is neither a hill nor a valley.
  //There are 0 hills and valleys so we return 0.
  //

  printf ("\n\n");

  Result = countHillValley (nums1, sizeof (nums1) / sizeof (int));
  if (Result == 3) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed and the expected result is %d but the result is %d\n", 3, Result);
  }

  Result = countHillValley (nums2, sizeof (nums2) / sizeof (int));
  if (Result == 0) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed and the expected result is %d but the result is %d\n", 0, Result);
  }

}