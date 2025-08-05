#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

//
// You are given two arrays of integers, fruits and baskets, each of length n, where fruits[i] represents the
// quantity of the ith type of fruit, and baskets[j] represents the capacity of the jth basket.
//
// From left to right, place the fruits according to these rules:
//
// Each fruit type must be placed in the leftmost available basket with a capacity greater than or equal to the
// quantity of that fruit type.
// Each basket can hold only one type of fruit.
// If a fruit type cannot be placed in any basket, it remains unplaced.
// Return the number of fruit types that remain unplaced after all possible allocations are made.
//
// Constraints:
//
// n == fruits.length == baskets.length
// 1 <= n <= 100
// 1 <= fruits[i], baskets[i] <= 1000
//
int numOfUnplacedFruits(int* fruits, int fruitsSize, int* baskets, int basketsSize) {
  bool   *Record;
  int   BIndex;
  int   FIndex;
  int   Cnt ;

  Record = calloc (fruitsSize, sizeof (bool));

  Cnt = fruitsSize;
  for (FIndex = 0; FIndex < fruitsSize; FIndex++) {
    for (BIndex = 0; BIndex < basketsSize; BIndex++) {
      if (!Record[BIndex] && baskets[BIndex] >= fruits[FIndex]) {
        Cnt--;
        Record[BIndex] = true;
        break;
      }
    }
  }
  free (Record);
  return Cnt;
}

int
main (
  void
  )
{
  int  fruits1[]  = {4,2,5};
  int  baskets1[] = {3,5,4};
  int  fruits2[]  = {3,6,1};
  int  baskets2[] = {6,4,7};
  int  Result;
  //
  // Example 1:
  //
  // Input: fruits = [4,2,5], baskets = [3,5,4]
  //
  // Output: 1
  //
  // Explanation:
  //
  // fruits[0] = 4 is placed in baskets[1] = 5.
  // fruits[1] = 2 is placed in baskets[0] = 3.
  // fruits[2] = 5 cannot be placed in baskets[2] = 4.
  // Since one fruit type remains unplaced, we return 1.
  //
  // Example 2:
  //
  // Input: fruits = [3,6,1], baskets = [6,4,7]
  //
  // Output: 0
  //
  // Explanation:
  //
  // fruits[0] = 3 is placed in baskets[0] = 6.
  // fruits[1] = 6 cannot be placed in baskets[1] = 4 (insufficient capacity) but can be placed in the next available basket, baskets[2] = 7.
  // fruits[2] = 1 is placed in baskets[1] = 4.
  // Since all fruits are successfully placed, we return 0.
  //
  printf ("\n\n");




  Result = numOfUnplacedFruits (fruits1, sizeof (fruits1) / sizeof (int), baskets1, sizeof (baskets1) / sizeof (int));
  if (Result == 1) {
    printf ("The test reuslt is passed and the result is %d.\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 1, Result);
  }

  Result = numOfUnplacedFruits (fruits2, sizeof (fruits2) / sizeof (int), baskets2, sizeof (baskets2) / sizeof (int));
  if (Result == 0) {
    printf ("The test reuslt is passed and the result is %d.\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 0, Result);
  }

  return 0;
}