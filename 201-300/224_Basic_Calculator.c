#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

#if 0
long long mStack [100000];
int       mStackTop;
//
// Given a string s representing a valid expression, implement a basic calculator
// to evaluate it, and return the result of the evaluation.
//
// Note: You are not allowed to use any built-in function which evaluates strings
// as mathematical expressions, such as eval().
//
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
int calculate(char * s){
  //
  // The idea is
  // 1. using add operator to do add and sub operration. For sub just add a negative value.
  // 2. pushing the value and sign to stack while ecnountering "("
  // 3. popping sign to * value in () and poping value in stack and add them to get result.
  // 4. For space handling, just ignore them. (In fact, ignore  all of the other character)
  // 5. NOT hanlde int overflow and choose to use long long to prevent from this issue.
  //
  //
  int        Len;
  long long  Num;
  long long  Result;
  long long  Sign;
  int        Index;


  Num       = 0;
  Result    = 0;
  mStackTop = 0;
  Sign      = 1;
  Len = strlen (s);


  for (Index = 0; Index < Len; Index++) {

    if (s[Index] >= '0' &&  s[Index] <= '9') {
      Num = Num * 10 + s[Index] - '0';
//      printf ("The Num is %lld\n", Num);
    } else if (s[Index] == '-') {
      Result += Num * Sign;
      Num = 0;
      Sign = -1;
    } else if (s[Index] == '+') {
      Result += Num * Sign;
      Num = 0;
      Sign = 1;
    } else if (s[Index] == '(') {
      mStack[mStackTop++] = Result;
      mStack[mStackTop++] = Sign;
      Sign = 1;
      Result = 0;
    } else if (s[Index] == ')') {
      Result += Num * Sign;
      Num = 0;
      Result *= mStack[--mStackTop];
      Result += mStack[--mStackTop];
    }
  }
  Result += Num * Sign;

  return Result;
}
#endif
#if 1
int mStack [100000];
int mStackTop;
//
// Given a string s representing a valid expression, implement a basic calculator
// to evaluate it, and return the result of the evaluation.
//
// Note: You are not allowed to use any built-in function which evaluates strings
// as mathematical expressions, such as eval().
//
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
int calculate(char * s){
  //
  // The idea is
  // 1. using add operator to do add and sub operration. For sub just add a negative value.
  // 2. pushing the value and sign to stack while ecnountering "("
  // 3. popping sign to * value in () and poping value in stack and add them to get result.
  // 4. For space handling, just ignore them. (In fact, ignore  all of the other character)
  //
  //
  int  Len;
  int  Num;
  int  Result;
  int  Sign;
  int  Index;


  Num       = 0;
  Result    = 0;
  mStackTop = 0;
  Sign      = 1;
  Len       = strlen (s);

  for (Index = 0; Index < Len; Index++) {
    if (s[Index] >='0' &&  s[Index] <= '9') {
      Num = Num * 10 + (s[Index] - '0');
    } else if (s[Index] == '+') {
      Result += Num * Sign;
      Num    =  0;
      Sign   =  1;
    } else if (s[Index] == '-') {
      Result += Num * Sign;
      Num    =  0;
      Sign   =  -1;
    } else if (s[Index] == '(') {
      mStack[mStackTop++] = Result;
      mStack[mStackTop++] = Sign;
      Sign = 1;
      Result = 0;
    } else if (s[Index] == ')') {
      Result += Num * Sign;
      Num    = 0;
      Result *= mStack[--mStackTop];
      Result += mStack[--mStackTop];
    }
  }
  Result += Num * Sign;

  return Result;

}
#endif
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
  printf ("The result is %d\n", calculate ("1 + 1"));
  printf ("The result is %d\n", calculate (" 2-1 + 2 "));
  printf ("The result is %d\n", calculate ("(1+(4+5+2)-3)+(6+8)"));
  printf ("The result is %d\n", calculate ("2147483647"));

}



