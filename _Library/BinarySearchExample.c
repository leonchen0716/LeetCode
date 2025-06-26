#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
//
// https://arthur-lin.medium.com/%E4%BA%8C%E5%88%86%E6%90%9C%E5%B0%8B%E6%B3%95-binary-search-%E5%AE%8C%E6%95%B4%E6%95%99%E5%AD%B8-%E5%9B%9B-bb9aebd13546
//
// For any sequence, if there is a function that can make the target and its right side all True and the left side all False after the sequence is applied
// with this function, then we can binary search the position of the target in this sequence.
//
// Some problems is impossible using greedy method to get correct answer, we could use brute force to get answer.
// However, it will get bad performance. Therefore, we can use binary serach to enhance it.
//
//
//
// Binary search to find first item (if have multiple items with same value)
//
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
    if (target == nums[Mid]) {
      Right = Mid - 1;
      Start = Mid;
    } else if(target > nums[Mid]) {
      Left = Mid + 1;
    } else {
      Right = Mid - 1;
    }
  }
  return Start;
}

//
// Binary search to find first item (if have multiple items with same value)
//
int FindFirstIndex2 (int *nums, int target, int numsSize){
  int Left;
  int Right;
  int Mid;

  //
  // this is python bi
  //

  Left = 0;
  Right = numsSize;

  while(Left < Right) {
    Mid = (Left + Right) / 2;
    if(target > nums[Mid]) {
      Left = Mid + 1;
    } else {
      Right = Mid;
    }
  }
  return Left;
}

//
// Binary search to find first item (if have multiple items with same value)
//
int FindFirstIndex3 (int *nums, int target, int numsSize){
  int Left;
  int Right;
  int Mid;

  //
  // This is from https://arthur-lin.medium.com/%E4%BA%8C%E5%88%86%E6%90%9C%E5%B0%8B%E6%B3%95-binary-search-%E5%AE%8C%E6%95%B4%E6%95%99%E5%AD%B8-%E5%9B%9B-bb9aebd13546
  // and it is Close (Left) - Close (Right) array to do binary search.
  //
  Left = 0;
  Right = numsSize - 1;

  while(Left <= Right) {
    Mid = (Left + Right) / 2;
    if(target <= nums[Mid]) {  // IsValid ()
      Right = Mid - 1;
    } else {
      Left = Mid + 1;
    }
  }
  return Left;
}

//
// Binary search to find last item (if have multiple items with same value)
//
int FindLastIndex (int *nums, int target, int numsSize){
  int End;
  int Left;
  int Right;
  int Mid;

  End = -1;
  Left = 0;
  Right = numsSize;

  while(Left <= Right){
    Mid = (Left + Right) / 2;
    if (target == nums[Mid]) {
      Left = Mid + 1;
      End  = Mid;
    } else if(target > nums[Mid]) {
      Left = Mid + 1;
    } else {
      Right = Mid - 1;
    }
  }

  return End;
}

//
// Binary search to find first item (if have multiple items with same value)
//
int FindLastIndex2 (int *nums, int target, int numsSize){
  int Left;
  int Right;
  int Mid;


  Left = 0;
  Right = numsSize;

  //
  // This is python bisect_right algorithm and it is Close (Left) - Open (Right) array to do binary search.
  //
  while(Left < Right) {
    Mid = (Left + Right) / 2;
    if(target >= nums[Mid]) {
      Left = Mid + 1;
    } else {
      Right = Mid;
    }
  }
  //
  //  The Left is such that all e in a[:Left) have e <= x, and all e in a [Left:] have e > x.
  //  Need check if the nums[Left - 1] is target.
  //
  if (Left == 0) {
    return 0;
  }
  return nums[Left - 1] == target ? Left - 1 : Left;
}

//
// Binary search to find first item (if have multiple items with same value)
//
int FindLastIndex3 (int *nums, int target, int numsSize){
  int Left;
  int Right;
  int Mid;


  Left = 0;
  Right = numsSize;

  //
  // This is python bisect_right algorithm and it is Close (Left) - Open (Right) array to do binary search.
  //
  while(Left < Right) {
    Mid = (Left + Right) / 2;
    if(target >= nums[Mid]) {
      Left = Mid + 1;
    } else {
      Right = Mid;
    }
  }
  //
  // This is from https://arthur-lin.medium.com/%E4%BA%8C%E5%88%86%E6%90%9C%E5%B0%8B%E6%B3%95-binary-search-%E5%AE%8C%E6%95%B4%E6%95%99%E5%AD%B8-%E5%9B%9B-bb9aebd13546
  // and it is Close (Left) - Close (Right) array to do binary search.
  //
  Left = 0;
  Right = numsSize - 1;

  while(Left <= Right) {
    Mid = (Left + Right) / 2;
    if(target < nums[Mid]) {  // IsValid ()
      Right = Mid - 1;
    } else {
      Left = Mid + 1;
    }
  }
  //
  //  The Left is such that all e in a[:Left) have e <= x, and all e in a [Left:] have e > x.
  //  Need check if the nums[Left - 1] is target.
  //
  if (Left == 0) {
    return 0;
  }
  return nums[Left - 1] == target ? Left - 1 : Left;
}

void
main (
  void
  )
{
  int  Nums[8] = { 1, 7, 11, 13, 13, 13, 19, 28};
  //
  // For any sequence, if there is a function that can make the target and its right side all True and
  // the left side all False after the sequence is applied with this function, then we can binary
  // search the position of the target in this sequence.
  //
  // For example:
  // Target 13 (bisect_left)
  // Index  0  1   2   3   4   5   6   7
  // Value  1  7  11  13  13  13  19  28
  // bool   0  0   0   1   1   1   1   1
  // return is Index 3 (first bool is 1. target >= 3)
  //
  // Target 13 (bisect_right)
  // Index  0  1   2   3   4   5   6   7
  // Value  1  7  11  13  13  13  19  28
  // bool   0  0   0   0   0   0   1   1
  // return is Index 6 (first bool is 1. target > 3)
  //

  //
  // Solution 1: Refer to some information and implemented by myself.
  // Solution 2: Refer to python bisect_left and bisect_right.
  // Solution 3: Refer to soluiton from https://arthur-lin.medium.com/%E4%BA%8C%E5%88%86%E6%90%9C%E5%B0%8B%E6%B3%95-binary-search-%E5%AE%8C%E6%95%B4%E6%95%99%E5%AD%B8-%E5%9B%9B-bb9aebd13546
  //
  printf ("The index of value is %d\n", FindFirstIndex (Nums, 13, 8));
  printf ("The index of value is %d\n", FindFirstIndex (Nums, 19, 8));
  printf ("The index of value is %d\n", FindFirstIndex2 (Nums, 13, 8));
  printf ("The index of value is %d\n", FindFirstIndex2 (Nums, 19, 8));
  printf ("The index of value is %d\n", FindFirstIndex3 (Nums, 13, 8));
  printf ("The index of value is %d\n", FindFirstIndex3 (Nums, 19, 8));
  printf ("The index of value is %d\n", FindLastIndex (Nums, 13, 8));
  printf ("The index of value is %d\n", FindLastIndex (Nums, 28, 8));
  printf ("The index of value is %d\n", FindLastIndex2 (Nums, 13, 8));
  printf ("The index of value is %d\n", FindLastIndex2 (Nums, 28, 8));
  printf ("The index of value is %d\n", FindLastIndex3 (Nums, 13, 8));
  printf ("The index of value is %d\n", FindLastIndex3 (Nums, 28, 8));
}




