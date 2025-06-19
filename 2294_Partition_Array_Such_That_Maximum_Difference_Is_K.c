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

#if 0
//
// You are given an integer array nums and an integer k. You may partition nums into one or more
// subsequences such that each element in nums appears in exactly one of the subsequences.
//
// Return the minimum number of subsequences needed such that the difference between the maximum
// and minimum values in each subsequence is at most k.
//
// A subsequence is a sequence that can be derived from another sequence by deleting some or no
// elements without changing the order of the remaining elements.
//
// Constraints:
//
// 1 <= nums.length <= 10^5
// 0 <= nums[i] <= 10^5
//  0 <= k <= 10^5
//
// Runtime  74     ms  Beats  25.00%
// Memory   17.93  MB  Beats  25.00%
//
int partitionArray(int* nums, int numsSize, int k) {
  int  Index;
  int  Cnt;
  bool InSubSequence;
  int  Min;

  //
  // This algorithm is too complicated and we can improve to not use
  // extra InSubSequence.....
  //
  qsort (nums, numsSize, sizeof(int), cmp);
  Cnt           = 1;
  InSubSequence = false;
  for (Index = 0; Index < numsSize; Index++) {
    if (!InSubSequence) {
      InSubSequence = true;
      Min = nums[Index];
    } else {
      if (nums[Index] - Min > k) {
        InSubSequence = false;
        Cnt++;
        Index--;
      }
    }
  }


  return Cnt;
}
#endif
int partitionArray(int* nums, int numsSize, int k) {
  int  Index;
  int  Cnt;
  int  Min;

  qsort (nums, numsSize, sizeof(int), cmp);
  Cnt = 1;
  Min = nums[0];
  for (Index = 0; Index < numsSize; Index++) {
    if (nums[Index] - k > Min) {
      Cnt++;
      Min = nums[Index];
    }
  }


  return Cnt;
}


int
main (
  void
  )
{
  int  nums1[] = {3,6,1,2,5};
  int  nums2[] = {1,2,3};
  int  nums3[] = {2,2,4,5};
  int  nums4[] = {0};
  int  Result;
  //
  // Example 1:
  //
  // Input: nums = [3,6,1,2,5], k = 2
  // Output: 2
  // Explanation:
  // We can partition nums into the two subsequences [3,1,2] and [6,5].
  // The difference between the maximum and minimum value in the first subsequence is 3 - 1 = 2.
  // The difference between the maximum and minimum value in the second subsequence is 6 - 5 = 1.
  // Since two subsequences were created, we return 2. It can be shown that 2 is the minimum number of subsequences needed.
  // Example 2:
  //
  // Input: nums = [1,2,3], k = 1
  // Output: 2
  // Explanation:
  // We can partition nums into the two subsequences [1,2] and [3].
  // The difference between the maximum and minimum value in the first subsequence is 2 - 1 = 1.
  // The difference between the maximum and minimum value in the second subsequence is 3 - 3 = 0.
  // Since two subsequences were created, we return 2. Note that another optimal solution is to partition nums into the two subsequences [1] and [2,3].
  // Example 3:
  //
  // Input: nums = [2,2,4,5], k = 0
  // Output: 3
  // Explanation:
  // We can partition nums into the three subsequences [2,2], [4], and [5].
  // The difference between the maximum and minimum value in the first subsequences is 2 - 2 = 0.
  // The difference between the maximum and minimum value in the second subsequences is 4 - 4 = 0.
  // The difference between the maximum and minimum value in the third subsequences is 5 - 5 = 0.
  // Since three subsequences were created, we return 3. It can be shown that 3 is the minimum number of subsequences needed.
  //
  printf ("\n\n");

  Result = partitionArray (nums1, sizeof(nums1) / sizeof(int), 2);
  if (Result == 2) {
    printf ("The test result is passed and the partitionArray () is %d\n", Result);
  } else {
    printf ("The test result is failed. the expected result of partitionArray () is %d but the result is %d\n",2, Result);
  }

  Result = partitionArray (nums2, sizeof(nums2) / sizeof(int), 1);
  if (Result == 2) {
    printf ("The test result is passed and the partitionArray () is %d\n", Result);
  } else {
    printf ("The test result is failed. the expected result of partitionArray () is %d but the result is %d\n",2, Result);
  }

  Result = partitionArray (nums3, sizeof(nums3) / sizeof(int), 0);
  if (Result == 3) {
    printf ("The test result is passed and the partitionArray () is %d\n", Result);
  } else {
    printf ("The test result is failed. the expected result of partitionArray () is %d but the result is %d\n",3, Result);
  }

  Result = partitionArray (nums4, sizeof(nums4) / sizeof(int), 0);
  if (Result == 1) {
    printf ("The test result is passed and the partitionArray () is %d\n", Result);
  } else {
    printf ("The test result is failed. the expected result of partitionArray () is %d but the result is %d\n",1, Result);
  }
  return 0;
}