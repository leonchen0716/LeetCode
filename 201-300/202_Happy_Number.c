#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

#if 0
//
// Write an algorithm to determine if a number n is happy.
//
// A happy number is a number defined by the following process:
//
// Starting with any positive integer, replace the number by the sum of the squares of its digits.
// Repeat the process until the number equals 1 (where it will stay), or it loops endlessly in
// a cycle which does not include 1.
// Those numbers for which this process ends in 1 are happy.
// Return true if n is a happy number, and false if not.
//
// Input: n = 19
// Output: true
// Explanation:
// 12 + 92 = 82
// 82 + 22 = 68
// 62 + 82 = 100
// 12 + 02 + 02 = 1
//
// Input: n = 2
// Output: false
//
//
// 2^31 - 1 = 2,147,483,649
// 9^2 = 81. 81 * 9 = 729 + 3^2 = 738
// Therefore, we can have a memory to store them
// Any one value apears more than once, it should not be happy.
// if it is 1 and than it is happy.
//
// Runtime: 0 ms
// Memory Usage: 5.5 MB
//
bool isHappy(int n){
  int  Record[750] = {0};
  int Current;
  int Result;

  Current = n;
  Result  = n;
  while (Result != 1) {
    Current = Result;
    Result  = 0;
    while (Current != 0) {
      Result += (Current % 10) * (Current % 10);
      Current /= 10;
    }
    Record[Result]++;
    if (Record[Result] == 2) {
      return false;
    }
  }
  return true;
}
#endif

#if 1
int GetValue (int n) {
  int  Result;

  Result = 0;
  while (n != 0) {
    Result += (n % 10) * (n % 10);
    n /= 10;
  }
  return Result;
}
//
// Write an algorithm to determine if a number n is happy.
//
// A happy number is a number defined by the following process:
//
// Starting with any positive integer, replace the number by the sum of the squares of its digits.
// Repeat the process until the number equals 1 (where it will stay), or it loops endlessly in
// a cycle which does not include 1.
// Those numbers for which this process ends in 1 are happy.
// Return true if n is a happy number, and false if not.
//
// Input: n = 19
// Output: true
// Explanation:
// 12 + 92 = 82
// 82 + 22 = 68
// 62 + 82 = 100
// 12 + 02 + 02 = 1
//
// Input: n = 2
// Output: false
//
//
// 2^31 - 1 = 2,147,483,649
// 9^2 = 81. 81 * 9 = 729 + 3^2 = 738
// Therefore, we can have a memory to store them
// Any one value apears more than once, it should not be happy.
// if it is 1 and than it is happy.
//
// Runtime: 0 ms
// Memory Usage: 5.5 MB
//
bool isHappy(int n){
  //
  // This problem can be resolved by using floyd cycle detection algorithm.
  //
  int  Fast;
  int  Slow;

  Fast = n;
  Slow = n;
  do {
    Slow = GetValue (Slow);
    Fast = GetValue (Fast);
    Fast = GetValue (Fast);
  } while (Fast != Slow);

  return (bool)(Fast == 1);
}
#endif


void
main (
  void
  )
{
  printf ("Is happy ? %s\n", isHappy (19) ? "True" : "False");
  printf ("Is happy ? %s\n", isHappy (2) ? "True" : "False");

}