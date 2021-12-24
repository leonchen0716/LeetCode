#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

#define SWAP(x,y) {char t; t = x; x = y; y = t;}
//
// Given an integer num, return a string of its base 7 representation.
//
// Runtime: 0 ms
// Memory Usage: 5.8 MB
//
char * convertToBase7(int num){
  bool   IsPostive;
  char   *ReturnBuffer;
  int    Index;
  int    Start;
  int    End;

  IsPostive = true;
  if (num < 0) {
    IsPostive = false;
    num = -num;
  }
  ReturnBuffer = malloc (14);
  if (num == 0) {
    ReturnBuffer[0] = '0';
    ReturnBuffer[1] = 0;
    return ReturnBuffer;
  }

  Index = 0;
  if (!IsPostive) {
    ReturnBuffer[Index++] = '-';
  }
  while (num != 0) {
    ReturnBuffer[Index++] = num % 7 + '0';
    num /= 7;
  }
  ReturnBuffer[Index] = 0;

  Start = IsPostive ? 0 : 1;
  End   = Index - 1;
  while (Start < End) {
    SWAP (ReturnBuffer[Start], ReturnBuffer[End]);
    Start++;
    End--;
  }
  return ReturnBuffer;
}
//
// Example 1:
//
// Input: num = 100
// Output: "202"
// Example 2:
//
// Input: num = -7
// Output: "-10"
//
//
void
main (
  void
  )
{
  printf ("convertToBase7 is %s\n", convertToBase7 (100));
  printf ("convertToBase7 is %s\n", convertToBase7 (-7));
}


