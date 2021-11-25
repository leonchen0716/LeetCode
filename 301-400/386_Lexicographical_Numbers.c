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
#if 0
void LexicalHelper (int Current, int *UsedSize, int *ReturnBuffer, int Max) {

  int  Index;

  if (Current > Max) {
    return;
  }
  ReturnBuffer[(*UsedSize)++] = Current;

  for (Index = 0; Index <= 9; Index++) {
    LexicalHelper (Current * 10 + Index, UsedSize, ReturnBuffer, Max);
  }

}

//
// Given an integer n, return all the numbers in the range [1, n] sorted in lexicographical order.
//
// You must write an algorithm that runs in O(n) time and uses O(1) extra space.
//
// Runtime: 92 ms
// Memory Usage: 17.5 MB
//
int* lexicalOrder(int n, int* returnSize){
  int Index;
  int *ReturnBuffer;
  int UsedSize;
  int Cur;

  //
  // using DFS to find to put the lexical order.
  // Need consider the for loop version to improve performance.
  //
  *returnSize = n;
  ReturnBuffer = (int *)malloc (n * sizeof (int));

  UsedSize = 0;
  for (Index = 1; Index <= 9; Index++) {
    LexicalHelper (Index, &UsedSize, ReturnBuffer, n);
  }

  return ReturnBuffer;
}
#endif
//
//Runtime: 80 ms
//Memory Usage: 17.5 MB
//
int* lexicalOrder(int n, int* returnSize){
  int Index;
  int *ReturnBuffer;
  int UsedSize;
  int Cur;

  //
  // Changing to use for loop version.
  //
  //
  // refer the solution from https://www.cnblogs.com/grandyang/p/5798275.html
  //
  *returnSize = n;
  ReturnBuffer = (int *)malloc (n * sizeof (int));

  Cur = 1;
  UsedSize = 0;
  for (Index = 0; Index < n; Index++) {
    ReturnBuffer[UsedSize++] = Cur;
    if (Cur * 10 <= n) {
      Cur *= 10;
    } else {
      if (Cur >= n) {
        Cur /= 10;
      }
      Cur += 1;
      while (Cur % 10 == 0) {
        Cur /= 10;
      }
    }
  }
  return ReturnBuffer;
}

//
// In fact, the DFS version is easier to understand.
//

//Example 1:
//
//Input: n = 13
//Output: [1,10,11,12,13,2,3,4,5,6,7,8,9]
//Example 2:
//
//Input: n = 2
//Output: [1,2]
//
void
main (
  void
  )
{
  int  ReturnSize;
  int  *ReturnBuffer;

  ReturnBuffer = lexicalOrder (13, &ReturnSize);

  PrintArray (ReturnBuffer, ReturnSize);

  ReturnBuffer = lexicalOrder (2, &ReturnSize);

  PrintArray (ReturnBuffer, ReturnSize);

  ReturnBuffer = lexicalOrder (10, &ReturnSize);

  PrintArray (ReturnBuffer, ReturnSize);
}



