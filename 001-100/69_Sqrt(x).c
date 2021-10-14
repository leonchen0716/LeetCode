#include <stdio.h>
#include <stdLib.h>
#include <stdbool.h>


//
// Given a non-negative integer x, compute and return the square root of x.
//
// Since the return type is an integer, the decimal digits are truncated, and only the integer part of the result is returned.
//
// Note: You are not allowed to use any built-in exponent function or operator, such as pow(x, 0.5) or x ** 0.5.
//
// Input: x = 4
// Output: 2
//
// Input: x = 8
// Output: 2
// Explanation: The square root of 8 is 2.82842..., and since the decimal part is truncated, 2 is returned.
//
//int mySqrt(int x){
//  int  Left;
//  int  Right;
//  long long  Mid;
//  long long  xLong;
//
//
//  Left = 0;
//  Right = x;
//  xLong = x;
//
//  while(Left <= Right) {
//    Mid = (Left + Right) / 2;
//    if(Mid * Mid == xLong) {
//      return Mid;
//    }
//    if(Mid * Mid < xLong) {
//      Left = Mid + 1;
//    } else {
//      Right = Mid - 1;
//    }
//  }
//  return Right;
//}

//
// Given a non-negative integer x, compute and return the square root of x.
//
// Since the return type is an integer, the decimal digits are truncated, and only the integer part of the result is returned.
//
// Note: You are not allowed to use any built-in exponent function or operator, such as pow(x, 0.5) or x ** 0.5.
//
// Input: x = 4
// Output: 2
//
// Input: x = 8
// Output: 2
// Explanation: The square root of 8 is 2.82842..., and since the decimal part is truncated, 2 is returned.
//
int mySqrt(int x){
  int  Left;
  int  Right;
  int  Mid;

  if (x <= 1) {
    return x;
  }

  //
  // Try to not use long long for this case and also can prevent from overflow.
  // should chnage to use / not * than we can use int
  //
  Left = 0;
  Right = x;
  while(Left <= Right) {
    Mid = (Left + Right) / 2;
    if (x / Mid < Mid) {
      Right = Mid - 1;
    } else if (Mid * Mid == x) {
      return Mid;
    } else {
      Left = Mid + 1;
    }
  }
  return Right;
}


void
main (
  void
  )
{
  printf ("%d\n", mySqrt (1));
  printf ("%d\n", mySqrt (2));
  printf ("%d\n", mySqrt (4));
  printf ("%d\n", mySqrt (8));
  printf ("%d\n", mySqrt (9));
  printf ("%d\n", mySqrt (0));
  printf ("%d\n", mySqrt (25));
  printf ("%d\n", mySqrt (145));
  printf ("%d\n", mySqrt (INT_MAX));
  printf ("size of long is %d and sizeof long long is %d and size of int is %d\n", sizeof (long), sizeof (long long), sizeof (int));
}