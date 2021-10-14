#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>


int mQueue[10000];
//
// Evaluate the value of an arithmetic expression in Reverse Polish Notation.
//
// Valid operators are +, -, *, and /. Each operand may be an integer or another expression.
//
// Note that division between two integers should truncate toward zero.
//
// It is guaranteed that the given RPN expression is always valid. That means the expression
// would always evaluate to a result, and there will not be any division by zero operation.
//
// Input: tokens = ["2","1","+","3","*"]
// Output: 9
// Explanation: ((2 + 1) * 3) = 9
//
// Input: tokens = ["4","13","5","/","+"]
// Output: 6
// Explanation: (4 + (13 / 5)) = 6
//
// Input: tokens = ["10","6","9","3","+","-11","*","/","*","17","+","5","+"]
// Output: 22
// Explanation: ((10 * (6 / ((9 + 3) * -11))) + 17) + 5
// = ((10 * (6 / (12 * -11))) + 17) + 5
// = ((10 * (6 / -132)) + 17) + 5
// = ((10 * 0) + 17) + 5
// = (0 + 17) + 5
// = 17 + 5
// = 22
//
// Runtime: 8 ms
//
int evalRPN(char ** tokens, int tokensSize){
  int   Tail;
  int   Index;

  Tail = 0;
  for (Index = 0; Index < tokensSize; Index++) {
    if (tokens[Index][0] == '*' &&  tokens[Index][1] == 0) {
      mQueue[Tail - 2] = mQueue[Tail - 2] * mQueue[Tail - 1];
      Tail--;
    } else if (tokens[Index][0] == '/' &&  tokens[Index][1] == 0) {
      mQueue[Tail - 2] = mQueue[Tail - 2] / mQueue[Tail - 1];
      Tail--;
    } else if (tokens[Index][0] == '+' &&  tokens[Index][1] == 0) {
      mQueue[Tail - 2] = mQueue[Tail - 2] + mQueue[Tail - 1];
      Tail--;
    } else if (tokens[Index][0] == '-' &&  tokens[Index][1] == 0) {
      mQueue[Tail - 2] = mQueue[Tail - 2] - mQueue[Tail - 1];
      Tail--;
    } else {
      mQueue[Tail++] = atoi (tokens[Index]);
    }
  }
  return mQueue[0];
}


int
main (
  void
)
{
  char *tokens[5] = {"2","1","+","3","*"};
  char *tokens2[5] = {"4","13","5","/","+"};
  char *tokens3[13] = {"10","6","9","3","+","-11","*","/","*","17","+","5","+"};

  printf ("The value is %d\n", evalRPN (tokens, 5));
  printf ("The value is %d\n", evalRPN (tokens2, 5));
  printf ("The value is %d\n", evalRPN (tokens3, 13));
  return 0;
}