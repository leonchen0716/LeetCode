#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))
//
// Our hero Teemo is attacking an enemy Ashe with poison attacks! When Teemo attacks Ashe, Ashe gets
// poisoned for a exactly duration seconds. More formally, an attack at second t will mean Ashe is
// poisoned during the inclusive time interval [t, t + duration - 1]. If Teemo attacks again before
// the poison effect ends, the timer for it is reset, and the poison effect will end duration
// seconds after the new attack.
//
// You are given a non-decreasing integer array timeSeries, where timeSeries[i] denotes that Teemo
// attacks Ashe at second timeSeries[i], and an integer duration.
//
// Return the total number of seconds that Ashe is poisoned.
//
// Runtime: 32 ms
// Memory Usage: 7.2 MB
//
int findPoisonedDuration(int* timeSeries, int timeSeriesSize, int duration){
  int   Index;
  int   Total;

  Total = 0;
  for (Index = 1; Index < timeSeriesSize; Index++) {
    Total += MIN (duration, timeSeries[Index] - timeSeries[Index - 1]);
  }
  Total += duration;
  return Total;
}
//
// Example 1:
//
// Input: timeSeries = [1,4], duration = 2
// Output: 4
// Explanation: Teemo's attacks on Ashe go as follows:
// - At second 1, Teemo attacks, and Ashe is poisoned for seconds 1 and 2.
// - At second 4, Teemo attacks, and Ashe is poisoned for seconds 4 and 5.
// Ashe is poisoned for seconds 1, 2, 4, and 5, which is 4 seconds in total.
// Example 2:
//
// Input: timeSeries = [1,2], duration = 2
// Output: 3
// Explanation: Teemo's attacks on Ashe go as follows:
// - At second 1, Teemo attacks, and Ashe is poisoned for seconds 1 and 2.
// - At second 2 however, Teemo attacks again and resets the poison timer. Ashe is poisoned for seconds 2 and 3.
// Ashe is poisoned for seconds 1, 2, and 3, which is 3 seconds in total.
//
void
main (
  void
  )
{
  int Nums1[2] = {1, 4};
  int Nums2[2] = {1, 2};

  printf ("The findPoisonedDuration is %d\n", findPoisonedDuration (Nums1, 2, 2));
  printf ("The findPoisonedDuration is %d\n", findPoisonedDuration (Nums2, 2, 2));



}



