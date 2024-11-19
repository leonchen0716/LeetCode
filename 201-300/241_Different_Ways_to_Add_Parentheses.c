#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>



#if 0
int  GetWays (int  Operators) {
  int   Index;
  int   TotalWays;

  if (Operators <= 1) {
    return 1;
  }
  TotalWays = 0;
  for (Index = 0; Index < Operators / 2; Index++) {
    TotalWays += 2 * GetWays (Index) * GetWays(Operators - Index - 1);
  }
  if (Operators % 2 != 0) {
    TotalWays += GetWays (Index) * GetWays(Operators - Index - 1);
  }
  return TotalWays;
}

int CalOperators (char *Str) {
  int Count;

  Count = 0;
  while (*Str != '\0') {
    if (!isdigit (*Str)) {
      Count++;
    }
    Str++;
  }
  return Count;
}

int * DiffHelper (char * expression, int Operators, int* returnSize) {
  int   *Rets;
  char   *Ptr;
  char   Tmp;
  int   *LeftRets;
  int   *RightRets;
  int   LeftRetSize;
  int   RightRetSize;
  int   CurrentOperators;
  int   LeftIndex;
  int   RightIndex;

  if (Operators == 0) {
    *returnSize = 1;
    Rets = (int *)malloc (sizeof (int));
    Rets[0] = atoi (expression);
    return Rets;
  }
  *returnSize = 0;
  Rets = malloc (GetWays (Operators) * sizeof (int));
  CurrentOperators = 0;
  for (Ptr = expression; *Ptr != '\0'; Ptr++) {
    if (isdigit (*Ptr)) {
      continue;
    }
    Tmp = *Ptr;
    *Ptr = '\0';
    LeftRets  = DiffHelper (expression, CurrentOperators,                 &LeftRetSize );
    RightRets = DiffHelper (Ptr + 1,    Operators - CurrentOperators - 1, &RightRetSize);
    *Ptr = Tmp;
    CurrentOperators++;
    for (LeftIndex = 0; LeftIndex <  LeftRetSize; LeftIndex++) {
      for (RightIndex = 0; RightIndex <  RightRetSize; RightIndex++) {
        if (Tmp == '+') {
          Rets[(*returnSize)++] = LeftRets[LeftIndex] + RightRets[RightIndex];
        } else if (Tmp == '-') {
          Rets[(*returnSize)++] = LeftRets[LeftIndex] - RightRets[RightIndex];
        } else {
          Rets[(*returnSize)++] = LeftRets[LeftIndex] * RightRets[RightIndex];
        }
      }
    }
    free (LeftRets);
    free (RightRets);
  }

  return Rets;
}
#endif

#define MAX_NUM  4862

int CalOperators (char *Str) {
  int Count;

  Count = 0;
  while (*Str != '\0') {
    if (*Str < '0' || *Str > '9') {
      Count++;
    }
    Str++;
  }
  return Count;
}

int
Compute (char Operatoer, int Val1, int Val2) {
  if (Operatoer == '+') {
    return Val1 + Val2;
  }
  if (Operatoer == '-') {
    return Val1 - Val2;
  }
  if (Operatoer == '*') {
    return Val1 * Val2;
  }
  return 0;
}

int * DiffHelper (char * expression, int Operators, int* returnSize) {
  int   *Rets;
  char   *Ptr;
  char   Tmp;
  int   *LeftRets;
  int   *RightRets;
  int   LeftRetSize;
  int   RightRetSize;
  int   CurrentOperators;
  int   LeftIndex;
  int   RightIndex;

  if (Operators == 0) {
    *returnSize = 1;
    Rets = (int *)malloc (sizeof (int));
    Rets[0] = atoi (expression);
    return Rets;
  }
  *returnSize = 0;
  Rets = malloc (MAX_NUM * sizeof (int));
  CurrentOperators = 0;
  for (Ptr = expression; *Ptr != '\0'; Ptr++) {
    if (*Ptr >= '0' && *Ptr <= '9') {
      continue;
    }
    Tmp = *Ptr;
    *Ptr = '\0';
    LeftRets  = DiffHelper (expression, CurrentOperators,                 &LeftRetSize );
    RightRets = DiffHelper (Ptr + 1,    Operators - CurrentOperators - 1, &RightRetSize);
    *Ptr = Tmp;
    CurrentOperators++;
    for (LeftIndex = 0; LeftIndex <  LeftRetSize; LeftIndex++) {
      for (RightIndex = 0; RightIndex <  RightRetSize; RightIndex++) {
        Rets[(*returnSize)++] = Compute (Tmp, LeftRets[LeftIndex], RightRets[RightIndex]);
      }
    }
    free (LeftRets);
    free (RightRets);
  }
  return Rets;
}
//
// Given a string expression of numbers and operators, return all possible results
// from computing all the different possible ways to group numbers and operators.
// You may return the answer in any order.
//
// Input: expression = "2-1-1"
// Output: [0,2]
// Explanation:
// ((2-1)-1) = 0
// (2-(1-1)) = 2
//
// Input: expression = "2*3-4*5"
// Output: [-34,-14,-10,-10,10]
// Explanation:
// (2*(3-(4*5))) = -34
// ((2*3)-(4*5)) = -14
// ((2*(3-4))*5) = -10
// (2*((3-4)*5)) = -10
// (((2*3)-4)*5) = 10
// Runtime: 4 ms
// Memory Usage: 10.2 MB
//

int* diffWaysToCompute(char * expression, int* returnSize){
  //
  // Using divide and conquer algorithm to reslove this soluiton.
  // partition it to left and right size until the express to 0 operator.
  // And then combine them back and calcuate the result and put back to buffer.
  //
  return DiffHelper (expression, CalOperators (expression), returnSize);
}


void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

int
main (
  void
  )
{

  int ReturnSize;
  int *ReturnBuffer;

//  printf ("Ways is %d\n", GetWays (6));
//  printf ("Ways is %d\n", GetWays (6));

//  printf ("Counts is %d\n", CalOperators ("2-1-1"));
//  printf ("Counts is %d\n", CalOperators ("2*3-4*5"));

  ReturnBuffer = diffWaysToCompute ("2-1-1", &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = diffWaysToCompute ("2*3-4*5", &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = diffWaysToCompute ("2-1-1-1-1", &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
}



