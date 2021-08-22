#include <stdio.h>
#include <stdLib.h>
#include <stdbool.h>

//
//You are climbing a staircase. It takes n steps to reach the top.
//
//Each time you can either climb 1 or 2 steps. In how many distinct ways can you climb to the top?
//Input: n = 3
//Output: 3
//Explanation: There are three ways to climb to the top.
//1. 1 step + 1 step + 1 step
//2. 1 step + 2 steps
//3. 2 steps + 1 step
//
// Note: The interesting part is the result is same with Fibonacci numbers
//
// 1 -> 1
// 2 -> 2
// 3 -> 3
// 4 -> 5
// 5 -> 8
// 6 -> 13
// 7 -> 21
// Reust n = resut (n-1) + result (n-2);
//
int climbStairs(int n){
  int First;
  int Second;
  int Result;
  int Index;

  if (n <= 2) {
    return n;
  }
  First  = 1;
  Second = 2;
  for (Index = 2; Index < n; Index++) {
    Result = First + Second;
    First = Second;
    Second = Result;
  }
  return Result;
}


void
main (
  void
  )
{
  printf ("%d\n", climbStairs (1));
  printf ("%d\n", climbStairs (2));
  printf ("%d\n", climbStairs (3));
  printf ("%d\n", climbStairs (4));
  printf ("%d\n", climbStairs (5));
  printf ("%d\n", climbStairs (6));
}