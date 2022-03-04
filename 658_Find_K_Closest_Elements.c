#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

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
    if(target > nums[Mid]) {
      Left = Mid + 1;
    } else {
      Right = Mid - 1;
    }
    if(nums[Mid] == target) {
      Start = Mid;
    }
  }
  if (Start != -1) {
    return Start;
  }
  if (nums[Left] - target < target - nums[Right]) {
    return Left;
  }
  return Right;
}

//
// Given a sorted integer array arr, two integers k and x, return the k closest
// integers to x in the array. The result should also be sorted in ascending order.
//
// An integer a is closer to x than an integer b if:
//
// |a - x| < |b - x|, or
// |a - x| == |b - x| and a < b
//
// Runtime: 140 ms
// Memory Usage: 15.5 MB
//
int* findClosestElements(int* arr, int arrSize, int k, int x, int* returnSize){
  int  *RetBuffer;
  int  Start;
  int  Left;
  int  Right;

  *returnSize = k;
  RetBuffer = malloc (k * sizeof (int));

  if (arrSize == k) {
    memcpy (RetBuffer, arr, k * sizeof (int));
    return RetBuffer;
  }

  if (x <= arr[0]) {
    memcpy (RetBuffer, arr, k * sizeof (int));
    return RetBuffer;
  }
  if (x >= arr[arrSize - 1]) {
    memcpy (RetBuffer, arr + (arrSize - k), k * sizeof (int));
    return RetBuffer;
  }

  Start = FindFirstIndex (arr, x, arrSize);

  Left  = Start - (Start * k) / arrSize;
  Right = Start + ((arrSize - Start) * k) / arrSize;
  if (Left <= 0) {
    Left = 0;
    Right = k + Left - 1;
  }
  if (Right >= arrSize - 1) {
    Right = arrSize - 1;
    Left = Right - k + 1;
  }
  if (Right - Left + 1 != k) {
    Right--;
  }

  if (x - arr[Left] > arr[Right] - x) {
    while (Right < arrSize - 1 && x - arr[Left] > arr[Right + 1] - x) {
      Left++;
      Right++;
    }
  } else {
    while (Left > 0 && x - arr[Left - 1] <= arr[Right] - x ) {
      Left--;
      Right--;
    }
  }
  memcpy (RetBuffer, arr + Left, k * sizeof (int));
  return RetBuffer;
}
//
//Example 1:
//
//Input: arr = [1,2,3,4,5], k = 4, x = 3
//Output: [1,2,3,4]
//Example 2:
//
//Input: arr = [1,2,3,4,5], k = 4, x = -1
//Output: [1,2,3,4]
//
void
main (
  void
  )
{
  int Nums1[] = {1,2,3,4,5};
  int Nums2[] = {1,2,3,4,5,6};
  int Nums3[] = {1,1,1,10,10,10};
  int Nums4[] = {0,0,1,2,3,3,4,7,7,8};

//[1,1,1,10,10,10]
//1
//9
  int *RetBuffer;
  int RetSize;

  RetBuffer = findClosestElements (Nums1, 5, 4, 3, &RetSize);
  PrintArray (RetBuffer, RetSize);
  RetBuffer = findClosestElements (Nums1, 5, 4, -1, &RetSize);
  PrintArray (RetBuffer, RetSize);
  RetBuffer = findClosestElements (Nums2, 6, 4, 4, &RetSize); // 2, 3, 4, 5
  PrintArray (RetBuffer, RetSize);
  RetBuffer = findClosestElements (Nums3, 6, 1, 9, &RetSize); // 10
  PrintArray (RetBuffer, RetSize);
  RetBuffer = findClosestElements (Nums4, 10, 3, 5, &RetSize); // [3,3,4]
  PrintArray (RetBuffer, RetSize);
}

