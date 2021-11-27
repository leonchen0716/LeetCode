#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "uthash.h"

#define SWAP(x, y) \
    char tmp = x;\
    x = y;\
    y = tmp;
//
// Given an integer num, return a string representing its hexadecimal representation.
// For negative integers, two¡¦s complement method is used.
//
// All the letters in the answer string should be lowercase characters, and there should
// not be any leading zeros in the answer except for the zero itself.
//
// Note: You are not allowed to use any built-in library method to directly solve this problem.
//
// Runtime: 0 ms
// Memory Usage: 5.6 MB
//
char * toHex(int num){
  unsigned  int  Num;
  char      *Result;
  int       Start;
  int       End;
  int       Index;

  //
  // Covert to unsigned int to calculate unsigned hex value.
  //
  Num = (unsigned int) num;
  Result = calloc (9, sizeof (char));
  //
  // Special handle 0 case, it should show "0" not empty.
  //
  if (Num == 0) {
    Result[0] = '0';
    return Result;
  }
  //
  // Put reverse character to array.
  //
  Index = 0;
  while (Num != 0) {
    Result[Index] = Num % 16;
    Result[Index] = Result[Index] < 10 ? Result[Index] + '0' : Result[Index] + 'a' - 10;
    Index++;
    Num /= 16;
  }
  Start = 0;
  End = Index - 1;

  //
  // Reverse the ouput string.
  //
  while (Start < End) {
    SWAP (Result[Start], Result[End]);
    Start++;
    End--;
  }
  return Result;
}
//
// Example 1:
//
// Input: num = 26
// Output: "1a"
// Example 2:
//
// Input: num = -1
// Output: "ffffffff"
//
void
main (
  void
  )
{
  printf ("The result is %s\n", toHex (26));
  printf ("The result is %s\n", toHex (-1));
  printf ("The result is %s\n", toHex (0));
}