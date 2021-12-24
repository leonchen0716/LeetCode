#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

//
// Given string num representing a non-negative integer num, and an integer k,
// return the smallest possible integer after removing k digits from num.
//
// Runtime: 9 ms
// Memory Usage: 6 MB
//
char * removeKdigits(char * num, int k){
  char  *Stack;
  char  *Result;
  int   Len;
  int   Index;
  int   Top;
  int   Digits;

  //
  // TODO: can improve to not allocate any memory (use input num as stack).
  //       it is easy so not do this time.
  //
  Len = strlen (num);
  Digits = Len - k;
  Stack  = malloc (Len + 1);
  Result = malloc (Len + 1);
  if (Len == k) {
    Result[0] = '0';
    Result[1] = 0;
    return Result;
  }
  //
  // Handle two cases:
  // 1. num = "1432219",   k = 3  => 1219      (k = 0, Digits = 4)
  // 2. num = "123456789", k = 3  => 123456    (k = 3; Digits = 6) no matach case just remove latest three characters.
  //
  Top = 0;
  for (Index = 0; Index < Len; Index++) {
    while (Top > 0 && num[Index] < Stack[Top - 1] && k > 0) {
      Top--;
      k--;
    }
    Stack[Top++] = num[Index];
  }
  //
  // remove leading 0
  //
  Index = 0;
  while (Stack[Index] == '0' && Index < Digits) {
    Index++;
  }
  //
  // if no any character, return "0"
  //
  if (Index == Digits) {
    Result[0] = '0';
    Result[1] = 0;
    return Result;
  }
  memcpy (Result, &Stack[Index], Digits - Index);
  Result[Digits - Index] = 0;
  return  Result;

}
//
//Example 1:
//
//Input: num = "1432219", k = 3
//Output: "1219"
//Explanation: Remove the three digits 4, 3, and 2 to form the new number 1219 which is the smallest.
//Example 2:
//
//Input: num = "10200", k = 1
//Output: "200"
//Explanation: Remove the leading 1 and the number is 200. Note that the output must not contain leading zeroes.
//Example 3:
//
//Input: num = "10", k = 2
//Output: "0"
//Explanation: Remove all the digits from the number and it is left with nothing which is 0.
//
void
main (
  void
  )
{
  printf ("The result is %s\n", removeKdigits ("1432219", 3));
  printf ("The result is %s\n", removeKdigits ("10200", 1));
  printf ("The result is %s\n", removeKdigits ("10", 2));
  printf ("The result is %s\n", removeKdigits ("123456789", 2));
}



