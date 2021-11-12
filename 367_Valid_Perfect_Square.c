#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
//
// Given a positive integer num, write a function which returns True if num is a perfect square else False.
//
// Follow up: Do not use any built-in library function such as sqrt.
//
//Runtime: 0 ms
//Memory Usage: 5.3 MB
//
bool isPerfectSquare(int num){
  int  Left;
  int  Right;
  int  Mid;

  if (num == 1) {
    return true;
  }
  //
  // same with 69_Sqrt(x).c so use the solutiont directly.
  //
  //
  // Try to not use long long for this case and also can prevent from overflow.
  // should chnage to use / not * than we can use int
  //
  Left = 0;
  Right = num;
  while(Left <= Right) {
    Mid = (Left + Right) / 2;
    if (num / Mid < Mid) {
      Right = Mid - 1;
    } else if (Mid * Mid == num) {
      return true;
    } else {
      Left = Mid + 1;
    }
  }
  return false;
}
//
// Example 1:
//
// Input: num = 16
// Output: true
// Example 2:
//
// Input: num = 14
// Output: false
//
void
main (
  void
  )
{
  printf ("Is perfect square? %d\n", isPerfectSquare (16));
  printf ("Is perfect square? %d\n", isPerfectSquare (14));
  printf ("Is perfect square? %d\n", isPerfectSquare (1));
  printf ("Is perfect square? %d\n", isPerfectSquare (144));
  printf ("Is perfect square? %d\n", isPerfectSquare (145));
  printf ("Is perfect square? %d\n", isPerfectSquare (0x7FFFFFFF));
}



