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

bool IsSelfDivding (int Val) {
  int  OrgVal;
  int  Remaining;

  OrgVal = Val;
  while (Val != 0) {
    Remaining = Val % 10;
    if (Remaining == 0) {
      return false;
    }
    if (OrgVal % Remaining != 0) {
      return false;
    }
    Val /= 10;
  }
  return true;
}

//
// A self-dividing number is a number that is divisible by every digit it contains.
//
// For example, 128 is a self-dividing number because 128 % 1 == 0, 128 % 2 == 0, and 128 % 8 == 0.
// A self-dividing number is not allowed to contain the digit zero.
//
// Given two integers left and right, return a list of all the self-dividing numbers in the range [left, right].
//
//
int* selfDividingNumbers(int left, int right, int* returnSize){
  int   *RetBuffer;
  int   Count;
  int   Index;

  RetBuffer = malloc ((right - left + 1) * sizeof (int));
  Count = 0;
  for (Index = left; Index <= right; Index++) {
    if (IsSelfDivding (Index)) {
      RetBuffer[Count++] = Index;
    }
  }
  *returnSize = Count;

  return RetBuffer;
}
//
//Example 1:
//
//Input: left = 1, right = 22
//Output: [1,2,3,4,5,6,7,8,9,11,12,15,22]
//Example 2:
//
//Input: left = 47, right = 85
//Output: [48,55,66,77]
//
void
main (
  void
  )
{
  int *RetBuffer;
  int RetSize;

  RetBuffer = selfDividingNumbers (1, 22, &RetSize);
  PrintArray (RetBuffer, RetSize);
  RetBuffer = selfDividingNumbers (47, 85, &RetSize);
  PrintArray (RetBuffer, RetSize);
}


