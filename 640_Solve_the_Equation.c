#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

#define ADD 0
#define SUB 1

char * ParsingEquation (bool Left, char *equation, int *Buffer) {
  char *Ptr;
  int  Action;
  bool X;
  char CheckChar;
  int  Value;
  bool HasValue;

  CheckChar = Left ? '=' : 0;
  Ptr    = equation;
  Action = ADD;
  X      = false;
  Value  = 0;
  HasValue = false;
  while (*Ptr != CheckChar) {
    if (*Ptr == '-' || *Ptr == '+') {
      if (X) {
        //
        // Handle the case with 0x and x cases.
        //
        if (Action == ADD) {
          Buffer[0] += HasValue ? Value : 1;
        } else {
          Buffer[0] -= HasValue ? Value : 1;
        }
        X = false;
      } else {
        if (Action == ADD) {
          Buffer[1] += Value;
        } else {
          Buffer[1] -= Value;
        }
      }
      Value = 0;
      HasValue = false;
      if (*Ptr == '-') {
        Action = SUB;
      } else {
        Action = ADD;
      }
    } else if (*Ptr == 'x') {
      X = true;
    } else {
      Value = Value * 10 + *Ptr - '0';
      HasValue = true;
    }
    Ptr++;
  }
  if (X) {
    if (Action == ADD) {
      Buffer[0] += HasValue ? Value : 1;
    } else {
      Buffer[0] -= HasValue ? Value : 1;
    }
  } else {
    if (Action == ADD) {
      Buffer[1] += Value;
    } else {
      Buffer[1] -= Value;
    }
  }
  return Ptr + 1;
}
//
// Solve a given equation and return the value of 'x' in the form of a
// string "x=#value". The equation contains only '+', '-' operation, the
// variable 'x' and its coefficient. You should return "No solution" if
// there is no solution for the equation, or "Infinite solutions" if
// there are infinite solutions for the equation.
//
// If there is exactly one solution for the equation, we ensure that the value
// of 'x' is an integer.
//
// Runtime: 0 ms
// Memory Usage: 5.4 MB
//
char * solveEquation(char * equation){
  int Left[2] = {0};
  int Right[2] = {0};
  char *Ptr;
  int  Action;
  bool X;
  int XValue;
  int Value;
  char *Ret;

  //
  // 1. convert left equation to left equation to int value first.
  // 2. Using the value to determine the result.
  // 3. cover the int value to related string equation.
  //
  Ret = malloc (30);
  Ptr = equation;
  Ptr = ParsingEquation (true, Ptr, Left);
  ParsingEquation (false , Ptr, Right);
//  PrintArray (Left, 2);
//  PrintArray (Right, 2);
  XValue = Left[0] - Right[0];
  Value = Right[1] - Left[1];
  if (XValue == 0) {
    if (Value == 0) {
      strcpy (Ret, "Infinite solutions");
    } else {
      strcpy (Ret, "No solution");
    }
  } else {
    Value /= XValue;
    sprintf (Ret, "x=%d", Value);
  }
  return Ret;
}

//
//Example 1:
//
//Input: equation = "x+5-3+x=6+x-2"
//Output: "x=2"
//Example 2:
//
//Input: equation = "x=x"
//Output: "Infinite solutions"
//Example 3:
//
//Input: equation = "2x=x"
//Output: "x=0"
//
void
main (
  void
  )
{
  printf ("solveEquation is %s\n", solveEquation("x+5-3+x=6+x-2"));
  printf ("solveEquation is %s\n", solveEquation("x=x"));
  printf ("solveEquation is %s\n", solveEquation("2x=x"));
  printf ("solveEquation is %s\n", solveEquation("0x=0"));
}

