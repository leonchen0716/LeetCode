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
// You are given three integers x, y, and z, representing the positions of three people on a number line:
//
// x is the position of Person 1.
// y is the position of Person 2.
// z is the position of Person 3, who does not move.
// Both Person 1 and Person 2 move toward Person 3 at the same speed.
//
// Determine which person reaches Person 3 first:
//
// Return 1 if Person 1 arrives first.
// Return 2 if Person 2 arrives first.
// Return 0 if both arrive at the same time.
// Return the result accordingly.
//
// Constraints:
//
// 1 <= x, y, z <= 100
//
// Runtime  0    ms  Beats  100.00%
// Memory   8.20 MB  Beats  94.81%
//
               int findClosest(int x, int y, int z) {
  if (abs (x - z) < abs (y - z)) {
    return 1;
  } else if (abs (x - z) > abs (y - z)) {
    return 2;
  }

  return 0;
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
  // Input: x = 2, y = 7, z = 4
  //
  // Output: 1
  //
  // Explanation:
  //
  // Person 1 is at position 2 and can reach Person 3 (at position 4) in 2 steps.
  // Person 2 is at position 7 and can reach Person 3 in 3 steps.
  // Since Person 1 reaches Person 3 first, the output is 1.
  //
  // Example 2:
  //
  // Input: x = 2, y = 5, z = 6
  //
  // Output: 2
  //
  // Explanation:
  //
  // Person 1 is at position 2 and can reach Person 3 (at position 6) in 4 steps.
  // Person 2 is at position 5 and can reach Person 3 in 1 step.
  // Since Person 2 reaches Person 3 first, the output is 2.
  //
  // Example 3:
  //
  // Input: x = 1, y = 5, z = 3
  //
  // Output: 0
  //
  // Explanation:
  //
  // Person 1 is at position 1 and can reach Person 3 (at position 3) in 2 steps.
  // Person 2 is at position 5 and can reach Person 3 in 2 steps.
  // Since both Person 1 and Person 2 reach Person 3 at the same time, the output is 0.
  //
  printf ("\n\n");

  Result = findClosest (2, 7, 4);
  if (Result  == 1) {
    printf ("The test reuslt is passed and the result is %d\n", Result);

  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 1, Result);
  }

  Result = findClosest (2, 5, 6);
  if (Result  == 2) {
    printf ("The test reuslt is passed and the result is %d\n", Result);

  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 2, Result);
  }

  Result = findClosest (1, 5, 3);
  if (Result  == 0) {
    printf ("The test reuslt is passed and the result is %d\n", Result);

  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 1, Result);
  }

  return 0;
}