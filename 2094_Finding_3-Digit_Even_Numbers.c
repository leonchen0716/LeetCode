#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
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
// You are given an integer array digits, where each element is a digit. The array may contain duplicates.
//
// You need to find all the unique integers that follow the given requirements:
//
// The integer consists of the concatenation of three elements from digits in any arbitrary order.
// The integer does not have leading zeros.
// The integer is even.
// For example, if the given digits were [1, 2, 3], integers 132 and 312 follow the requirements.
//
// Return a sorted array of the unique integers.
//
// Constraints:
//
// 3 <= digits.length <= 100
// 0 <= digits[i] <= 9
//
//
// Runtime 0     ms  Beats  100.00%
// Memory  11.64 MB  Beats  83.59%
//
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* findEvenNumbers(int* digits, int digitsSize, int* returnSize) {
  int   First;
  int   Second;
  int   Third;
  int   *Buffer;
  int   Cnt;
  int   Record[10] = {0};


  Buffer = malloc (9 * 10 * 5 * sizeof(int));
  for (First = 0; First < digitsSize; First++) {
    Record[digits[First]]++;
  }

  Cnt = 0;
  for (Third = 1; Third < 10; Third++) {
    if (Record[Third] == 0) {
      continue;
    }
    Record[Third]--;

    for (Second = 0; Second < 10; Second++) {
      if (Record[Second] == 0) {
        continue;
      }
      Record[Second]--;

      for (First = 0; First < 10; First += 2) {
        if (Record[First] == 0) {
          continue;
        }
        Record[First]--;
        Buffer[Cnt++] = First + Second * 10 + Third * 100;
        Record[First]++;
      }

      Record[Second]++;
    }

    Record[Third]++;
  }

  *returnSize = Cnt;
  return Buffer;
}

int
main (
  void
  )
{
  int Logs1[] = {2,1,3,0};
  int ExpectedResult1[] = {102,120,130,132,210,230,302,310,312,320};
  int Logs2[] = {2,2,8,8,2};
  int ExpectedResult2[] = {222,228,282,288,822,828,882};
  int Logs3[] = {3,7,5};
  int *Buffer;
  int RetSize;



  //
  // Example 1:
  //
  // Input: digits = [2,1,3,0]
  // Output: [102,120,130,132,210,230,302,310,312,320]
  // Explanation: All the possible integers that follow the requirements are in the output array.
  // Notice that there are no odd integers or integers with leading zeros.
  // Example 2:
  //
  // Input: digits = [2,2,8,8,2]
  // Output: [222,228,282,288,822,828,882]
  // Explanation: The same digit can be used as many times as it appears in digits.
  // In this example, the digit 8 is used twice each time in 288, 828, and 882.
  // Example 3:
  //
  // Input: digits = [3,7,5]
  // Output: []
  // Explanation: No even integers can be formed using the given digits.
  //

  printf ("\n\n");


  Buffer = findEvenNumbers (Logs1, sizeof(Logs1) / sizeof(int), &RetSize);

  if (RetSize == 10 && memcmp (Buffer, ExpectedResult1, sizeof(ExpectedResult1)) == 0) {
    printf ("The findEvenNumbers is 10 and result is passed.\n");
    printf ("The result is:\n");
    PrintArray (Buffer, RetSize);
  } else {
    printf ("The findEvenNumbers expected value is 10 but the result is %d so it is failed.\n", RetSize);
    printf ("The Expected result is:\n");
    PrintArray (ExpectedResult1, sizeof(ExpectedResult1) / sizeof(int));
    printf ("But The result is:\n");
    PrintArray (Buffer, RetSize);
  }

  Buffer = findEvenNumbers (Logs2, sizeof(Logs2) / sizeof(int), &RetSize);

  if (RetSize == 7 && memcmp (Buffer, ExpectedResult2, sizeof(ExpectedResult2)) == 0) {
    printf ("The findEvenNumbers is 7 and result is passed.\n");
    printf ("The result is:\n");
    PrintArray (Buffer, RetSize);
  } else {
    printf ("The findEvenNumbers expected value is 7 but the result is %d so it is failed.\n", RetSize);
    printf ("The Expected result is:\n");
    PrintArray (ExpectedResult2, sizeof(ExpectedResult2) / sizeof(int));
    printf ("But The result is:\n");
    PrintArray (Buffer, RetSize);
  }

  Buffer = findEvenNumbers (Logs3, sizeof(Logs3) / sizeof(int), &RetSize);

  if (RetSize == 0) {
    printf ("The findEvenNumbers is 0 and result is passed.\n");
  } else {
    printf ("The findEvenNumbers expected value is 0 but the result is %d so it is failed.\n", RetSize);
    printf ("But The result is:\n");
    PrintArray (Buffer, RetSize);
  }

}