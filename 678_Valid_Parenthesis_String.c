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
// Given a string s containing only three types of characters: '(', ')' and '*',
// return true if s is valid.
//
// The following rules define a valid string:
//
// Any left parenthesis '(' must have a corresponding right parenthesis ')'.
// Any right parenthesis ')' must have a corresponding left parenthesis '('.
// Left parenthesis '(' must go before the corresponding right parenthesis ')'.
// '*' could be treated as a single right parenthesis ')' or a single left parenthesis '(' or
// an empty string "".
//
// Runtime: 4 ms
// Memory Usage: 5.6 MB
//
bool checkValidString(char * s){
  int High;
  int Low;

  High = 0;
  Low  = 0;

  while (*s != 0) {
    if (*s == '(') {
      High++;
      Low++;
    } else if (*s == ')') {
      if (Low > 0) {
        Low--;
      }
      High--;
    } else {
      if (Low > 0) {
        Low--;
      }
      High++;
    }
    if (High < 0) {
      return false;
    }
    s++;
  }
  return Low == 0;
}
//
// Example 1:
//
// Input: s = "()"
// Output: true
// Example 2:
//
// Input: s = "(*)"
// Output: true
// Example 3:
//
// Input: s = "(*))"
// Output: true
//
void
main (
  void
  )
{
  printf ("checkValidString is %s\n", checkValidString ("()") ? "True" : "False");
  printf ("checkValidString is %s\n", checkValidString ("(*)") ? "True" : "False");
  printf ("checkValidString is %s\n", checkValidString ("(*))") ? "True" : "False");
    printf ("checkValidString is %s\n", checkValidString ("(*))(") ? "True" : "False");
}
