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
#if 0
//
// You are given two integers numBottles and numExchange.
//
// numBottles represents the number of full water bottles that you initially have. In one operation, you can perform one of the following operations:
//
// Drink any number of full water bottles turning them into empty bottles.
// Exchange numExchange empty bottles with one full water bottle. Then, increase numExchange by one.
// Note that you cannot exchange multiple batches of empty bottles for the same value of numExchange. For example, if numBottles == 3 and numExchange == 1, you cannot exchange 3 empty water bottles for 3 full bottles.
//
// Return the maximum number of water bottles you can drink.
//
// Constraints:
//
// 1 <= numBottles <= 100
// 1 <= numExchange <= 100
//
// Runtime  5     ms  Beats  45.45%
// Memory   8.15  MB  Beats  81.82%
//
int maxBottlesDrunk(int numBottles, int numExchange) {
  int  Res;
  int  Free;
  int  Full;

  Res  = numBottles;
  Full = 0;
  Free = numBottles;
  while (Full + Free >= numExchange) {
    if (Free >= numExchange) {
      Free -= numExchange;
      numExchange++;
      Full++;
    } else {
      Res += Full;
      Free += Full;
      Full = 0;
    }
  }
  return Res + Full;
}
#endif
//
// You are given two integers numBottles and numExchange.
//
// numBottles represents the number of full water bottles that you initially have. In one operation, you can perform one of the following operations:
//
// Drink any number of full water bottles turning them into empty bottles.
// Exchange numExchange empty bottles with one full water bottle. Then, increase numExchange by one.
// Note that you cannot exchange multiple batches of empty bottles for the same value of numExchange. For example, if numBottles == 3 and numExchange == 1, you cannot exchange 3 empty water bottles for 3 full bottles.
//
// Return the maximum number of water bottles you can drink.
//
// Constraints:
//
// 1 <= numBottles <= 100
// 1 <= numExchange <= 100
//
// Runtime  0    ms  Beats  100.00%
// Memory   8.26 MB  Beats  54.55%
//
//
int maxBottlesDrunk(int numBottles, int numExchange) {
  int  Res;
  int  Bottle;

  //
  // Check other solution and rethink again. we can simplify the code to combine
  // Free and Full local variable to one local variable Bottle.
  //
  Res  = numBottles;
  Bottle = numBottles;
  while (Bottle >= numExchange) {
    Bottle -= numExchange;
    Res++;
    Bottle++;
    numExchange++;
  }
  return Res;
}


int
main (
  void
  )
{
  int  Result;

  //
  // Example 1:
  //
  //
  // Input: numBottles = 13, numExchange = 6
  // Output: 15
  // Explanation: The table above shows the number of full water bottles, empty water bottles, the value of numExchange, and the number of bottles drunk.
  // Example 2:
  //
  //
  // Input: numBottles = 10, numExchange = 3
  // Output: 13
  // Explanation: The table above shows the number of full water bottles, empty water bottles, the value of numExchange, and the number of bottles drunk.
  //
  printf ("\n\n");
  Result = maxBottlesDrunk (13, 6);
  if (Result == 15) {
    printf ("The test reuslt is passed and the value is %d\n", Result);
  } else {
    printf ("The test reuslt is failed, The expected result is %d but the value is %d\n",15, Result);
  }

  Result = maxBottlesDrunk (10, 3);
  if (Result == 13) {
    printf ("The test reuslt is passed and the value is %d\n", Result);
  } else {
    printf ("The test reuslt is failed, The expected result is %d but the value is %d\n",13, Result);
  }



  return 0;
}