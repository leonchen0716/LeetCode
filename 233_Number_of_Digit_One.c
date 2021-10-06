#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
//
// Given an integer n, count the total number of digit 1 appearing in all non-negative integers less than or equal to n.
//
// Input: n = 13
// Output: 6
//
// Input: n = 0
// Output: 0
//
// Runtime: 0 ms
// Memory Usage: 5.6 MB
//
int countDigitOne(int n){
  //
  // 1      1                                                         [1, 9]
  // 11    10  11  12  13  14  15  16  17  18  19                     [10, 19]
  // 1      21                                                        [20, 29]
  // 1      31                                                        [30, 39]
  // 1      41                                                        [40, 49]
  // 1      51                                                        [50, 59]
  // 1      61                                                        [60, 69]
  // 1      71                                                        [70, 79]
  // 1      81                                                        [80, 89]
  // 1      91                                                        [90, 99]
  // 11    100  101  102  103  104  105  106  107  108  109           [100, 109]
  // 21    110  111  112  113  114  115  116  117  118  119           [110, 119]
  // 11    120  121  122  123  124  125  126  127  128  129           [120, 129]
  //
  // The idea is calculate the all of the digit 1 apears in ones digits, tens digits
  // hundreds digits.......
  // ex : 183
  // ones digits -> 19
  // tens digits -> 20
  // hundreds digits ->84
  // so the result is 104
  //
  // ex: 3017
  // ones digits      -> 302
  // tens digits      -> 308 =   (30 * 10) + 8
  // hundreds digits  -> 300 =   3 * 100
  // thousands digits -> 1000 =  1 * 1000
  // total is 302 + 308 + 300 + 1000 = 1910
  //
  // Note: the maximum value is 10^9 so we needn't use long long to prevent from overflow issue.
  //

  int Result;
  int Digits;
  int RemainingCount;

  Result         = 0;
  Digits         = 1;
  RemainingCount = 1;

  while (n > 0) {
    //
    // ones digits, tens, hundreds .......
    //
    Result += (n + 8) / 10 * Digits + (n % 10 == 1) * RemainingCount;
    RemainingCount += n % 10 * Digits;
    n /= 10;
    //
    // Workaround to prevent from overflow.
    //
    if (n != 0) {
      Digits *= 10;
    }
  }
  return Result;
}

int
main (
  void
  )
{
  printf ("countDigitOne is %d\n", countDigitOne (183));
  printf ("countDigitOne is %d\n", countDigitOne (3017));

}

