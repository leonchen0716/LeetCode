#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

#define SWAP(x, y) \
    char tmp = x;\
    x = y;\
    y = tmp;

//
// Given a string s and an integer k, reverse the first k characters
// for every 2k characters counting from the start of the string.
//
// If there are fewer than k characters left, reverse all of them. If there are less than
// 2k but greater than or equal to k characters, then reverse the first k characters and
// left the other as original.
//
// Runtime: 11 ms
// Memory Usage: 6.2 MB
//
char * reverseStr(char * s, int k){
  int  Len;
  int  Left;
  int  Right;
  int  Index;

  Len = strlen (s);
  for (Index = 0; Index < Len; Index += 2 * k) {
    Left = Index;
    Right = k + Index - 1 >= Len - 1 ? Len - 1 : k + Index - 1;
    while (Left < Right) {
      SWAP (s[Left], s[Right]);
      Left++;
      Right--;
    }
  }
  return s;
}

//
// Example 1:
//
// Input: s = "abcdefg", k = 2
// Output: "bacdfeg"
// Example 2:
//
// Input: s = "abcd", k = 2
// Output: "bacd"
//
void
main (
  void
  )
{

  printf ("reverseStr is %s\n", reverseStr ("abcdefg", 2));
  printf ("reverseStr is %s\n", reverseStr ("abcd", 2));
}