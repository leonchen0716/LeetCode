#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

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
//Given an integer n, return an array ans of length n + 1 such that for each i (0 <= i <= n),
//ans[i] is the number of 1's in the binary representation of i.
//
// Runtime: 44 ms
// Memory Usage: 10.7 MB
//
int* countBits(int n, int* returnSize){
  int  Index;
  int  *ReturnBuffer;

  *returnSize = n + 1;
  ReturnBuffer = (int *)malloc (*returnSize * sizeof (int));
  ReturnBuffer[0] = 0;
  for (Index = 1; Index <= n; Index++) {
    ReturnBuffer[Index] = ReturnBuffer[Index >> 1] + (Index & 1);
  }
  return ReturnBuffer;
}
void
main (
  void
  )
{
  //
  // Input: n = 2
  // Output: [0,1,1]
  // Explanation:
  // 0 --> 0
  // 1 --> 1
  // 2 --> 10
  //
  // Input: n = 5
  // Output: [0,1,1,2,1,2]
  // Explanation:
  // 0 --> 0
  // 1 --> 1
  // 2 --> 10
  // 3 --> 11
  // 4 --> 100
  // 5 --> 101
  //
  int ReturnSize;
  int *ReturnBuffer;

  ReturnBuffer = countBits (2, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = countBits (5, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);

}



