#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

//
// Great Common Factor function.
//
int Gcd (int  A, int B) {
  int  Remainder;

  while (B != 0) {
    Remainder = A % B;
    A = B;
    B = Remainder;
  }
  return A;
}
//
//You are given two jugs with capacities jug1Capacity and jug2Capacity liters. There is an infinite
//amount of water supply available. Determine whether it is possible to measure exactly targetCapacity
//liters using these two jugs.
//
//If targetCapacity liters of water are measurable, you must have targetCapacity liters of water contained
//  within one or both buckets by the end.
//
//Operations allowed:
//
//Fill any of the jugs with water.
//Empty any of the jugs.
//Pour water from one jug into another till the other jug is completely full, or the first jug itself is empty.
//
//Runtime: 0 ms
//Memory Usage: 5.6 MB
//
bool canMeasureWater(int jug1Capacity, int jug2Capacity, int targetCapacity){

  if (jug1Capacity + jug2Capacity >= targetCapacity && targetCapacity % Gcd (jug1Capacity, jug2Capacity) == 0) {
    return true;
  }
  return false;
}
//
// Example 1:
//
// Input: jug1Capacity = 3, jug2Capacity = 5, targetCapacity = 4
// Output: true
// Explanation: The famous Die Hard example
// Example 2:
//
// Input: jug1Capacity = 2, jug2Capacity = 6, targetCapacity = 5
// Output: false
// Example 3:
//
// Input: jug1Capacity = 1, jug2Capacity = 2, targetCapacity = 3
// Output: true
//
void
main (
  void
  )
{
  printf (" canMeasureWater (3, 5, 4) or not %d\n", canMeasureWater (3, 5, 4));
  printf (" canMeasureWater (2, 6, 5) or not %d\n", canMeasureWater (2, 6, 5));
  printf (" canMeasureWater (1, 2, 3) or not %d\n", canMeasureWater (1, 2, 3));

  printf ("Gcd (2, 6) is %d\n", Gcd (2, 6));
}




