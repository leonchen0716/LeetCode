#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"
//
// Given an integer array arr, return true if there are three consecutive odd
// numbers in the array. Otherwise, return false.
//
// Constraints:
//
// 1 <= arr.length <= 1000
// 1 <= arr[i] <= 1000
//
// Runtime  0      ms  Beats   100.00%
// Memory   7.91   MB  Beats   61.97%
//
bool threeConsecutiveOdds(int* arr, int arrSize) {
  int   Index;
  int   OddsNum;

  OddsNum = 0;
  for (Index = 0; Index < arrSize; Index++) {
    if ((arr[Index] & 1) == 1) {
      OddsNum++;
      if (OddsNum == 3) {
        return true;
      }
    } else {
      OddsNum = 0;
    }
  }

  return false;
}

int
main (
  void
  )
{
  int        Logs1[] = {2,6,4,1};
  int        Logs2[] = {1,2,34,3,4,5,7,23,12};
  bool       Result;
  //
  // Example 1:
  //
  // Input: arr = [2,6,4,1]
  // Output: false
  // Explanation: There are no three consecutive odds.
  // Example 2:
  //
  // Input: arr = [1,2,34,3,4,5,7,23,12]
  // Output: true
  // Explanation: [5,7,23] are three consecutive odds.
  //
  printf ("\n\n");


  Result = threeConsecutiveOdds (Logs1, sizeof(Logs1) / sizeof(int));
  if (!Result) {
    printf ("The threeConsecutiveOdds is false and result is passed.\n");
  } else {
    printf ("The threeConsecutiveOdds expected value is false but the result is true so it is failed.\n");
  }

  Result = threeConsecutiveOdds (Logs2, sizeof(Logs2) / sizeof(int));
  if (Result) {
    printf ("The threeConsecutiveOdds is true and result is passed.\n");
  } else {
    printf ("The threeConsecutiveOdds expected value is true but the result is false so it is failed.\n");
  }

}