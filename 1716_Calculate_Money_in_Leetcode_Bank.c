#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

PrintTwoDimensionalArray (int ** matrix, int matrixSize, int matrixColSize) {

  int Row;
  int Col;

  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixColSize; Col++) {
       printf ("  %3d", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");

}

PrintTwoDimensionalBool (bool ** matrix, int matrixSize, int matrixColSize) {

  int Row;
  int Col;

  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixColSize; Col++) {
       printf ("  %3d", matrix [Row][Col] ? 1 : 0);
    }
    printf ("\n");
  }
  printf ("\n");

}

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

void
PrintStrings (char **matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %s", matrix[Row]);
  }
  printf ("\n");
}

void
PrintlldArray (long long *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3lld", matrix[Row]);
  }
  printf ("\n");
}
//
// Hercy wants to save money for his first car. He puts money in the Leetcode bank every day.
//
// He starts by putting in $1 on Monday, the first day. Every day from Tuesday to Sunday, he will
// put in $1 more than the day before. On every subsequent Monday, he will put in $1 more than the
// previous Monday.
//
// Given n, return the total amount of money he will have in the Leetcode bank at the end of the nth day.
//
// Constraints:
//
// 1 <= n <= 1000
//
// Runtime  0    ms  Beats  100.00%
// Memory   7.80 MB  Beats  70.18%
//
//
//
int totalMoney(int n) {
#if 0
  int  Res;
  int  Start;

  Res = 0;
  for (int i = 1; i <= n; i++) {
    Start = (i - 1) / 7;
    Res += i % 7 == 0 ? Start + 7 : Start + i % 7;
  }
  return Res;
#endif
#if 0
  int  Res;
  int  Week;

  Res = 0;
  Week = 0;
  for (int i = 1; i <= n; i++) {
    if (i % 7 == 0) {
      Res += Week + 7;
      Week++;
    } else {
      Res += Week + i % 7;
    }

  }
  return Res;
#endif
  int  Res;
  int  Weeks;
  int  Remain;

  Weeks = n / 7;
  //
  // The value 28 is 1 + 2 + 3 + 4 + 5 + 6 + 7
  // 1.Calcualte all of whole week value.
  // 2.Add remaining value.
  //
  Res = 28 *  Weeks + ((Weeks - 1) * 7 * Weeks) / 2;
  Remain = n % 7;
  Res += Weeks * Remain + ((1 + Remain) * Remain) / 2;
//  for (int i = 1; i <= Remain; i++) {
//    Res += Weeks + i;
//  }
  return Res;
}

int
main (
  void
  )
{
  int  Res;
  //
  //Example 1:
  //
  //Input: n = 4
  //Output: 10
  //Explanation: After the 4th day, the total is 1 + 2 + 3 + 4 = 10.
  //Example 2:
  //
  //Input: n = 10
  //Output: 37
  //Explanation: After the 10th day, the total is (1 + 2 + 3 + 4 + 5 + 6 + 7) + (2 + 3 + 4) = 37. Notice that on the 2nd Monday, Hercy only puts in $2.
  //Example 3:
  //
  //Input: n = 20
  //Output: 96
  //Explanation: After the 20th day, the total is (1 + 2 + 3 + 4 + 5 + 6 + 7) + (2 + 3 + 4 + 5 + 6 + 7 + 8) + (3 + 4 + 5 + 6 + 7 + 8) = 96.
  //
  printf ("\n\n");
  Res = totalMoney (4);
  if (Res == 10) {
    printf ("The test reuslt is passed and the result is %d\n", Res);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 10, Res);
  }
  Res = totalMoney (10);
  if (Res == 37) {
    printf ("The test reuslt is passed and the result is %d\n", Res);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 37, Res);
  }

  Res = totalMoney (20);
  if (Res == 96) {
    printf ("The test reuslt is passed and the result is %d\n", Res);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 96, Res);
  }

  return 0;
}