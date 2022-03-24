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
// Given two integers n and k, construct a list answer that contains
// n different positive integers ranging from 1 to n and obeys the
// following requirement:
//
// Suppose this list is answer = [a1, a2, a3, ... , an], then the list
// [|a1 - a2|, |a2 - a3|, |a3 - a4|, ... , |an-1 - an|] has exactly k
// distinct integers.
// Return the list answer. If there multiple valid answers, return any of them.
//
// Runtime: 35 ms
// Memory Usage: 9.2 MB
//
int* constructArray(int n, int k, int* returnSize){
  int  *RetBuffer;
  int  Index;
  bool Flag;
  int  Right;
  int  Left;
  int  RemainValue;

  *returnSize = n;
  RetBuffer = malloc (n * sizeof (int));

  RetBuffer[0] = 1;
  Flag = true;
  Left = 2;
  Right = k + 1;
  Index = 1;
  RemainValue = k + 2;
  while (k != 0) {
    if (Flag) {
      RetBuffer[Index++] = Right--;
    } else {
      RetBuffer[Index++] = Left++;
    }
    Flag = !Flag;
    k--;
  }
  while (RemainValue <= n) {
    RetBuffer[Index++] = RemainValue++;
  }
  return RetBuffer;
}
//
// Example 1:
//
// Input: n = 3, k = 1
// Output: [1,2,3]
// Explanation: The [1,2,3] has three different positive integers ranging from 1 to 3,
// and the [1,1] has exactly 1 distinct integer: 1
// Example 2:
//
// Input: n = 3, k = 2
// Output: [1,3,2]
// Explanation: The [1,3,2] has three different positive integers ranging from 1 to 3,
// and the [2,1] has exactly 2 distinct integers: 1 and 2.
//
void
main (
  void
  )
{
  int *RetBuffer;
  int RetSize;

  RetBuffer = constructArray (3, 1, &RetSize);  // 1 distinct integers   [1, 2, 3] so [1, 1]
  PrintArray (RetBuffer, RetSize);
  RetBuffer = constructArray (3, 2, &RetSize);  // 2 distinct integers   [1, 3, 2] so [2, 1]
  PrintArray (RetBuffer, RetSize);
  RetBuffer = constructArray (9, 7, &RetSize);  // 7 distinct integers   [1, 8, 2, 7, 3, 6, 4, 5, 9] so [7, 6, 5, 4, 3, 2, 1, 4]
  PrintArray (RetBuffer, RetSize);
}
