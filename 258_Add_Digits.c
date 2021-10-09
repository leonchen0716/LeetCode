#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

//
// Given an integer num, repeatedly add all its digits until the
// result has only one digit, and return it.
//
// Input: num = 38
// Output: 2
// Explanation: The process is
// 38 --> 3 + 8 --> 11
// 11 --> 1 + 1 --> 2
// Since 2 has only one digit, return it.
//
// Input: num = 0
// Output: 0
//
// Runtime: 0 ms
// Memory Usage: 5.6 MB
//
int addDigits(int num){
  int Result;

  //
  // Using Result is whether one digit, if the value is <= 9, it is one digit.
  // if value is larger than 9, we need add digit again.
  // In the first step, we set result to 10 (larger than 9) to make it can enter
  // loop.
  // Once we get the result, if result is not larger than 9, it is result.
  // Otherwise, use tee result as num to re add digits again. until the value is
  // <= 9
  //
  Result = 10;
  while (Result > 9) {
    Result = 0;
    while (num != 0) {
      Result += num % 10;
      num /= 10;
    }
    num = Result;
  }
  return Result;
}

int
main (
  void
  )
{
  printf ("The result is %d\n", addDigits (38));
  printf ("The result is %d\n", addDigits (1234158));
  printf ("The result is %d\n", addDigits (19));
}



