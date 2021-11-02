#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

//
//Runtime: 4 ms
//Memory Usage: 5.7 MB
//
bool isPowerOfFour(int n){

  if (n < 1) {
    return false;
  }

  while (n > 1) {
    if (n & 3) {
      return false;
    }
    n >>= 2;
  }
  return true;

}

void
main (
  void
  )
{
  //
  //Input: n = 16
  //Output: true
  //Example 2:
  //
  //Input: n = 5
  //Output: false
  //Example 3:
  //
  //Input: n = 1
  //Output: true
  //

  printf ("the result is %d\n",  isPowerOfFour (16));
  printf ("the result is %d\n",  isPowerOfFour (5));
  printf ("the result is %d\n",  isPowerOfFour (1));
  printf ("the result is %d\n",  isPowerOfFour (64));
  printf ("the result is %d\n",  isPowerOfFour (32));

}




