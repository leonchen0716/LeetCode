#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
long long value[32]= {0x00000001, 0x00000002, 0x00000004, 0x00000008, 0x00000010, 0x00000020, 0x00000040, 0x00000080, 0x00000100, 0x00000200, 0x00000400, 0x00000800,
             0x00001000, 0x00002000, 0x00004000, 0x00008000, 0x00010000, 0x00020000, 0x00040000, 0x00080000, 0x00100000, 0x00200000, 0x00400000, 0x00800000,
            0x01000000, 0x02000000, 0x04000000, 0x08000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000};
long long dp[32] = {0};

//
// 1. Need handle special case -2147483648 / -1. The result will be 2147483647.
// 2. For -2147483648, it cannot cast to 2147483648. The int range is -2147483648 to
//    2147483647. Use long long to store the int value to prevent from this issue.
//
int divide2(int dividend, int divisor){
  bool         Positive;
  int          Index;
  int          MaxIndex;
  long long    Result;
  long long    DividendValue;
  long long    Dividendlong;
  long long    Divisorlong;

  if (dividend == 0) {
    return 0;
  }
  if(divisor == 0 || (dividend == INT_MIN && divisor == -1)) {
    return INT_MAX;
  }
  Positive = true;
  if ((dividend > 0 && divisor < 0) || (dividend < 0 && divisor > 0)) {
    Positive = false;
  }
  Dividendlong = dividend > 0 ? dividend : -((long long)dividend);
  Divisorlong = divisor > 0 ? divisor : -((long long)divisor);
  dp[0] = Divisorlong;
  for (Index = 1; Index < 32; Index++) {
    dp[Index] = dp[Index - 1] + dp[Index - 1];
    if (dp[Index] >  Dividendlong) {
      break;
    }
  }
  MaxIndex = Index - 1;
  Result = 0;
  DividendValue = 0;
  for (Index = MaxIndex; Index >= 0; Index--) {
    if (DividendValue <= Dividendlong && DividendValue + Divisorlong > Dividendlong) {
      return Positive ? Result : -Result;
    }
    if (DividendValue > Dividendlong) {
      Result -= value[Index];
      DividendValue -= dp[Index];
    } else {
      Result += value[Index];
      DividendValue += dp[Index];
    }
  }
  return Positive ? Result : -Result;
}
//
//  Runtime
//  Details
//  0ms
//  Beats 100.00%of users with C
//  Memory
//  Details
//  6.10MB
//  Beats 58.91%of users with C
//
int divide(int dividend, int divisor){
  unsigned long DividendLong;
  unsigned long DivisorLong;
  unsigned long Result;
  int Index;
  bool Positive;

  Result = 0;
  DividendLong = dividend < 0 ? -(unsigned long)dividend : (unsigned long)dividend;
  DivisorLong  = divisor < 0 ? -(unsigned long)divisor : (unsigned long)divisor;
  for (Index = 31; Index >= 0; Index--) {
    if (DivisorLong << Index > DividendLong) {
      continue;
    }
    DividendLong -= (DivisorLong << Index);
    Result |= (1U << Index);
  }
  Positive = true;
  if ((dividend > 0 && divisor < 0) || (dividend < 0 && divisor > 0)) {
    Positive = false;
  }
  if (Positive && Result > INT_MAX) {
    Result--;
  }
  return Positive ? Result : -Result;
}


main (
  void
  )
{

  printf ("10/3 The value is %d \n", divide (10, 3));
  printf ("7/-3 The value is %d \n", divide (7, -3));
  printf ("0/1 The value is %d \n", divide (0, 1));
  printf ("1/1 The value is %d \n", divide (1, 1));
  printf ("-7/3 The value is %d \n", divide (-7, 3));
  printf ("-9/3 The value is %d \n", divide (-9, 3));
  printf ("-2147483648/-1 The value is %d \n", divide (-2147483648, -1));
  printf ("-2147483648/2 The value is %d \n", divide (-2147483648, 2));
}