#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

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
// Binary search to find last item (if have multiple items with same value)
//
int FindLastIndex (int *nums, int target, int numsSize){
  int End;
  int Left;
  int Right;
  int Mid;

  End = -1;
  Left = 0;
  Right = numsSize - 1;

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


void
main (
  void
  )
{
  int  Nums[8] = { 1, 7, 11, 13, 13, 13, 19, 28};

  printf ("The index of value is %d\n", FindFirstIndex (Nums, 13, 8));
  printf ("The index of value is %d\n", FindFirstIndex (Nums, 19, 8));
  printf ("The index of value is %d\n", FindFirstIndex2 (Nums, 13, 8));
  printf ("The index of value is %d\n", FindFirstIndex2 (Nums, 19, 8));
  printf ("The index of value is %d\n", FindLastIndex (Nums, 13, 8));
  printf ("The index of value is %d\n", FindLastIndex (Nums, 28, 8));
}




