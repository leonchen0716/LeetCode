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

#if 0
bool IsBalance (int n) {
  int   Cnt[7] = {0};
  int   C;

  while (n != 0) {
    C = n % 10;
    if (C == 0 || C > 6) {
      return false;
    }
    Cnt[C]++;
    n /= 10;
  }
  for (int i = 1; i < 7; i++) {
    if (Cnt[i] != 0 && i != Cnt[i]) {
      return false;
    }
  }
  return true;
}

//
// An integer x is numerically balanced if for every digit d in the number x,
// there are exactly d occurrences of that digit in x.
//
// Given an integer n, return the smallest numerically balanced number strictly
// greater than n.
//
// Constraints:
//
// 0 <= n <= 10^6
//
// Runtime 95   ms  Beats  60.00%
// Memory  8.97 MB  Beats  40.00%
//
int nextBeautifulNumber(int n) {
  int Res;

  //
  // The max value is 10^6 so the there is no any number can be larger than 6.
  // the min value for 7 is 7777777 and it is larger than 10^6
  //
  for (Res = n + 1; !IsBalance (Res); Res++);

  return Res;
}
#endif

int  Cnt[7] = {0, 1, 2, 3, 4, 5, 6};

int  Dfs (int n, int Val, int Size) {
  int  Res;

  if (Size == 0) {
    if (n >= Val) {
      return 0;
    }
    for (int i = 1; i < 7; i++) {
      if (Cnt[i] != 0 && Cnt[i] != i) {
        return 0;
      }
    }
    return Val;
  }

  Res = 0;
  for (int i = 1; i < 7; i++) {
    if (Res != 0) {
      break;
    }
    if (Cnt[i] > 0 && Cnt[i] <= Size) {
      Cnt[i]--;
      Res = Dfs (n, Val * 10 + i, Size - 1);
      Cnt[i]++;
    }
  }
  return Res;
}

//
// An integer x is numerically balanced if for every digit d in the number x,
// there are exactly d occurrences of that digit in x.
//
// Given an integer n, return the smallest numerically balanced number strictly
// greater than n.
//
// Constraints:
//
// 0 <= n <= 10^6
//
// Runtime  0    ms  Beats  100.00%
// Memory   7.85 MB  Beats  60.00%
//
int nextBeautifulNumber(int n) {
  int   Res;
  int   Temp;
  int   Size;

  Temp = n;

  Size = 0;
  while (Temp != 0) {
    Temp /= 10;
    Size++;
  }
  //
  // Using DFS to check fit condition case (every digit d in the number x,
  // there are exactly d occurrences of that digit in x). From small to
  // large (1 to n) to check the value digits and n digits are the same, value is
  // larger than n and fit this condition. If found, return this value, if not
  // return 0. If not found, try to find value from nubmer digits is the n digits + 1.
  //
  // Enhancement:
  // The max value is 10^6 so the there is no any number can be larger than 6.
  // the min value for 7 is 7777777 and it is larger than 10^6
  //
  Res = Dfs (n, 0, Size);
  if (Res == 0) {
    Res = Dfs (n, 0, Size + 1);
  }

  return Res;
}

int
main (
  void
  )
{
  int  Res;
  //
  // Example 1:
  //
  // Input: n = 1
  // Output: 22
  // Explanation:
  // 22 is numerically balanced since:
  // - The digit 2 occurs 2 times.
  // It is also the smallest numerically balanced number strictly greater than 1.
  // Example 2:
  //
  // Input: n = 1000
  // Output: 1333
  // Explanation:
  // 1333 is numerically balanced since:
  // - The digit 1 occurs 1 time.
  // - The digit 3 occurs 3 times.
  // It is also the smallest numerically balanced number strictly greater than 1000.
  // Note that 1022 cannot be the answer because 0 appeared more than 0 times.
  // Example 3:
  //
  // Input: n = 3000
  // Output: 3133
  // Explanation:
  // 3133 is numerically balanced since:
  // - The digit 1 occurs 1 time.
  // - The digit 3 occurs 3 times.
  // It is also the smallest numerically balanced number strictly greater than 3000.
  //
  printf ("\n\n");
//  printf ("2 is %s\n", IsBalance (2) ? "True" : "False");
  Res = nextBeautifulNumber (1);
  if (Res == 22) {
    printf ("The test reuslt is passed and the result is %d\n", Res);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 22, Res);
  }

  Res = nextBeautifulNumber (1000);
  if (Res == 1333) {
    printf ("The test reuslt is passed and the result is %d\n", Res);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 1333, Res);
  }

  Res = nextBeautifulNumber (3000);
  if (Res == 3133) {
    printf ("The test reuslt is passed and the result is %d\n", Res);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 3133, Res);
  }

  Res = nextBeautifulNumber (620883);
  if (Res == 666666) {
    printf ("The test reuslt is passed and the result is %d\n", Res);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 666666, Res);
  }
  return 0;
}