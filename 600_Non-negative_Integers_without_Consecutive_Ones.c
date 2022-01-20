#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
//
// Given a positive integer n, return the number of the integers in
// the range [0, n] whose binary representations do not contain
// consecutive ones.
//
// Runtime: 0 ms
// Memory Usage: 5.4 MB
//
int findIntegers(int n){
  unsigned int  Num;
  int           Msb;
  int           Bits[32];
  int           Zero[32];
  int           One[32];
  int           Res;
  int           Index;

  //
  // Overall:
  // Refer to the solution from https://leetcode.com/problems/non-negative-integers-without-consecutive-ones/discuss/103749/Java-Solution-DP
  //
  Num = (unsigned int) n;
  Msb = 0;
  while (Num != 0) {
    Bits[Msb++] = Num & 1;
    Num >>= 1;
  }
  //
  // Refer to https://www.geeksforgeeks.org/count-number-binary-strings-without-consecutive-1s/
  //
  Zero[0] =1;
  One[0] = 1;
  for (Index = 1; Index < Msb; Index++) {
    One[Index]  = Zero[Index -1];
    Zero[Index] = Zero[Index -1] + One[Index - 1];
  }
  Res = Zero[Index -1] + One[Index -1];
  //
  // if bit[i] == 1
  // if bit[i + 1] == 0, there's no solutions in res that is larger than num, we go further into smaller bit and subtract.
  // if bit[i + 1] == 1, we know in those res solutions it won't have any consecutive ones. when bit[i + 1] == 1,
  // in one[i + 1], the i-th bit in valid solutions must be 0, which are all smaller than 'num', we don't need to check
  // smaller bits and subtract, so we break form the loop.
  // if bit[i] == 0
  // if bit[i + 1] == 1, there's no solutions in res that is larger than num, we go further into smaller bit and subtract.
  // if bit[i + 1] == 0, we know zero[i + 1] includes solutions of i-th == 0 (00***) and i-th bit == 1 (01***), we know
  // the i-th bit of num is 0, so we need to subtract all the 01*** solutions because it is larger than num. Therefore, one[i]
  // is subtracted from res.
  //
  for (Index = Msb - 2; Index >= 0; Index--) {
    if (Bits[Index] == 1 && Bits[Index + 1] == 1) {
      break;
    }
    if (Bits[Index] == 0 && Bits[Index + 1] == 0) {
      Res -= One[Index];
    }
  }
  return Res;
}
//
// Example 1:
//
// Input: n = 5
// Output: 5
// Explanation:
// Here are the non-negative integers <= 5 with their corresponding binary representations:
// 0 : 0
// 1 : 1
// 2 : 10
// 3 : 11
// 4 : 100
// 5 : 101
// Among them, only integer 3 disobeys the rule (two consecutive ones) and the other 5 satisfy the rule.
// Example 2:
//
// Input: n = 1
// Output: 2
//
void
main (
  void
  )
{
  printf ("findIntegers is %d\n", findIntegers (5));
  printf ("findIntegers is %d\n", findIntegers (1));

}
