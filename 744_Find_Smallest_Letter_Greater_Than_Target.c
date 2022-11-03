#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"
//
// Given a characters array letters that is sorted in non-decreasing order and a character target,
// return the smallest character in the array that is larger than target.
//
// Note that the letters wrap around.
//
// For example, if target == 'z' and letters == ['a', 'b'], the answer is 'a'.
//
//
// 165 / 165 test cases passed.
// Status: Accepted
// Runtime: 11 ms
// Memory Usage: 6 MB
//
char nextGreatestLetter(char* letters, int lettersSize, char target){
  int  Left;
  int  Right;
  int  Mid;
  if (target >= letters[lettersSize - 1]) {
    return letters[0];
  }
  Left  = 0;
  Right =  lettersSize - 1;
  while (Left < Right) {
    Mid = Left + (Right - Left) / 2;
    if (letters[Mid] > target) {
      Right = Mid;
    } else {
      Left = Mid + 1;
    }
  }
  return letters[Right];
}
//
// Example 1:
//
// Input: letters = ["c","f","j"], target = "a"
// Output: "c"
// Example 2:
//
// Input: letters = ["c","f","j"], target = "c"
// Output: "f"
// Example 3:
//
// Input: letters = ["c","f","j"], target = "d"
// Output: "f"
//
void
main (
  void
  )
{
  char Letters1[] = {'c','f','j'};

  printf ("The nextGreatestLetter is %c\n", nextGreatestLetter (Letters1, 3, 'a'));
  printf ("The nextGreatestLetter is %c\n", nextGreatestLetter (Letters1, 3, 'c'));
  printf ("The nextGreatestLetter is %c\n", nextGreatestLetter (Letters1, 3, 'd'));
}


