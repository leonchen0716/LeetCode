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

#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))

int Cmp(const void *a, const void *b) {
  return *(int *)a - *(int *)b;
}

//
// A magician has various spells.
//
// You are given an array power, where each element represents the damage of a spell.
// Multiple spells can have the same damage value.
//
// It is a known fact that if a magician decides to cast a spell with a damage of power[i],
//   they cannot cast any spell with a damage of power[i] - 2, power[i] - 1, power[i] + 1, or power[i] + 2.
//
// Each spell can be cast only once.
//
// Return the maximum possible total damage that a magician can cast.
//
// Constraints:
//
// 1 <= power.length <= 10^5
// 1 <= power[i] <= 10^9
//
// Runtime  134   ms  Beats  100.00%
// Memory   33.66 MB  Beats  100.00%
//
//
long long maximumTotalDamage(int* power, int powerSize) {
  long long MaxDp;
  long long *Dp;
  long long Res;


  //
  // Using the DP to get the max result.
  // In Dp[i + 1] = power[i] + MaxDp. MaxDp is the max value
  // of the  Dp[j] which Power[j] + 2 < Power[i].
  // Dp[powerSize] isn't alwasy the max value so we need find the max value in Dp array.
  //
  Dp = calloc (powerSize + 1, sizeof (long long));

  qsort (power, powerSize, sizeof (int), Cmp);
  MaxDp = 0;
  for (int i = 0, j = 0; i < powerSize; i++) {
    if (i != 0 && power[i] == power[i - 1]) {
      Dp[i + 1] = Dp[i] + power[i];
    } else {
      while (power[j] + 2 < power[i]) {
        j++;
        MaxDp = MAX (MaxDp, Dp[j]);
      }
      Dp[i + 1] = power[i] + MaxDp;
    }
  }
  Res = 0;
  for (int i = 1; i <= powerSize; i++) {
    Res = MAX (Res, Dp[i]);
  }
  free (Dp);
  return Res;
}

int
main (
  void
  )
{
  int           power1[] = {1,1,3,4};
  int           power2[] = {7,1,6,6};
  long long     Res;
  //
  // Example 1:
  //
  // Input: power = [1,1,3,4]
  //
  // Output: 6
  //
  // Explanation:
  //
  // The maximum possible damage of 6 is produced by casting spells 0, 1, 3 with damage 1, 1, 4.
  //
  // Example 2:
  //
  // Input: power = [7,1,6,6]
  //
  // Output: 13
  //
  // Explanation:
  //
  // The maximum possible damage of 13 is produced by casting spells 1, 2, 3 with damage 1, 6, 6.
  //
  printf ("\n\n");


  Res = maximumTotalDamage (power1, sizeof (power1) / sizeof (int));
  if (Res == 6) {
    printf ("The test reuslt is passed and the result %lld\n", Res);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the value is %lld\n", 6, Res);
  }

  Res = maximumTotalDamage (power2, sizeof (power2) / sizeof (int));
  if (Res == 13) {
    printf ("The test reuslt is passed and the result %lld\n", Res);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the value is %lld\n", 13, Res);
  }

  return 0;
}