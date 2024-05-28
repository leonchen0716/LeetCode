#include <stdio.h>
#include <stdbool.h>

//
// Given an integer n, return the number of trailing zeroes in n!.
//
// Follow up: Could you write a solution that works in logarithmic time complexity?
//
// Input: n = 3
// Output: 0
// Explanation: 3! = 6, no trailing zero.
//
// Input: n = 5
// Output: 1
// Explanation: 5! = 120, one trailing zero.
//
// Input: n = 0
// Output: 0
//
// Runtime: 0 ms
// Memory Usage: 5.4 MB
//
int trailingZeroes(int n){
  int  Count;
  Count = 0;
  //
  //  first we add n/5.
  //  Wait, we are missing 5X5, 2X5X5..., so we add n/25 (why not count as two 5's for each ,
  //  because one is already counted in n/5).
  //  Wait, we are missing 5X5X5, 2X5X5X5..., so we add n/125.
  //  Thus, count = n/5 + n/25 + n/125 + ... + 0
  //
  while (n != 0) {
    Count += (n /= 5);
  }
  return Count;
}

main (
  void
  )
{

  printf ("Totla numer is %d\n", trailingZeroes (0));
  printf ("Totla numer is %d\n", trailingZeroes (3));
  printf ("Totla numer is %d\n", trailingZeroes (5));
  printf ("Totla numer is %d\n", trailingZeroes (10));

}


