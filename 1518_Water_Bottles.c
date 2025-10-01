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
//
// There are numBottles water bottles that are initially full of water. You can exchange numExchange empty water bottles from the market with one full water bottle.
//
// The operation of drinking a full water bottle turns it into an empty bottle.
//
// Given the two integers numBottles and numExchange, return the maximum number of water bottles you can drink.
//
// 1 <= numBottles <= 100
// 2 <= numExchange <= 100
//
// Runtime  0    ms   Beats  100.00%
// Memory   7.72 MB   Beats  61.23%
//
int numWaterBottles(int numBottles, int numExchange) {
  int  Res;
  int  Cur;
  int  Remainder;

  Res = numBottles;
  for (Cur = numBottles; Cur >= numExchange; Cur += Remainder) {
    Remainder = Cur % numExchange;
    Cur /= numExchange;
    Res += Cur;
  }
  return Res;
}


int
main (
  void
  )
{
  int  Result;
  int  Nums1[] = {1,2,3,4,5};
  int  Nums2[] = {5};
  //
  // Example 1:
  //
  //
  // Input: numBottles = 9, numExchange = 3
  // Output: 13
  // Explanation: You can exchange 3 empty bottles to get 1 full water bottle.
  // Number of water bottles you can drink: 9 + 3 + 1 = 13.
  // Example 2:
  //
  //
  // Input: numBottles = 15, numExchange = 4
  // Output: 19
  // Explanation: You can exchange 4 empty bottles to get 1 full water bottle.
  // Number of water bottles you can drink: 15 + 3 + 1 = 19.
  //
  printf ("\n\n");
  Result = numWaterBottles (9, 3);
  if (Result == 13) {
    printf ("The test reuslt is passed and the value is %d\n", Result);
  } else {
    printf ("The test reuslt is failed, The expected result is %d but the value is %d\n",13, Result);
  }

  Result = numWaterBottles (15, 4);
  if (Result == 19) {
    printf ("The test reuslt is passed and the value is %d\n", Result);
  } else {
    printf ("The test reuslt is failed, The expected result is %d but the value is %d\n",19, Result);
  }



  return 0;
}