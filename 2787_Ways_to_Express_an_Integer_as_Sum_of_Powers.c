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



void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

#define  MOD     1000000007

//
// Given two positive integers n and x.
//
// Return the number of ways n can be expressed as the sum of the xth power of unique positive integers, in other words,
// the number of sets of unique integers [n1, n2, ..., nk] where n = n1x + n2x + ... + nkx.
//
// Since the result can be very large, return it modulo 10^9 + 7.
//
// For example, if n = 160 and x = 3, one way to express n is n = 23 + 33 + 53.
//
// Constraints:
//
// 1 <= n <= 300
// 1 <= x <= 5
//
int numberOfWays(int n, int x) {
  int  Record[301] = {0};
  int  Value;
  int  Index;
  int  Offset;

  //
  // Normal DP solution.
  // From large to small to add possibility value if it is possible.
  //
  Record[0] = 1;
  for (Index = 1; (Value = (int)pow (Index, x)) <= n; Index++) {
    for (Offset = n; Offset >= Value; Offset--) {
      Record[Offset] = (Record[Offset] + Record[Offset - Value]) % MOD;
    }
  }

  return Record[n];
}

int
main (
  void
  )
{
  int Result;
  //
  //Example 1:
  //
  //Input: n = 10, x = 2
  //Output: 1
  //Explanation: We can express n as the following: n = 32 + 12 = 10.
  //It can be shown that it is the only way to express 10 as the sum of the 2nd power of unique integers.
  //Example 2:
  //
  //Input: n = 4, x = 1
  //Output: 2
  //Explanation: We can express n in the following ways:
  //- n = 41 = 4.
  //- n = 31 + 11 = 4.
  //
  printf ("\n\n");


  Result = numberOfWays (10, 2);
  if (Result == 1) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 1, Result);
  }

  Result = numberOfWays (4, 1);
  if (Result == 2) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 2, Result);
  }

  printf ("numberOfWays (8, 1) is %d\n", numberOfWays (8, 1));
  return 0;
}