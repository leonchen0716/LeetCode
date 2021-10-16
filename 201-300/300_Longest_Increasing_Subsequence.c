#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
//
// Binary search version.
//
void UpdateRecord (int *Record, int RecordSize, int Target) {
  int Left;
  int Right;
  int Mid;

  Left = 0;
  Right = RecordSize - 1;
  while(Left <= Right) {
    Mid = (Left + Right) / 2;
    if(Record[Mid] < Target) {
      Left = Mid + 1;
    } else {
      Right = Mid - 1;
    }
  }
  Record [Left] = Target;
}

//
// Sequence search version.
//
void UpdateRecord (int *Record, int RecordSize, int Target) {
  int  Index;

  for (Index = 0; Index < RecordSize; Index++) {
    if (Record[Index] >= Target) {
      Record[Index] = Target;
      return;
    }
  }
}


//void UpdateRecord (int *Record, int RecordSize, int Target) {
//
//
//  for (Index = 0; Index <= RecordSize; Index2++) {
//    if (nums[Index] <= Record[Index2]) {
//      Record[Index2] = nums[Index];
//      break;
//    }
//  }
//}

//
// Given an integer array nums, return the length of the longest strictly increasing subsequence.
//
// A subsequence is a sequence that can be derived from an array by deleting some or no elements
// without changing the order of the remaining elements. For example, [3,6,2,7] is a subsequence
// of the array [0,3,1,6,2,2,7].
//
// Input: nums = [10,9,2,5,3,7,101,18]
// Output: 4
// Explanation: The longest increasing subsequence is [2,3,7,101], therefore the length is 4.
//
// Input: nums = [0,1,0,3,2,3]
// Output: 4
//
// Input: nums = [7,7,7,7,7,7,7]
// Output: 1
//
// Dp method O (n^2)
// Runtime: 152 ms
// Memory Usage: 6.5 MB
//
// Rebuild LIS method O (n ^2). sequence search
// Runtime: 15 ms
// Memory Usage: 6.2 MB
//
// Rebuild LIS method O (n log (n)). binary search
// Runtime: 4 ms
// Memory Usage: 6.2 MB
//
int lengthOfLIS(int* nums, int numsSize){
#if 0
  int  *Dp;
  int  Result;
  int  Index;
  int  Index2;

  //
  // Dp method, consider if A > B, the minimum LIS is
  // number B + 1 (consider all of the items between these
  // two items are removed). use this value to compare current
  // value of A....
  // O (n^2). performance is bad. Is it possible use a method
  // has O (n log(n)) time complexity?
  //
  //
  // allocte Dp and set every member to 1.
  // every item at least is 1 LIS (itself).
  //
  Dp = (int *)malloc (numsSize * sizeof (int));
  for (Index = 0; Index < numsSize; Index++) {
    Dp[Index] = 1;
  }
  Result = 1;
  for (Index = 0; Index < numsSize; Index++) {
    for (Index2 = 0; Index2 < Index; Index2++) {
      if (nums[Index] > nums[Index2]) {
        if (Dp[Index] < Dp[Index2] + 1) {
          Dp[Index] = Dp[Index2] + 1;
        }
      }
    }
    if (Dp[Index] > Result) {
      Result = Dp[Index];
    }
  }
  free (Dp);

  return Result;
#endif
  int  *Record;
  int  Count;
  int  Index;
//  int  Index2;

  //
  // The idea is trying to rebuild LIS.
  // put increansing item to list.
  // if the newer item isn't a increasing member, try to use it
  // to replace a item in LIS. this is because the real LIS is not always
  // from first item...
  // ex: 8, 9 ,10, 1, 2, 3, 4
  // step: 8 -> 8,9 -> 8,9,10 -> 1,9,10 -> 1,2,10, -> 1,2,3 -> 1,2,3,4
  //
  //
  // Great explanation from leetcode. add it to my code to describe this solution.
  //
///*
//
//From solution:
//
// It appears the best way to build an increasing subsequence is: for each element num,
// if num is greater than the largest element in our subsequence, then add it to the subsequence.
// Otherwise, perform a linear scan through the subsequence starting from the smallest element
// and replace the first element that is greater than or equal to num with num. This opens the
// door for elements that are greater than num but less than the element replaced to be included in the sequence.
//
// One thing to add: this algorithm does not always generate a valid subsequence of the input,
// but the length of the subsequence will always equal the length of the longest increasing subsequence.
// For example, with the input [3, 4, 5, 1], at the end we will have sub = [1, 4, 5], which isn't a subsequence,
// but the length is still correct. The length remains correct because the length only changes when a new element
// is larger than any element in the subsequence. In that case, the element is appended to the subsequence instead
// of replacing an existing element.
//
//

  Record = (int *)malloc (numsSize * sizeof (int));
  Record[0] = nums[0];
  Count = 1;
  for (Index = 1; Index < numsSize; Index++) {
    if (nums[Index] > Record[Count - 1]) {
      Record[Count++] = nums[Index];
    } else {
      UpdateRecord (Record, Count, nums[Index]);
    }
  }
  free (Record);
  return Count;
}

int
main (
  void
  )
{
  int  Nums1[8] = {10,9,2,5,3,7,101,18};
  int  Nums2[6] = {0,1,0,3,2,3};
  int  Nums3[7] = {7,7,7,7,7,7,7};
  int  Nums4[8] = {7,8,9,1,2,3,9,4};
  int  Nums5[6] = {4,10,4,3,8,9};
  int  Nums6[7] = {7,7,7,7,7,7,9};

  printf ("The longest increasing sequence is %d\n", lengthOfLIS (Nums1, 8));
  printf ("The longest increasing sequence is %d\n", lengthOfLIS (Nums2, 6));
  printf ("The longest increasing sequence is %d\n", lengthOfLIS (Nums3, 7));
  printf ("The longest increasing sequence is %d\n", lengthOfLIS (Nums4, 8));
  printf ("The longest increasing sequence is %d\n", lengthOfLIS (Nums5, 6));
}



