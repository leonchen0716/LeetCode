#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

#define SWAP(x, y) \
    int tmp = x;\
    x = y;\
    y = tmp;

void Reverse (int* nums, int numsSize) {
  int  Left;
  int  Right;

  Left  = 0;
  Right = numsSize - 1;
  while (Left < Right) {
    SWAP (nums[Left], nums[Right]);
    Left++;
    Right--;
  }
}
//
// Given an array, rotate the array to the right by k steps, where k is non-negative.
//
// Input: nums = [1,2,3,4,5,6,7], k = 3
// Output: [5,6,7,1,2,3,4]
// Explanation:
// rotate 1 steps to the right: [7,1,2,3,4,5,6]
// rotate 2 steps to the right: [6,7,1,2,3,4,5]
// rotate 3 steps to the right: [5,6,7,1,2,3,4]
//
// Input: nums = [-1,-100,3,99], k = 2
// Output: [3,99,-1,-100]
// Explanation:
// rotate 1 steps to the right: [99,-1,-100,3]
// rotate 2 steps to the right: [3,99,-1,-100]
//
// Runtime: 100 ms
// Memory Usage: 22.2 MB
//
//
// Use the three reverse algorithm to resolve this issue.
// 1. reverse first part.
// 2. reverse second part.
// 3. reverse whole part.
// Ex: 1, 2, 3, 4, 5, 6, 7 and left rotate 4 (is right rotate 3).
//
// 1. reverse first part.
//    4, 3, 2, 1, 5, 6, 7
// 2. reverse second part
//    4, 3, 2, 1, 7, 6, 5
// 3. revers the whole part.
//    5, 6, 7, 1, 2, 3, 4
//


void rotate(int* nums, int numsSize, int k){
  int  RotateCount;
  int  Index;
  int  Right;

  if (numsSize == 1) {
    return;
  }
  RotateCount = numsSize - (k % numsSize);
  if (RotateCount == numsSize) {
    return;
  }
  Reverse (nums,               RotateCount);
  Reverse (nums + RotateCount, numsSize - RotateCount);
  Reverse (nums,               numsSize);
}


int
main (
  void
  )
{

  int  prices1[7] = {1,2,3,4,5,6,7};
  int  prices2[11] = {1,2,3,4,5,6,7,8,9,10,11};

  int  prices3[6] = {1,2,3,4,5,6};

  PrintArray (prices1, sizeof(prices1)/ sizeof(int));
  rotate (prices1, 7, 3);
  PrintArray (prices1, sizeof(prices1)/ sizeof(int));

  PrintArray (prices2, sizeof(prices2)/ sizeof(int));
  rotate (prices2, 11, 4);
  PrintArray (prices2, sizeof(prices2)/ sizeof(int));

  PrintArray (prices3, sizeof(prices3)/ sizeof(int));
  rotate (prices3, 6, 4);
  PrintArray (prices3, sizeof(prices3)/ sizeof(int));
}