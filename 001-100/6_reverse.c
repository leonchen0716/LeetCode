#include <stdio.h>


int reverse(int x){
  int Remainder;
  long long Value; // use long long to make the value is large enough.

  Value = 0;

  while (1) {
    Remainder = x % 10;
    Value += Remainder;
    x = x / 10;
    if (x == 0) {
      break;
    }
    Value *= 10;
  }
  //
  // Need check overflow to prevent from the value larger than 2^31 -1 or smaller than
  // -2^31.
  //
  if (Value > 0x7FFFFFFF || Value < -0x80000000ll) {
    return 0;
  }
  return (int) Value;
}

int
main (
  void
  )
{
  int Value1 = 123;
  int Value2 = -123;
  int Value3 = 120;
  int Value4 = 0;
  int Value5 = 964632435;
  int Value6 = 1534236469;
  printf ("The Value1 is %d\n", reverse (Value1));
  printf ("The Value2 is %d\n", reverse (Value2));
  printf ("The Value3 is %d\n", reverse (Value3));
  printf ("The Value4 is %d\n", reverse (Value4));
  printf ("The Value5 is %d\n", reverse (Value5));
  printf ("The Value6 is %d\n", reverse (Value6));
  return 0;
}