#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>


//
// My original idea:
// Using binary search to find the target value first and then use the location exntend to left and
// right (can use binary search or exhaustive method )to find the first value isn't same with target.
// Finally, we find the start and end.
//
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
//int* searchRange(int* nums, int numsSize, int target, int* returnSize){
//  int   *ReturnBuffer;
//  int   Left;
//  int   Right;
//  int   LeftRight;
//  int   RightLeft;
//  int   Mid;
//  int   RightMid;
//  int   LeftMid;
//
//  *returnSize = 2;
//  ReturnBuffer = (int *)malloc (2 * sizeof (int));
//  ReturnBuffer[0] = -1;
//  ReturnBuffer[1] = -1;
//
//  Left = 0;
//  Right = numsSize - 1;
//  while (Right >= Left) {
//    //
//    // TODO: using binary search to find first different is compilcated so I don't
//    //       think this is good method. can check it again if have time.
//    //
////    Mid = (Right + Left) / 2;
////    if (nums[Mid] == target) {
////      ReturnBuffer[0] = Mid;
////      ReturnBuffer[1] = Mid;
////      RightLeft = Mid + 1;
////      while (Right >= RightLeft) {
////        RightMid = (RightLeft + Right) / 2;
////        if (nums[RightMid] == target) {
////          RightLeft = RightMid + 1;
////          if (RightLeft <= Right && nums[RightLeft] != target) {
////            ReturnBuffer[1] = RightLeft - 1;
////            break;
////          }
////        } else {
////          Right = RightMid - 1;
////          if (Right >= RightLeft && nums[Right] == target ) {
////            ReturnBuffer[1] = Right;
////            break;
////          }
////        }
////      }
////      LeftRight = Mid - 1;
////      while (Left <=  LeftRight) {
////        LeftMid = (Left + LeftRight) / 2;
////        if (nums[LeftMid] == target) {
////          LeftRight = LeftMid - 1;
////          if (nums[LeftRight] != target) {
////            ReturnBuffer[0] = LeftRight + 1;
////            break;
////          }
////        } else {
////          Left = LeftMid + 1;
////          if (nums[Left] == target) {
////            ReturnBuffer[0] = Left;
////            break;
////          }
////        }
////      }
////      break;
////    }
//    Mid = (Right + Left) / 2;
//    if (nums[Mid] == target) {
//      Left = Mid;
//      while (Left >= 0 && nums[Left] == target) {
//        Left--;
//      }
//      ReturnBuffer[0] = Left + 1;
//      Right = Mid;
//      while (Right <= numsSize - 1 && nums[Right] == target) {
//        Right++;
//      }
//      ReturnBuffer[1] = Right - 1;
//      break;
//    }
//    if (nums[Mid] < target) {
//      Left = Mid + 1;
//    } else {
//      Right = Mid - 1;
//    }
//  }
//  return ReturnBuffer;
//}


int FindFirstIndex(int *nums, int target, int numsSize){
  int Start;
  int Left;
  int Right;
  int Mid;

  Start = -1;
  Left = 0;
  Right = numsSize - 1;

  while(Left <= Right) {
    Mid = (Left + Right) / 2;
    if(nums[Mid] < target) {
      Left = Mid + 1;
    } else {
      Right = Mid - 1;
    }
    if(nums[Mid] == target) {
      Start = Mid;
    }
  }
  return Start;
}

int FindLastIndex(int *nums, int target, int numsSize){
  int End;
  int Left;
  int Right;
  int Mid;

  End = -1;
  Left = 0;
  Right = numsSize - 1;

  while(Left <= Right){
    Mid = (Left + Right) / 2;
    if(nums[Mid] <= target) {
      Left = Mid + 1;
    } else {
      Right = Mid - 1;
    }
    if(nums[Mid] == target) {
      End = Mid;
    }
  }

  return End;
}

#if 0
// Solution from Leetcode:
// Using two binary search to find first Index and last index and then range is what
// we want. I like this solution.
//
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* searchRange(int* nums, int numsSize, int target, int* returnSize){

  int *ReturnBuffer;

  ReturnBuffer = (int *)malloc(sizeof(int) * 2);
  *returnSize = 2;

  ReturnBuffer[0] = FindFirstIndex (nums, target, numsSize);
  ReturnBuffer[1] = FindLastIndex (nums, target, numsSize);
#endif
//
// Given an array of integers nums sorted in non-decreasing order, find the starting and ending position of a given target value.
// If target is not found in the array, return [-1, -1].
// You must write an algorithm with O(log n) runtime complexity.
// Do some improvement in original solution.
// 1. The pre-condition of the array is non-decreasing order so we can find last index in right part.
// 2. If cannot find first index, it also cannot fidn last inexe
// Runtime
// Details
// 10ms
// Beats 6.48%of users with C
// Memory
// Details
// 8.34MB
// Beats 15.48%of users with C
//
// Performanc is worse than original solution. don't know why?
//
// Original Solution:
//
// Runtime
// 4 ms
// Beats
// 88.21%
// Memory
// 8.1 MB
// Beats
// 36.85%
//

int* searchRange(int* nums, int numsSize, int target, int* returnSize){

  int *ReturnBuffer;

  ReturnBuffer = (int *)malloc(sizeof(int) * 2);
  *returnSize = 2;

  ReturnBuffer[0] = FindFirstIndex (nums, target, numsSize);
  if (ReturnBuffer[0] == -1) {
    ReturnBuffer[1] = -1;
  } else {
    ReturnBuffer[1] = FindLastIndex (nums + ReturnBuffer[0], target, numsSize - ReturnBuffer[0]) + ReturnBuffer[0];
  }
  return ReturnBuffer;
}

void
main (
  void
  )
{
  int nums[] = {5,7,7,8,8,10};
  int nums2[] = {1};
  int ReturnSize;
  int *ReturnBuffer;


  ReturnBuffer = searchRange (nums, sizeof (nums) / sizeof (int), 8, &ReturnSize);

  printf ("The start Index is %d and end index is %d\n", ReturnBuffer[0], ReturnBuffer[1]);
  ReturnBuffer = searchRange (nums, sizeof (nums) / sizeof (int), 6, &ReturnSize);
  printf ("The start Index is %d and end index is %d\n", ReturnBuffer[0], ReturnBuffer[1]);

  ReturnBuffer = searchRange (nums2, sizeof (nums2) / sizeof (int), 1, &ReturnSize);

  printf ("The start Index is %d and end index is %d\n", ReturnBuffer[0], ReturnBuffer[1]);
}