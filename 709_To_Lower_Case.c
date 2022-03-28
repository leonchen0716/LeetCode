#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <limits.h>
#include "uthash.h"
//
// Given a string s, return the string after replacing every uppercase letter with the same lowercase letter.
//
// Runtime: 0 ms
// Memory Usage: 5.8 MB
char * toLowerCase(char * s){
  char *RetStr;

  RetStr = s;
  while (*s != 0) {
    if (*s >= 'A' && *s <= 'Z') {
      *s += 0x20;
    }
    s++;
  }
  return RetStr;
}
//
// Example 1:
//
// Input: s = "Hello"
// Output: "hello"
// Example 2:
//
// Input: s = "here"
// Output: "here"
// Example 3:
//
// Input: s = "LOVELY"
// Output: "lovely"
//
void
main (
  void
  )
{

  printf ("toLowerCase is %s\n", toLowerCase ("Hello"));
  printf ("toLowerCase is %s\n", toLowerCase ("here"));
  printf ("toLowerCase is %s\n", toLowerCase ("LOVELY"));
  printf ("toLowerCase is %s\n", toLowerCase ("al&phaBET"));

}


