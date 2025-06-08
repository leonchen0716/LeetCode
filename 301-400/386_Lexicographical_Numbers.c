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

void lexicalOrderHelp (int Value, int *UsedSize, int *Buffer, int Max) {
  int  Index;

  if (Value > Max) {
    return;
  }
  Buffer[(*UsedSize)++] = Value;
  Value *= 10;
  for (Index = Value; Index <= Value + 9; Index++) {
    lexicalOrderHelp (Index, UsedSize, Buffer, Max);
  }
}

//
// Given an integer n, return all the numbers in the range [1, n] sorted in lexicographical order.
//
// You must write an algorithm that runs in O(n) time and uses O(1) extra space.
//
// Constraints:
//
// 1 <= n <= 5 * 104
//
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* lexicalOrder(int n, int* returnSize) {
  int  *Buffer;
  int  UsedSize;
  int  Index;

  Buffer = malloc (n * sizeof(int));
  UsedSize = 0;
  for (Index = 1; Index <= 9; Index++) {
    lexicalOrderHelp (Index, &UsedSize, Buffer, n);
  }
  *returnSize = n;
  return Buffer;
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
  ReturnBuffer = (int *

  dSize = 0;
  //
  // using 231 as example
  //
  for (Index = 0; Index < n; Index++) {
    ReturnBuffer[UsedSize++] = Cur;
    //
    // 1 * 10, 10 *10 <= 231 -- 100 * 10 > 231
    //
    if (Cur * 10 <= n) {
      Cur *= 10;
    } else {
      //
      // 231 next is 24 --  231 / 10 = 23 then 23 + 1 = 24...
      //
      if (Cur >= n) {
        Cur /= 10;
      }
      Cur += 1;
      //
      // 199 + 1 = 2000  200 / 10 = 20, 20 /10 = 2    199  ---> 2
      //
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
  int  *Buffer;
  int   ReturnSize;
  int   Result1[] = {1,10,11,12,13,2,3,4,5,6,7,8,9};
  int   Result2[] = {1,2};
  //
  //  Example 1:
  //
  //  Input: n = 13
  //  Output: [1,10,11,12,13,2,3,4,5,6,7,8,9]
  //  Example 2:
  //
  //  Input: n = 2
  //  Output: [1,2]
  //
  printf ("\n\n");

  Buffer = lexicalOrder (13, &ReturnSize);
  if (ReturnSize == 13 && memcmp (Result1, Buffer, sizeof(int) * ReturnSize) == 0) {
    printf ("The test result is passed and the data is....\n");
    PrintArray (Buffer, ReturnSize);
  } else {
    printf ("The test result is failed. the expected data is ....\n");
    PrintArray (Result1, sizeof(Result1) / sizeof(int));
    printf ("But the result is ....\n");
    PrintArray (Buffer, ReturnSize);
  }

  Buffer = lexicalOrder (2, &ReturnSize);
  if (ReturnSize == 2 && memcmp (Result2, Buffer, sizeof(int) * ReturnSize) == 0) {
    printf ("The test result is passed and the data is....\n");
    PrintArray (Buffer, ReturnSize);
  } else {
    printf ("The test result is failed. the expected data is ....\n");
    PrintArray (Result2, sizeof(Result2) / sizeof(int));
    printf ("But the result is ....\n");
    PrintArray (Buffer, ReturnSize);
  }

  return 0;
}