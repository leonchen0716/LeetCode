#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

////
//// Original solution. Looks like the performance is very bad .
//// spending time is 480 ms and only faster than 7.97%.
//// TODO: Study new algorithm to improve performance.
////
//int longestValidParentheses(char * s){
//  int  MaxValid;
//  int  StrLength;
//  int  Index;
//  int  Index2;
//  int  Operation;
//
//  if (s == NULL) {
//    return 0;
//  }
//  MaxValid = 0;
//  StrLength = strlen (s);
//
//  for (Index = 0; Index < StrLength - MaxValid - 1; Index++) {
//    Operation = 0;
//    for (Index2 = Index; Index2 < StrLength; Index2++) {
//      s[Index2] == '(' ? Operation++ : Operation--;
//      if (Operation < 0) {
//        break;
//      }
//      if (Operation == 0 && (Index2 - Index + 1) > MaxValid) {
//        MaxValid = (Index2 - Index + 1);
//      }
//    }
//  }
//  return MaxValid;
//}

#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))

#if 0
//
// copy from leetcode and it is 4ms solution.
// O(n^2) to O(n). try to using VC to track code.....
//
int longestValidParentheses(char * s){
    int ret = 0;
    int length = strlen(s);
    if (length == 0) {
        return ret;
    }
    int *stack = (int *)malloc(sizeof(int) * (length + 1));
    int stackHead = 0;
    //
    // set stack first value ot -1 to prevent from error.
    //
    stack[stackHead++] = -1;
    for (int i = 0; i < length; ++i) {
        //
        // push the index of '(' to stack
        //
        if (s[i] == '(') {
            stack[stackHead++] = i;
        }
        //
        // The value is ')' case.
        //
        else {
            stackHead--;
            //
            // if number of ')' is larager than '('. set
            // the first index of stack to current index
            //
            if(stackHead == 0) {
                stack[stackHead++] = i;
            }
            //
            // If number of '(' is larger or equal to number ')',
            // calclate the value. Once the value is larger than
            // current value, update the value.
            //
            else {
                ret = MAX(ret, i - stack[stackHead - 1]);
            }
        }
    }
    return ret;
}
#endif
//
//  Runtime : 4 ms
//  Memory  :6.4 MB
//
int longestValidParentheses(char * s){
    int   Result;
    int   Length;
    int   *Stack;
    int   Top;
    int   Index;

    Length = strlen (s);
    Result = 0;
    if (Length == 0) {
        return Result;
    }

    Stack = (int *)malloc(sizeof(int) * (Length + 1));
    Top   = 0;

    Stack[Top++] = -1;
    for (Index = 0; Index < Length; Index++) {
      if (s[Index] == '(') {
        Stack[Top++] = Index;
      } else {
        Top--;
        if(Top == 0) {
          //
          // ')' number is larger than '(', reset the start Index
          //
          Stack[Top++] = Index;
        } else {
          if (Index - Stack[Top - 1] > Result) {
            Result = Index - Stack[Top - 1];
          }
        }
      }
    }
    return Result;
}

void
main (
  void
  )
{
  char   *Str1 = "(()";
  char   *Str2 = ")()())";
  char   *Str3 = "";
  char   *Str4 = "))()())((()))(";

  printf ("The \"%s\" longestValidParentheses is %d \n", Str1, longestValidParentheses (Str1));
  printf ("The \"%s\" longestValidParentheses is %d \n", Str2, longestValidParentheses (Str2));
  printf ("The \"%s\" longestValidParentheses is %d \n", Str3, longestValidParentheses (Str3));
  printf ("The \"%s\" longestValidParentheses is %d \n", Str4, longestValidParentheses (Str4));
}