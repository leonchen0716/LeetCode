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

void
PrintlldArray (long long  *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3lld", matrix[Row]);
  }
  printf ("\n");
}

//
// There is a programming language with only four operations and one variable X:
//
// ++X and X++ increments the value of the variable X by 1.
// --X and X-- decrements the value of the variable X by 1.
// Initially, the value of X is 0.
//
// Given an array of strings operations containing a list of operations, return the final value of X after performing all the operations.
//
// Constraints:
//
// 1 <= operations.length <= 100
// operations[i] will be either "++X", "X++", "--X", or "X--".
//
// Runtime  0    ms  Beats  100.00%
// Memory   9.12 MB  Beats  30.48%
//
// Runtime  0    ms  Beats  100.00%
// Memory   9.05 MB  Beats  68.77%
//
//
int finalValueAfterOperations(char** operations, int operationsSize) {
  int   Res;

  //
  // Simplify the logic to only chekc character 1.
  // Only 4 cases : "++X", "X++", "--X", or "X--"
  // Character 1 must be '-' or '+'. Check it to make sure it's ++ or --.
  //
  Res = 0;
  for (int i = 0; i < operationsSize; i++) {
    operations[i][1] == '+' ? Res++ : Res--;
  }
  return Res;

#if 0
  int   Res;

  Res = 0;
  for (int i = 0; i < operationsSize; i++) {
    char  C;
    C = operations[i][0] == 'X' ? operations[i][2] : operations[i][0];
    C == '+' ? Res++ : Res--;
  }
  return Res;
#endif
}


int
main (
  void
  )
{
  int    Result;
  char   *nums1[] = {"--X","X++","X++"};
  char   *nums2[] = {"++X","++X","X++"};
  char   *nums3[] = {"X++","++X","--X","X--"};
  //
  // Example 1:
  //
  // Input: operations = ["--X","X++","X++"]
  // Output: 1
  // Explanation: The operations are performed as follows:
  // Initially, X = 0.
  // --X: X is decremented by 1, X =  0 - 1 = -1.
  // X++: X is incremented by 1, X = -1 + 1 =  0.
  // X++: X is incremented by 1, X =  0 + 1 =  1.
  // Example 2:
  //
  // Input: operations = ["++X","++X","X++"]
  // Output: 3
  // Explanation: The operations are performed as follows:
  // Initially, X = 0.
  // ++X: X is incremented by 1, X = 0 + 1 = 1.
  // ++X: X is incremented by 1, X = 1 + 1 = 2.
  // X++: X is incremented by 1, X = 2 + 1 = 3.
  // Example 3:
  //
  // Input: operations = ["X++","++X","--X","X--"]
  // Output: 0
  // Explanation: The operations are performed as follows:
  // Initially, X = 0.
  // X++: X is incremented by 1, X = 0 + 1 = 1.
  // ++X: X is incremented by 1, X = 1 + 1 = 2.
  // --X: X is decremented by 1, X = 2 - 1 = 1.
  // X--: X is decremented by 1, X = 1 - 1 = 0.
  //
  printf ("\n\n");
  Result = finalValueAfterOperations (nums1, sizeof (nums1) / sizeof (char *));
  if (Result == 1) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 1, Result);
  }

  Result = finalValueAfterOperations (nums2, sizeof (nums2) / sizeof (char *));
  if (Result == 3) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 3, Result);
  }

  Result = finalValueAfterOperations (nums3, sizeof (nums3) / sizeof (char *));
  if (Result == 0) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 0, Result);
  }

  return 0;
}