#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

int cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}
//
// Given a set of distinct positive integers nums, return the largest subset answer such that every
// pair (answer[i], answer[j]) of elements in this subset satisfies:
//
// answer[i] % answer[j] == 0, or
// answer[j] % answer[i] == 0
// If there are multiple solutions, return any of them.
//
// Constraints:
//
// 1 <= nums.length <= 1000
// 1 <= nums[i] <= 2 * 10^9
// All the integers in nums are unique.
//
int* largestDivisibleSubset(int* nums, int numsSize, int* returnSize){
  int  *Dp;
  int  *Record;
  int  Start;
  int  End;
  int  MaxValue;
  int  MaxValueIndex;
  int  Index;
  int  *ReturnBuffer;


  qsort (nums, numsSize, sizeof (int), cmp);
  Dp           = calloc (numsSize, sizeof (int));
  Record       = calloc (numsSize, sizeof (int));
  ReturnBuffer = calloc (numsSize, sizeof (int));

  MaxValue        = 0;
  MaxValueIndex   = 0;
  for (Start = numsSize - 1; Start >= 0; Start--) {
    for (End = Start; End < numsSize; End++) {
      if (nums[End] % nums[Start] != 0 || Dp[Start] >= Dp[End] + 1) {
        continue;
      }
      Dp[Start] = Dp[End] + 1;
      Record[Start] = End;
      if (MaxValue >= Dp[Start]) {
        continue;
      }
      MaxValue      = Dp[Start];
      MaxValueIndex = Start;
    }
  }

  for (Index = 0; Index < MaxValue; Index++) {
    ReturnBuffer[Index] = nums[MaxValueIndex];
    MaxValueIndex = Record[MaxValueIndex];
  }

  *returnSize = MaxValue;
  return ReturnBuffer;
}

void
main (
  void
  )
{
  int  Nums1[3] = {1, 2, 3};
  int  Nums2[4] = {1,2,4,8};
  int  ExpectedResult[4];
  int  ReturnSize;
  int  *ReturnBuffer;

  //
  //Example 1:
  //
  //Input: nums = [1,2,3]
  //Output: [1,2]
  //Explanation: [1,3] is also accepted.
  //Example 2:
  //
  //Input: nums = [1,2,4,8]
  //Output: [1,2,4,8]
  //

  ReturnBuffer = largestDivisibleSubset (Nums1, 3, &ReturnSize);
  ExpectedResult[0] = 1;
  ExpectedResult[1] = 2;
  if (ReturnSize == 2 &&  ReturnBuffer[0] == 1 && ReturnBuffer[1] == 2) {
    printf ("The Test reuslt is passed and the array is :");
    PrintArray (ReturnBuffer, ReturnSize);
  } else {
    printf ("The Test reuslt is failed and the array is :");
    PrintArray (ReturnBuffer, ReturnSize);
    printf ("The expeced result is :");
    PrintArray (ExpectedResult, 2);
  }
  ExpectedResult[0] = 1;
  ExpectedResult[1] = 2;
  ExpectedResult[2] = 4;
  ExpectedResult[3] = 8;
  ReturnBuffer = largestDivisibleSubset (Nums2, 4, &ReturnSize);
  if (ReturnSize == 4 &&  memcmp (ExpectedResult, ReturnBuffer, sizeof (int) * 4) == 0) {
    printf ("The Test reuslt is passed and the array is :");
    PrintArray (ReturnBuffer, ReturnSize);
  } else {
    printf ("The Test reuslt is failed and the array is :");
    PrintArray (ReturnBuffer, ReturnSize);
    printf ("The expeced result is :");
    PrintArray (ExpectedResult, 4);
  }

}



