#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

//
// A perfect number is a positive integer that is equal to the sum of its positive divisors,
// excluding the number itself. A divisor of an integer x is an integer that can divide x evenly.
//
// Given an integer n, return true if n is a perfect number, otherwise return false.
//
// Runtime: 0 ms
// Memory Usage: 5.5 MB
//
bool checkPerfectNumber(int num){
  double  Sqrt;
  int     Index;
  int     Sum;

  if (num == 1) {
    return false;
  }
  Sqrt = sqrt (num);
  Sum = 1;
  for (Index = 2; Index <= Sqrt; Index++) {
    if (num % Index == 0) {
      Sum += Index;
      if (Index != Sqrt) {
        Sum += num / Index;
      }
    }
  }
  return Sum == num;
}
//
// Example 1:
//
// Input: num = 28
// Output: true
// Explanation: 28 = 1 + 2 + 4 + 7 + 14
// 1, 2, 4, 7, and 14 are all divisors of 28.
// Example 2:
//
// Input: num = 7
// Output: false
//
main (
  void
  )
{
  printf ("Is 28 a  perfact number? %s\n", checkPerfectNumber (28) ? "True" : "False");
  printf ("Is 6 a   perfact number? %s\n",  checkPerfectNumber (6) ? "True" : "False");
  printf ("Is 7  a  perfact number? %s\n", checkPerfectNumber (7)  ? "True" :  "False");
}