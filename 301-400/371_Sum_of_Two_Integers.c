#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
//
// Given two integers a and b, return the sum of the two
// integers without using the operators + and -.
//
// Runtime: 0 ms
// Memory Usage: 5.7 MB
//
int getSum(int a, int b){
  int  Result;

  Result = a;
  while (b != 0) {
    Result = a ^ b;
    //
    // using unsigned to prevent form runtime error as below:
    // Line 10: Char 32: runtime error: left shift of 1073741824 by 1 places cannot be represented in type 'int' [solution
    //
    b = ((unsigned)(a & b)) << 1;
    a = Result;
  }
  return Result;
}
//
// Example 1:
//
// Input: a = 1, b = 2
// Output: 3
// Example 2:
//
// Input: a = 2, b = 3
// Output: 5
//
void
main (
  void
  )
{
  printf ("the getSum (2, 3) is %d\n", getSum (2, 3));
  printf ("the getSum (1, 2) is %d\n", getSum (1, 2));
  printf ("the getSum (-3, 5) is %d\n", getSum (-3, 5));
  printf ("the getSum (-3, -5) is %d\n", getSum (-3, -5));
}



