#include <stdio.h>
#include <stdlib.h>
typedef char bool;
#define false 0
#define true 1


double myPow(double x, int n){
  double  Result;
  bool Negative;

  Result = 1;
  if (n == 0) {                                                   
    return Result;
  }
  Negative = n < 0 ? true : false;
  //
  // To prevent from changing negative to positive will cause
  // overflow. Add 1 for the INT_MIN case.
  //
  if (n == INT_MIN) {
    Result = Result * x;
    n += 1;
  } 
  n = Negative ? -n : n;
  
  //
  // using >> and & to reduce calculation times.
  //
  while (true) {
    if (n & 1) {
      Result *= x;
    }
    n >>= 1;
    if (n == 0) {
      break;
    }
    x *= x;
  }

  return Negative ? 1 / Result : Result;
}  
   
main (
  void
  )
{
  
  printf ("The result is %lf\n", myPow (2.00000, 10));
  printf ("The result is %lf\n", myPow (2.10000, 3));
  printf ("The result is %lf\n", myPow (2.00000, -2));
}