#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
#define SWAP(x, y) \
    char tmp = x;\
    x = y;\
    y = tmp;
//
// Given two non-negative integers, num1 and num2 represented as string, return the
// sum of num1 and num2 as a string.
//
// You must solve the problem without using any built-in library for handling large
// integers (such as BigInteger). You must also not convert the inputs to integers directly.
//
// Runtime: 0 ms
// Memory Usage: 6.2 MB
//
char * addStrings(char * num1, char * num2){
  int    Len1;
  int    Len2;
  int    Len;
  char   Carry;
  char   *Ret;
  int    Start;
  int    End;

  Len1 = strlen (num1);
  Len2 = strlen (num2);
  Len = MAX (Len1, Len2);
  Ret = malloc (Len + 2);
  Carry = 0;
  Len   = 0;
  Len1--;
  Len2--;
  while (true) {
    if (Len1 >= 0 && Len2 >= 0) {
//      printf ("The num1[%d] is %c and num2[%d] is %c\n", Len1, num1[Len1], Len2, num2[Len2]);
      Ret[Len] = num1[Len1--] - '0' + num2[Len2--] + Carry;
      if (Ret[Len] > '9') {
        Carry = 1;
        Ret[Len] -= 10;
      } else {
        Carry = 0;
      }
//      printf ("the Ret[%d] is %c and carry is %d\n", Len, Ret[Len], Carry);
      Len++;
    } else if (Len1 >= 0) {
      while (Len1 >= 0) {
        Ret[Len] = num1[Len1--] + Carry;
        if (Ret[Len] > '9') {
          Carry = 1;
          Ret[Len] -= 10;
        } else {
          Carry = 0;
        }
        Len++;
      }
      break;
    } else if (Len2 >= 0) {
      while (Len2 >= 0) {
        Ret[Len] = num2[Len2--] + Carry;
        if (Ret[Len] > '9') {
          Carry = 1;
          Ret[Len] -= 10;
        } else {
          Carry = 0;
        }
        Len++;
      }
      break;
    } else {
      break;
    }
  }
  if (Carry != 0) {
    Ret[Len++] = '1';
  }
  Ret[Len] = 0;

  Start = 0;
  End = Len - 1;
  while (End > Start) {
    SWAP (Ret[Start], Ret[End]);
    Start++;
    End--;
  }
  return Ret;
}
//
// Example 1:
//
// Input: num1 = "11", num2 = "123"
// Output: "134"
// Example 2:
//
// Input: num1 = "456", num2 = "77"
// Output: "533"
// Example 3:
//
// Input: num1 = "0", num2 = "0"
// Output: "0"
//
void
main (
  void
  )
{

  printf ("addStrings is %s\n", addStrings ("11", "123" ));
  printf ("addStrings is %s\n", addStrings ("456", "77" ));
  printf ("addStrings is %s\n", addStrings ("0", "0" ));
  printf ("addStrings is %s\n", addStrings ("1", "9" ));
}



