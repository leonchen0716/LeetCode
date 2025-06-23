#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

//
// Given an integer x, return true if x is a palindrome, and false otherwise.
//
// Constraints:
//
// -2^31 <= x <= 2^31 - 1
//
//
// Follow up: Could you solve it without converting the integer to a string?
//
// Runtime 0    ms  Beats  100.00%
// Memory  8.36 MB  Beats  21.71%
//
bool isPalindrome(int x) {
  long long   num;
  int         y;

  y   = x;
  num = 0;
  while (y > 0) {
    num = num * 10 + y % 10;
    y /= 10;
  }
  if (x == num) {
    return true;
  }

  return false;
}

int
main (
  void
  )
{
  bool   Res;
  //
  //Example 1:
  //
  //Input: x = 121
  //Output: true
  //Explanation: 121 reads as 121 from left to right and from right to left.
  //Example 2:
  //
  //Input: x = -121
  //Output: false
  //Explanation: From left to right, it reads -121. From right to left, it becomes 121-. Therefore it is not a palindrome.
  //Example 3:
  //
  //Input: x = 10
  //Output: false
  //Explanation: Reads 01 from right to left. Therefore it is not a palindrome.
  //
  Res = isPalindrome (121);
  if (Res) {
    printf ("The 121 is palindrome and result is passed\n");
  } else {
    printf ("The 121 is palindrome and but it shows not. The result is failed\n");
  }

  Res = isPalindrome (-121);
  if (!Res) {
    printf ("The -121 is not palindrome and result is passed\n");
  } else {
    printf ("The 121 is not palindrome and but it shows it is. The result is failed\n");
  }

  Res = isPalindrome (10);
  if (!Res) {
    printf ("The 10 is not palindrome and result is passed\n");
  } else {
    printf ("The 10 is not palindrome and but it shows it is. The result is failed\n");
  }

}