#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"
//
//You are given a positive integer num consisting only of digits 6 and 9.
//
//Return the maximum number you can get by changing at most one digit (6 becomes 9, and 9 becomes 6).
//
//Constraints:
//
//1 <= num <= 10^4
//num consists of only 6 and 9 digits.
//
//Runtime  0    ms   Beats  100.00%
//Memory   7.76 MB   Beats  93.52%
//
int maximum69Number (int num) {
  int  CurrentValue;
  int  AddValue;
  int  WorkNum;

  AddValue = 0;
  CurrentValue = 3;
  WorkNum = num;
  while (WorkNum > 0) {
    if (WorkNum % 10 == 6) {
      AddValue = CurrentValue;
    }
    CurrentValue *= 10;
    WorkNum /= 10;
  }

  return num + AddValue;
}

int
main (
  void
  )
{
  int Result;
  //
  // Example 1:
  //
  // Input: num = 9669
  // Output: 9969
  // Explanation:
  // Changing the first digit results in 6669.
  // Changing the second digit results in 9969.
  // Changing the third digit results in 9699.
  // Changing the fourth digit results in 9666.
  // The maximum number is 9969.
  // Example 2:
  //
  // Input: num = 9996
  // Output: 9999
  // Explanation: Changing the last digit 6 to 9 results in the maximum number.
  // Example 3:
  //
  // Input: num = 9999
  // Output: 9999
  // Explanation: It is better not to apply any change.
  //
  printf ("\n\n");


  Result = maximum69Number (9669);
  if (Result == 9969) {
    printf ("The test reuslt is passed and the maximum69Number (9669) is %d\n", Result);
  } else {
    printf ("The test reuslt is failed and expected is %d but the result is %d\n", 9969, Result);
  }

  Result = maximum69Number (9996);
  if (Result == 9999) {
    printf ("The test reuslt is passed and the maximum69Number (9999) is %d\n", Result);
  } else {
    printf ("The test reuslt is failed and expected is %d but the result is %d\n", 9999, Result);
  }


  Result = maximum69Number (9999);
  if (Result == 9999) {
    printf ("The test reuslt is passed and the maximum69Number (9999) is %d\n", Result);
  } else {
    printf ("The test reuslt is failed and expected is %d but the result is %d\n", 9999, Result);
  }


  return 0;
}