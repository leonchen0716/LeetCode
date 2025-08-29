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
// Alice and Bob are playing a turn-based game on a field, with two lanes of flowers between them.
// There are x flowers in the first lane between Alice and Bob, and y flowers in the second lane
// between them.
//
//
// The game proceeds as follows:
//
// Alice takes the first turn.
// In each turn, a player must choose either one of the lane and pick one flower from that side.
// At the end of the turn, if there are no flowers left at all, the current player captures their opponent and wins the game.
// Given two integers, n and m, the task is to compute the number of possible pairs (x, y) that satisfy the conditions:
//
// Alice must win the game according to the described rules.
// The number of flowers x in the first lane must be in the range [1,n].
// The number of flowers y in the second lane must be in the range [1,m].
// Return the number of possible pairs (x, y) that satisfy the conditions mentioned in the statement.
//
// Constraints:
//
// 1 <= n, m <= 10^5
//
// Runtime  0    ms    Beats   100.00%
// Memory   8.07 MB    Beats   100.00%
//
 long long flowerGame(int n, int m) {
   //
   // if n + m is odd number, it must fit the rule.
   // n = 1, m is 2, 4, 6, 8 ....
   // n = 2, m is 1, 3, 5, 7, 9..
   // n = 3, m is 2, 4, 6, 8.....
   // Threfore the total number is n * m / 2.
   //
   return (long long)n * (long long)m  / 2;
}
int
main (
  void
  )
{
  long long Result;
  //
  //Example 1:
  //
  //Input: n = 3, m = 2
  //Output: 3
  //Explanation: The following pairs satisfy conditions described in the statement: (1,2), (3,2), (2,1).
  //Example 2:
  //
  //Input: n = 1, m = 1
  //Output: 0
  //Explanation: No pairs satisfy the conditions described in the statement.
  //
  printf ("\n\n");

  Result = flowerGame (3, 2);
  if (Result  == 3LL) {
    printf ("The test reuslt is passed and the result is %lld\n", Result);

  } else {
    printf ("The test reuslt is failed. The expected result is %lld but the result is %lld\n", 3LL, Result);
  }

  Result = flowerGame (1, 1);
  if (Result  == 0LL) {
    printf ("The test reuslt is passed and the result is %lld\n", Result);

  } else {
    printf ("The test reuslt is failed. The expected result is %lld but the result is %lld\n", 0LL, Result);
  }



  return 0;
}