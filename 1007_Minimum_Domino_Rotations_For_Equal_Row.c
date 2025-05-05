#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

#define SWAP(a, b) {int *Temp; Temp = a; a = b; b = Temp;}
//
//
// In a row of dominoes, tops[i] and bottoms[i] represent the top and bottom halves of the ith domino.
// (A domino is a tile with two numbers from 1 to 6 - one on each half of the tile.)
//
// We may rotate the ith domino, so that tops[i] and bottoms[i] swap values.
//
// Return the minimum number of rotations so that all the values in tops are the same, or all the values
// in bottoms are the same.
//
// If it cannot be done, return -1.
//
//
// Constraints:
//
// 2 <= tops.length <= 2 * 10^4
// bottoms.length == tops.length
// 1 <= tops[i], bottoms[i] <= 6
//
// Runtime  2     ms   Beats  60.00%
// Memory   13.69 MB   Beats  50.00%
//
int minDominoRotations(int* tops, int topsSize, int* bottoms, int bottomsSize) {
  int  TopsValue[7] = {0};
  int  BottomsValue[7] = {0};
  int  AllValue[7] = {0};
  int  Index;
  int  MaxIndex;
  bool FromTop;
  int  Cnt;

  for (Index = 0; Index < topsSize; Index++) {
    TopsValue[tops[Index]]++;
    BottomsValue[bottoms[Index]]++;
  }

  MaxIndex = -1;
  for (Index = 1; Index < 7; Index++) {
    AllValue[Index] = TopsValue[Index] + BottomsValue[Index];
    if (AllValue[Index] >= topsSize) {
      MaxIndex = Index;
    }
  }

  if (MaxIndex == -1) {
    return -1;
  }
  Cnt = 0;
  FromTop = TopsValue[MaxIndex] >= BottomsValue[MaxIndex] ? true : false;
  if (!FromTop) {
    SWAP (tops, bottoms);
  }
  for (Index = 0; Index < topsSize; Index++) {
    if (tops[Index] ==  MaxIndex) {
      continue;
    }
    if (bottoms[Index] != MaxIndex) {
      Cnt = -1;
      break;
    }
    Cnt++;
  }

  return Cnt;
}

int
main (
  void
  )
{
  int Tops1[6] = {2,1,2,4,2,2};
  int Bottoms1[6] = {5,2,6,2,3,2};
  int Tops2[5] = {3,5,1,2,3};
  int Bottoms2[5] = {3,6,3,3,4};
  int Result;
  //
  // Example 1:
  //
  //
  // Input: tops = [2,1,2,4,2,2], bottoms = [5,2,6,2,3,2]
  // Output: 2
  // Explanation:
  // The first figure represents the dominoes as given by tops and bottoms: before we do any rotations.
  // If we rotate the second and fourth dominoes, we can make every value in the top row equal to 2, as indicated by the second figure.
  // Example 2:
  //
  // Input: tops = [3,5,1,2,3], bottoms = [3,6,3,3,4]
  // Output: -1
  // Explanation:
  // In this case, it is not possible to rotate the dominoes to make one row of values equal.
  //
  printf ("\n\n");

  Result = minDominoRotations (Tops1, sizeof(Tops1) / sizeof(int), Bottoms1, sizeof(Bottoms1) / sizeof(int));
  if (Result == 2) {
    printf ("The minDominoRotations is 2 and result is passed.\n");
  } else {
    printf ("The minDominoRotations expected value is 2 but the result is %d so it is failed.\n", Result);
  }

  Result = minDominoRotations (Tops2, sizeof(Tops2) / sizeof(int), Bottoms2, sizeof(Bottoms2) / sizeof(int));
  if (Result == -1) {
    printf ("The minDominoRotations is -1 and result is passed.\n");
  } else {
    printf ("The minDominoRotations expected value is -1 but the result is %d so it is failed.\n", Result);
  }

}