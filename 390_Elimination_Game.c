#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

#if 0

int LeftToRight (int n);
int RightToLeft (int n);

int RightToLeft (int n) {
  if (n <= 2) {
    return 1;
  }
  //
  // When n is odd:
  // R(1234567) = L(246) = L(123)*2
  //
  // When n is even:
  // R(123456) = L(135) = L(123)*2 - 1
  //
  if (n % 2 == 0) {
    return LeftToRight (n / 2) * 2 - 1;
  }
  return LeftToRight (n / 2) * 2;
}


int LeftToRight (int n) {
  if (n <= 2) {
    return n;
  }
  //
  // When n is odd:
  // L(1234567) = R(246) = R(123)*2
  //
  // When n is even:
  // L(123456) = R(246) = R(123)*2
  //
  return RightToLeft (n / 2) * 2;
}

//
// You have a list arr of all integers in the range [1, n] sorted in a strictly increasing order.
// Apply the following algorithm on arr:
//
// Starting from left to right, remove the first number and every other number afterward until you
// reach the end of the list.
// Repeat the previous step again, but this time from right to left, remove the rightmost number and
// every other number from the remaining numbers.
// Keep repeating the steps again, alternating left to right and right to left, until a single number remains.
// Given the integer n, return the last number that remains in arr.
//
// Runtime: 4 ms
// Memory Usage: 5.7 MB
//
int lastRemaining(int n){
  //
  // When n is odd:
  // L(1234567) = R(246) = R(123)*2
  // R(1234567) = L(246) = L(123)*2
  //
  // When n is even:
  // L(123456) = R(246) = R(123)*2
  // R(123456) = L(135) = L(123)*2 - 1
  //
  //
  return LeftToRight (n);
}
#endif
//
// For loop solution and refer to https://leetcode.com/problems/elimination-game/discuss/87119/JAVA%3A-Easiest-solution-O(logN)-with-explanation
//
// Runtime: 0 ms
// Memory Usage: 5.6 MB
//
int lastRemaining(int n){
  //
  //My idea is to update and record head in each turn. when the total number becomes 1, head is the only number left.
  //
  //When will head be updated?
  //
  //if we move from left
  //if we move from right and the total remaining number % 2 == 1
  //like 2 4 6 8 10, we move from 10, we will take out 10, 6 and 2, head is deleted and move to 4
  //like 2 4 6 8 10 12, we move from 12, we will take out 12, 8, 4, head is still remaining 2
  //then we find a rule to update our head.
  //
  //example:
  //1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24
  //
  //Let us start with head = 1, left = true, step = 1 (times 2 each turn), remaining = n(24)
  //
  //we first move from left, we definitely need to move head to next position. (head = head + step)
  //So after first loop we will have:
  //1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24 - > 2 4 6 8 10 12 14 16 18 20 22 24
  //head = 2, left = false, step = 1 * 2 = 2, remaining = remaining / 2 = 12
  //
  //second loop, we move from right, in what situation we need to move head?
  //only if the remaining % 2 == 1, in this case we have 12 % 2 == 0, we don't touch head.
  //so after this second loop we will have:
  //2 4 6 8 10 12 14 16 18 20 22 24 - > 2 6 10 14 18 22
  //head = 2, left = true, step = 2 * 2 = 4, remaining = remaining / 2 = 6
  //
  //third loop, we move from left, move head to next position
  //after third loop we will have:
  //2 6 10 14 18 22 - > 6 14 22
  //head = 6, left = false, step = 4 * 2 = 8, remaining = remaining / 2 = 3
  //
  //fourth loop, we move from right, NOTICE HERE:
  //we have remaining(3) % 2 == 1, so we know we need to move head to next position
  //after this loop, we will have
  //6 14 22 - > 14
  //head = 14, left = true, step = 8 * 2 = 16, remaining = remaining / 2 = 1
  //
  //while loop end, return head
  //

  bool   Left;
  int    Step;
  int    Remaining;
  int    Head;


  Head = 1;
  Remaining = n;
  Step = 1;
  Left = true;

  while (Remaining != 1) {
    if (Left || Remaining % 2 == 1) {
      Head += Step;
    }
    Remaining /= 2;
    Step *= 2;
    Left = !Left;
  }

  return Head;
}

//
// Example 1:
//
// Input: n = 9
// Output: 6
// Explanation:
// arr = [1, 2, 3, 4, 5, 6, 7, 8, 9]
// arr = [2, 4, 6, 8]
// arr = [2, 6]
// arr = [6]
// Example 2:
//
// Input: n = 1
// Output: 1
//
void
main (
  void
  )
{

  printf ("findTheDifference is %d\n", lastRemaining (9));
  printf ("findTheDifference is %d\n", lastRemaining (1));
  printf ("findTheDifference is %d\n", lastRemaining (13));
}



