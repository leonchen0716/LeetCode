#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
//
// Given an integer n, return the nth digit of the infinite integer sequence [
// 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, ...].
//
// Runtime: 0 ms
// Memory Usage: 5.7 MB
//
int findNthDigit(int n){
  int          Digits;
  long long    Base;
  long long    Total;
  int          Number;
  int          Offset;

  //
  // Using n is 300 as example
  // 1st loop, 300 - 9 = 291
  // 2nd loop, 291 - (90 * 2) = 111
  // exit loop because 111 < 180
  // digits is 3 now,
  // (111 - 1) / 3 = 36
  // (111 - 1) % 3= 2
  // The digit is the 3rd digit in number 136 so it will be 6.
  // Therefore the offset is 0 and the result is 136 % 10 = 6
  //
  Digits = 1;
  Total  = 9;
  Base   = 1;
  while (n > Total) {
    n -= Total;
    Base *= 10;
    Total = 9 * Base * ++Digits;
  }
//  printf ("Base is %lld, n is %d and Digits is %d\n", Base, n, Digits);
  Number = Base + (n - 1) / Digits;
//  printf ("The number is %d\n", Number);
	Offset = Digits - 1 - (n - 1) % Digits;
//  printf ("Offset is %d\n", Offset);
	while(Offset-- > 0) {
		Number /= 10;
	}
	return Number % 10;
}
//
// Example 1:
//
// Input: n = 3
// Output: 3
// Example 2:
//
// Input: n = 11
// Output: 0
// Explanation: The 11th digit of the sequence 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, ... is a 0, which is part of the number 10.
//
void
main (
  void
  )
{
  printf ("The findNthDigit is %d\n", findNthDigit (3));
  printf ("The findNthDigit is %d\n", findNthDigit (10));
  printf ("The findNthDigit is %d\n", findNthDigit (300));
  printf ("The findNthDigit is %d\n", findNthDigit (0x7FFFFFFF));
}



