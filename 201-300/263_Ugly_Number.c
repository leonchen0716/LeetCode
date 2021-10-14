#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"
//
// An ugly number is a positive integer whose prime factors are limited to 2, 3, and 5.
//
// Given an integer n, return true if n is an ugly number.
//
// Input: n = 6
// Output: true
// Explanation: 6 = 2 กั 3
//
// Input: n = 8
// Output: true
// Explanation: 8 = 2 กั 2 กั 2
//
// Input: n = 14
// Output: false
// Explanation: 14 is not ugly since it includes the prime factor 7.
//
// Input: n = 1
// Output: true
// Explanation: 1 has no prime factors, therefore all of its prime factors are limited to 2, 3, and 5.
//
// Runtime: 4 ms
// Memory Usage: 5.7 MB
//
bool isUgly(int n){

  //
  // if a number can olny use value "/" 2, 3 or 5 to get 1. than it is a ugly value.
  // if it % 2 and % 3 and % 5 is not 0, then it is false.
  // negative and 0 must be flase so we can return false directly.
  //
  if (n < 1) {
    return false;
  }
  while (n != 1) {
    if (n % 2 == 0) {
      n /= 2;
    } else if (n % 3 == 0) {
      n /= 3;
    } else if (n % 5 == 0) {
      n /= 5;
    } else {
      return false;
    }
  }
  return true;
}

int
main (
  void
  )
{
  printf ("Is ugly ? %d\n", isUgly(6));
  printf ("Is ugly ? %d\n", isUgly(8));
  printf ("Is ugly ? %d\n", isUgly(14));
  printf ("Is ugly ? %d\n", isUgly(1));
  printf ("Is ugly ? %d\n", isUgly(-6));

}



