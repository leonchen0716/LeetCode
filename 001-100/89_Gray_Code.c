#include <stdio.h>
#include <stdbool.h>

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
// An n-bit gray code sequence is a sequence of 2n integers where:
//
// Every integer is in the inclusive range [0, 2n - 1],
// The first integer is 0,
// An integer appears no more than once in the sequence,
// The binary representation of every pair of adjacent integers differs by exactly one bit, and
// The binary representation of the first and last integers differs by exactly one bit.
// Given an integer n, return any valid n-bit gray code sequence.
//
// Input: n = 2
// Output: [0,1,3,2]
// Explanation:
// The binary representation of [0,1,3,2] is [00,01,11,10].
// - 00 and 01 differ by one bit
// - 01 and 11 differ by one bit
// - 11 and 10 differ by one bit
// - 10 and 00 differ by one bit
// [0,2,3,1] is also a valid gray code sequence, whose binary representation is [00,10,11,01].
// - 00 and 10 differ by one bit
// - 10 and 11 differ by one bit
// - 11 and 01 differ by one bit
// - 01 and 00 differ by one bit
//
                                  /**
 * Note: The returned array must be malloced, assume caller calls free().
 */
//
// Runtime 80ms
// Beats 98.88% of users with C
// Memory 19.37 MB
// Beats 82.02% of users with C
//
int* grayCode(int n, int* returnSize){
  int Index;
  int *ReturnBuffer;
  int CurrentCount;
  int Offset;

  ReturnBuffer = (int *)calloc (1 << n, sizeof (int));
  *returnSize = 1 << n;
  if (n == 0) {
    return ReturnBuffer;
  }
  ReturnBuffer[1] = 1;
  if (n == 1) {
    return ReturnBuffer;
  }
  CurrentCount = 2;
  for (Index = 1; Index < n; Index++) {
    for (Offset = 0; Offset < CurrentCount; Offset++) {
      ReturnBuffer[CurrentCount + Offset] = CurrentCount + ReturnBuffer[CurrentCount - Offset - 1];
    }
    CurrentCount <<= 1;
  }
  return ReturnBuffer;
}


int
main (
  void
  )
{
  int  ReturnSize;
  int  *ReturnBuffer;

  ReturnBuffer = grayCode (3, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = grayCode (2, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = grayCode (4, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
}