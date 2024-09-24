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
#if 0
typedef struct {
  long long   Value;
  int         Index;
} DATA;

int cmp(const void *a, const void *b)
{
  DATA  *A;
  DATA  *B;

  A = (DATA *)a;
  B = (DATA *)b;
  if (A->Value == B->Value) {
    return A->Index - B->Index;
  }
  if (B->Value > A->Value) {
    return 1;
  }
  return -1;
}

int GetMax (int* nums, int numsSize, int PreMax) {

  int   Index;
  int   Max;

  if (PreMax == 0) {
    Max = nums[0];

    for (Index = 1; Index < numsSize; Index++) {
      if (Max < nums[Index]) {
        Max = nums[Index];
      }
    }
  } else {
    Max = nums[0];

    for (Index = 1; Index < numsSize; Index++) {
      if (Max == PreMax) {
        Max  = PreMax;
        break;
      }
      if (Max < nums[Index]) {
        Max = nums[Index];
      }
    }
  }

  return Max;
}

//
// You are given an array of integers nums, there is a sliding window of size k which is
// moving from the very left of the array to the very right. You can only see the k numbers
// in the window. Each time the sliding window moves right by one position.
//
// Return the max sliding window.
//
// Input: nums = [1,3,-1,-3,5,3,6,7], k = 3
// Output: [3,3,5,5,6,7]
// Explanation:
// Window position                Max
// ---------------               -----
// [1  3  -1] -3  5  3  6  7       3
//  1 [3  -1  -3] 5  3  6  7       3
//  1  3 [-1  -3  5] 3  6  7       5
//  1  3  -1 [-3  5  3] 6  7       5
//  1  3  -1  -3 [5  3  6] 7       6
//  1  3  -1  -3  5 [3  6  7]      7
//
// Input: nums = [1], k = 1
// Output: [1]
//
// Input: nums = [1,-1], k = 1
// Output: [1,-1]
//
// Input: nums = [9,11], k = 2
// Output: [11]
//
// Input: nums = [4,-2], k = 2
// Output: [4]
//
// Runtime: 1860 ms
// Memory Usage: 88.9 MB
//
int* maxSlidingWindow(int* nums, int numsSize, int k, int* returnSize){
  int   *Ret;
  int   Max;
  int   Index;
  int   Count;

  //
  //
  // Get max value first and only reget max value again if
  // Time Limit Exceeded. Need use another method to resolve this question.
  //
  // Looks the test case, it is 100000 array and is 5000 and it is decending order.
  // try to enhance GetMax function to reduce search time. and the get accepted result.
  // Although the performance is bad. I think I can use sorted value to strcuture to get
  // max to improve performance.
  //
  if (k > numsSize) {
    *returnSize = 0;
    return NULL;
  }
  *returnSize = numsSize - k + 1;
  Ret = malloc ((numsSize - k + 1) * sizeof (int));

  if (k == 1) {
    memcpy (Ret, nums, numsSize* sizeof (int));
    return Ret;
  }
  Max = GetMax (nums, k, 0);

  Count = 0;
  Ret[Count++] = Max;
  for (Index = 1; Index < numsSize - k + 1; Index++) {
     if (nums[Index + k - 1] > Max) {
       Max = nums[Index + k - 1];
//       printf ("3. The max value is %d, Index is %d\n", Max, Index + k - 1);
     }
     if (nums[Index - 1] >= Max) {
       Max = GetMax (nums + Index, k, Max);
//       printf ("The max value is %d\n", Max);
     }
     Ret[Count++] = Max;
  }
  return Ret;


//  int   Count;
//
//  if (k > numsSize) {
//    *returnSize = 0;
//    return NULL;
//  }
//  *returnSize = numsSize - k + 1;
//  Ret = malloc ((numsSize - k + 1) * sizeof (int));
//
//  if (k == 1) {
//    memcpy (Ret, nums, numsSize* sizeof (int));
//    return Ret;
//  }
//  for (Index = 0; Index < *returnSize; Index++) {
//    Ret[Index] = -1000000;
//
//  }
//
//  SortedNums = (DATA *)malloc (numsSize * sizeof (DATA));
//  for (Index = 0; Index < numsSize; Index++) {
//    SortedNums[Index].Value = nums[Index];
//    SortedNums[Index].Index = Index;
//  }
//  //
//  // Using qsort to make array to descending array.
//  //
//  qsort(SortedNums, numsSize, sizeof(DATA), cmp);
//
//  //
//  // From large to small value to fill the number to res.
//  // Also calculate the count to break the fill as early as possible.
//  //
}
#endif
//
// You are given an array of integers nums, there is a sliding window of size k which is
// moving from the very left of the array to the very right. You can only see the k numbers
// in the window. Each time the sliding window moves right by one position.
//
// Return the max sliding window.
//
// Input: nums = [1,3,-1,-3,5,3,6,7], k = 3
// Output: [3,3,5,5,6,7]
// Explanation:
// Window position                Max
// ---------------               -----
// [1  3  -1] -3  5  3  6  7       3
//  1 [3  -1  -3] 5  3  6  7       3
//  1  3 [-1  -3  5] 3  6  7       5
//  1  3  -1 [-3  5  3] 6  7       5
//  1  3  -1  -3 [5  3  6] 7       6
//  1  3  -1  -3  5 [3  6  7]      7
//
// Input: nums = [1], k = 1
// Output: [1]
//
// Input: nums = [1,-1], k = 1
// Output: [1,-1]
//
// Input: nums = [9,11], k = 2
// Output: [11]
//
// Input: nums = [4,-2], k = 2
// Output: [4]
//
// Runtime: 1860 ms
// Memory Usage: 88.9 MB
//
int* maxSlidingWindow(int* nums, int numsSize, int k, int* returnSize){
  int  Front;
  int  Back;
  int  Index;
  int  *Result;
  int  *Deque;

  //
  // Scan array from start to end and store the possible max value in deque.
  // 1. If front is smaller than back and the index of front item is smaller than or equal (Index - k), remove it.
  //    Because this item isn't in slide window.
  // 2. If front is smaller than back, check the new added number is whether larger than the value
  //    in Deque[Back - 1] index. If it is larger than nums[Deque[Back - 1]], remove it and continue to do this action
  //    until it is not true.
  // 3. Put the new value to Deque[Back]
  // 4. Add nums[Deque[Front]] to result by "Result[Index - k + 1] = nums[Deque[Front]];"
  //

  Result = malloc ((numsSize - k + 1) * sizeof (int));
  Deque  = malloc (numsSize * sizeof (int));
  Front = 0;
  Back = 0;
  for (Index = 0; Index < numsSize; Index++) {
    while (Front < Back && Deque[Front] <= Index - k) {
      Front++;
    }
    while (Front < Back && nums[Deque[Back - 1]] <= nums[Index]) {
      Back--;
    }
    Deque[Back++] = Index;
    if (Index >= k - 1) {
      Result[Index - k + 1] = nums[Deque[Front]];
    }
  }
  *returnSize = numsSize - k + 1;
  free (Deque);

  return Result;

}
void
main (
  void
  )
{
  int Nums1[8] = {1,3,-1,-3,5,3,6,7};
  int Nums2[2] = {1,-1};
  int Nums3[2] = {9,11};
  int Nums4[2] = {4,-2};
  int Nums5[3] = {7,2, 4};
  int ReturnSize;
  int *ReturnBuffer;

  ReturnBuffer = maxSlidingWindow (Nums1, 8, 3, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = maxSlidingWindow (Nums2, 2, 1, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = maxSlidingWindow (Nums3, 2, 2, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = maxSlidingWindow (Nums4, 2, 2, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = maxSlidingWindow (Nums5, 3, 2, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
}



