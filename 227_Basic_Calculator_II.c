#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>


//
// Given a string s which represents an expression, evaluate this expression and return its value.
//
// The integer division should truncate toward zero.
//
// You may assume that the given expression is always valid. All intermediate results will be in the range of [-231, 231 - 1].
//
// Note: You are not allowed to use any built-in function which evaluates strings as mathematical expressions, such as eval().
//
// Input: s = "3+2*2"
// Output: 7
//
// Input: s = " 3/2 "
// Output: 1
//
// Input: s = " 3+5 / 2 "
// Output: 5
//
// Runtime: 7 ms
// Memory Usage: 6.7 MB
//
int calculate(char * s){
  //
  // The idea is
  // 1. Convert stringt number if the input character is between '0' to '9'.
  // 2. Using Current to store the vlaue which calculated from Current, previous opertor (+ - * /) and Number.
  // 3. Once we find current operator is + or -, we can add the current value to result and set current to 0.
  //    This is because we only have two priority + -  is lower and * / is higher. If we encounter the lower
  //    priority operator we can store the previous result because we needn't use the Current again.
  // 4. For space handling, just ignore them. (In fact, ignore  all of the other character)
  // 5. NOT hanlde int overflow and choose to use long long to prevent from this issue.
  //
  //
  int        Len;
  long long  Num;
  long long  Result;
  long long  Current;
  int        Index;
  char       Operator;

//
// NOTE: if using int store value, it will cause Runtime Error and the description is below:
// Line 35: Char 22: runtime error: signed integer overflow: 2147483640 + 55 cannot be represented in type 'int' [solution.c]
//


  Len = strlen (s);
  Num       = 0;
  Result    = 0;
  Current   = 0;
  Operator = '+';

  for (Index = 0; Index < Len; Index++) {
    if (s[Index] >= '0' &&  s[Index] <= '9') {
      Num = Num * 10 + s[Index] - '0';
    }
    if (s[Index] == '+' || s[Index] == '-' || s[Index] == '*' || s[Index] == '/' || Index == Len - 1) {
      if (Operator == '+') {
        Current += Num;
      } else if (Operator == '-') {
        Current -= Num;
      } else if (Operator == '*') {
        Current *= Num;
      } else if (Operator == '/') {
        Current /= Num;
      }
      if (s[Index] == '+' || s[Index] == '-' || Index == Len - 1) {
        Result += Current;
        Current = 0;
      }
      Operator = s[Index];
      Num = 0;
    }
  }

  return Result;
}

int
main (
  void
  )
{
  struct TreeNode  *Head;

//
// Input: s = "1 + 1"
// Output: 2
//
// Input: s = " 2-1 + 2 "
// Output: 3
//
// Input: s = "(1+(4+5+2)-3)+(6+8)"
// Output: 23
//
  printf ("The result is %d\n", calculate ("3+2*2"));
  printf ("The result is %d\n", calculate (" 3/2 "));
  printf ("The result is %d\n", calculate (" 3+5 / 2 "));

}



