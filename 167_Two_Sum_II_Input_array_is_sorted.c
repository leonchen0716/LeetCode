#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
//
// Given a 1-indexed array of integers numbers that is already sorted in non-decreasing order,
// find two numbers such that they add up to a specific target number. Let these two numbers be
// numbers[index1] and numbers[index2] where 1 <= first < second <= numbers.length.
//
// Return the indices of the two numbers, index1 and index2, as an integer array [index1, index2] of
// length 2.
//
// The tests are generated such that there is exactly one solution. You may not use the same
// element twice.
//
// Input: numbers = [2,7,11,15], target = 9
// Output: [1,2]
// Explanation: The sum of 2 and 7 is 9. Therefore index1 = 1, index2 = 2.
//
// Input: numbers = [2,3,4], target = 6
// Output: [1,3]
// Explanation: The sum of 2 and 4 is 6. Therefore index1 = 1, index2 = 3.
//
// Input: numbers = [-1,0], target = -1
// Output: [1,2]
// Explanation: The sum of 1 and 0 is -1. Therefore index1 = 1, index2 = 2.
//
// Runtime: 0 ms
// Memory Usage: 6.8 MB (malloc) or 7MB (calloc)
//
int* twoSum(int* numbers, int numbersSize, int target, int* returnSize){
  int  *ReturnBuffer;
  int  Right;
  int  Left;
  int  Total;

  *returnSize = 2;
  ReturnBuffer = (int *)malloc (2 * sizeof(int));
  Left = 0;
  Right = numbersSize - 1;
  while (Left < Right) {
    Total = numbers[Right] + numbers[Left];
    if (Total < target) {
      Left++;
    } else if (Total > target) {
      Right--;
    } else {
      ReturnBuffer[0] = Left + 1;
      ReturnBuffer[1] = Right + 1;
      break;
    }
  }
  return ReturnBuffer;
}

void
main (
  void
  )
{
  int num1 [4] = {2,7,11,15};
  int num2 [3] = {2,3,4};
  int num3 [2] = {-1, 0};
  int *ReturnBuffer;
  int ReturnSize;

  ReturnBuffer = twoSum (num1, 4, 9, &ReturnSize);
  printf ("The index1 is %d and index2 is %d\n", ReturnBuffer[0], ReturnBuffer[1]);
  ReturnBuffer = twoSum (num2, 3, 6, &ReturnSize);
  printf ("The index1 is %d and index2 is %d\n", ReturnBuffer[0], ReturnBuffer[1]);
  ReturnBuffer = twoSum (num3, 2, -1, &ReturnSize);
  printf ("The index1 is %d and index2 is %d\n", ReturnBuffer[0], ReturnBuffer[1]);
}
