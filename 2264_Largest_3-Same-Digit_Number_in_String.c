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
// You are given a string num representing a large integer. An integer is good if it meets the following conditions:
//
// It is a substring of num with length 3.
// It consists of only one unique digit.
// Return the maximum good integer as a string or an empty string "" if no such integer exists.
//
// Note:
//
// A substring is a contiguous sequence of characters within a string.
// There may be leading zeroes in num or a good integer.
//
// Constraints:
//
// 3 <= num.length <= 1000
// num only consists of digits.
//
// Runtime  0    ms  Beats  100.00%
// Memory   8.25 MB  Beats  5.08%
//
char* largestGoodInteger(char* num) {
  char *Result;
  char Cur;
  int  Index;

  Cur = 0;
  Result = calloc (4, sizeof (char));
  for (Index = 1; num[Index + 1] != 0; Index++) {
    if (num[Index - 1] == num[Index] && num[Index] == num[Index + 1]) {
      if (Cur < num[Index]) {
        Cur = num[Index];
      }
    }
  }
  if (Cur != 0) {
    for (Index = 0; Index < 3; Index ++) {
      Result[Index] = Cur;
    }
  }
  return Result;

}

int
main (
  void
  )
{
  char *Result;
  //
  // Example 1:
  //
  // Input: num = "6777133339"
  // Output: "777"
  // Explanation: There are two distinct good integers: "777" and "333".
  // "777" is the largest, so we return "777".
  // Example 2:
  //
  // Input: num = "2300019"
  // Output: "000"
  // Explanation: "000" is the only good integer.
  // Example 3:
  //
  // Input: num = "42352338"
  // Output: ""
  // Explanation: No substring of length 3 consists of only one unique digit. Therefore, there are no good integers.
  //
  printf ("\n\n");


  Result = largestGoodInteger ("6777133339");
  if (strcmp ("777", Result) == 0) {
    printf ("The test reuslt is passed and the result is %s\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %s but the result is %s\n", "777", Result);
  }

  Result = largestGoodInteger ("2300019");
  if (strcmp ("000", Result) == 0) {
    printf ("The test reuslt is passed and the result is %s\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %s but the result is %s\n", "000", Result);
  }

  Result = largestGoodInteger ("42352338");
  if (strcmp ("", Result) == 0) {
    printf ("The test reuslt is passed and the result is %s\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %s but the result is %s\n", "", Result);
  }

  return 0;
}