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

#if 0

#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))

//
// In a mystic dungeon, n magicians are standing in a line. Each magician has an attribute that gives you energy.
// Some magicians can give you negative energy, which means taking energy from you.
//
// You have been cursed in such a way that after absorbing energy from magician i, you will be instantly transported
// to magician (i + k). This process will be repeated until you reach the magician where (i + k) does not exist.
//
// In other words, you will choose a starting point and then teleport with k jumps until you reach the end of the
// magicians' sequence, absorbing all the energy during the journey.
//
// You are given an array energy and an integer k. Return the maximum possible energy you can gain.
//
// Note that when you are reach a magician, you must take energy from them, whether it is negative or positive energy.
//
// Constraints:
//
// 1 <= energy.length <= 10^5
// -1000 <= energy[i] <= 1000
// 1 <= k <= energy.length - 1
//
// Runtime  150   ms Beats 66.67%
// Memory   19.42 MB Beats  -%

int maximumEnergy(int* energy, int energySize, int k) {
  int   Res;
  int   *Record;

  Res = INT_MIN;
  Record = calloc (k, sizeof (int));
  for (int i = 0; i < energySize; i++) {
    Record[i % k] += energy[i];
  }
  for (int i = 0; i < k; i++) {
    if (Res < Record[i]) {
      Res = Record[i];
    }
  }
  for (int i = 0; i < energySize - k; i++) {
    Record[i % k] -= energy[i];
    if (Res < Record[i % k]) {
      Res = Record[i % k];
    }
  }
  free (Record);
  return Res;
}
#endif
#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))

//
// In a mystic dungeon, n magicians are standing in a line. Each magician has an attribute that gives you energy.
// Some magicians can give you negative energy, which means taking energy from you.
//
// You have been cursed in such a way that after absorbing energy from magician i, you will be instantly transported
// to magician (i + k). This process will be repeated until you reach the magician where (i + k) does not exist.
//
// In other words, you will choose a starting point and then teleport with k jumps until you reach the end of the
// magicians' sequence, absorbing all the energy during the journey.
//
// You are given an array energy and an integer k. Return the maximum possible energy you can gain.
//
// Note that when you are reach a magician, you must take energy from them, whether it is negative or positive energy.
//
// Constraints:
//
// 1 <= energy.length <= 10^5
// -1000 <= energy[i] <= 1000
// 1 <= k <= energy.length - 1
//
// Runtime  150   ms Beats 66.67%
// Memory   19.42 MB Beats  -%

int maximumEnergy(int* energy, int energySize, int k) {
  int   Res;
  int   *Record;

  //
  // Reverse from large to small can imporove the code to only use one loop.
  //
  Res = INT_MIN;
  Record = calloc (k, sizeof (int));
  for (int i = energySize - 1; i >= 0; i--) {
    int c = i % k;
    Record[c] += energy[i];
    if (Res < Record[c]) {
      Res = Record[c];
    }
  }
  free (Record);
  return Res;
}
int
main (
  void
  )
{
  int    energy1[] = {5,2,-10,-5,1};
  int    energy2[] = {-2,-3,-1};
  int    Res;
  //
  // Example 1:
  //
  // Input: energy = [5,2,-10,-5,1], k = 3
  //
  // Output: 3
  //
  // Explanation: We can gain a total energy of 3 by starting from magician 1 absorbing 2 + 1 = 3.
  //
  // Example 2:
  //
  // Input: energy = [-2,-3,-1], k = 2
  //
  // Output: -1
  //
  // Explanation: We can gain a total energy of -1 by starting from magician 2.
  //
  printf ("\n\n");


  Res = maximumEnergy (energy1, sizeof (energy1) / sizeof (int), 3);
  if (Res == 3) {
    printf ("The test reuslt is passed and the result %d\n", Res);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the value is %d\n", 3, Res);
  }

  Res = maximumEnergy (energy2, sizeof (energy2) / sizeof (int), 2);
  if (Res == -1) {
    printf ("The test reuslt is passed and the result %d\n", Res);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the value is %d\n", -1, Res);
  }

  return 0;
}