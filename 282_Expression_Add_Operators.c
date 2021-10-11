#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>




void
PrintStringArray (char **matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %s\n", matrix[Row]);
  }
  printf ("\n");
}

#define BASE_SIZE  10

int calculate(char * s, bool *Same){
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
    if (s[Index] == '+' || s[Index] == '-' || s[Index] == '*' || Index == Len - 1) {
      if (Operator == '+') {
        Current += Num;
      } else if (Operator == '-') {
        Current -= Num;
      } else if (Operator == '*') {
        Current *= Num;
      }
      if (s[Index] == '+' || s[Index] == '-' || Index == Len - 1) {
        Result += Current;
        Current = 0;
      }
      Operator = s[Index];
      Num = 0;
    }
  }
  *Same = true;
  if (Result != (int) Result) {
    *Same = false;
  }
  return Result;
}


void AddOpHelper (char * num, int target, int* returnSize, char *Record, int UsedSize, char ***Rets, int *ProvidedSize) {
  int  Index;
  int  Index2;
  char *Buffer;
  bool Same;

  if (*num == 0) {
    Record[UsedSize] = '\0';
    if (calculate (Record, &Same) == target && Same) {
      if (*returnSize >= *ProvidedSize) {
        (*ProvidedSize) *= 2;
        *Rets = (char **)realloc (*Rets, *ProvidedSize * sizeof (char *));
      }
      Buffer = malloc (strlen (Record) + 1);
      strcpy (Buffer, Record);
      (*Rets)[(*returnSize)++] = Buffer;
    }
    return;
  }
  for (Index = 0; num[Index] != '\0'; Index++) {
     if (Index > 0 && num[0] == '0') {
       return;
     }
     if (num[Index + 1] == '\0') {
       for (Index2 = 0; Index2 <= Index; Index2++) {
         Record [UsedSize + Index2] = num[Index2];
       }
       AddOpHelper (num + Index + 1, target, returnSize, Record, UsedSize + Index + 1, Rets, ProvidedSize);
     } else {
       for (Index2 = 0; Index2 <= Index; Index2++) {
         Record [UsedSize + Index2] = num[Index2];
       }
       Record [UsedSize + Index + 1] = '+';
       AddOpHelper (num + Index + 1, target, returnSize, Record, UsedSize + Index + 2, Rets, ProvidedSize);
       Record [UsedSize + Index + 1] = '-';
       AddOpHelper (num + Index + 1, target, returnSize, Record, UsedSize + Index + 2, Rets, ProvidedSize);
       Record [UsedSize + Index + 1] = '*';
       AddOpHelper (num + Index + 1, target, returnSize, Record, UsedSize + Index + 2, Rets, ProvidedSize);
    }
  }
//    Record[UsedSize] = '\0';
//    printf ("%s\n", Record);
}
//
// Given a string num that contains only digits and an integer target, return all
// possibilities to insert the binary operators '+', '-', and/or '*' between the
// digits of num so that the resultant expression evaluates to the target value.
//
// Note that operands in the returned expressions should not contain leading zeros.
//
// Input: num = "123", target = 6
// Output: ["1*2*3","1+2+3"]
// Explanation: Both "1*2*3" and "1+2+3" evaluate to 6.
//
// Input: num = "232", target = 8
// Output: ["2*3+2","2+3*2"]
// Explanation: Both "2*3+2" and "2+3*2" evaluate to 8.
//
// Input: num = "105", target = 5
// Output: ["1*0+5","10-5"]
// Explanation: Both "1*0+5" and "10-5" evaluate to 5.
// Note that "1-05" is not a valid expression because the 5 has a leading zero.
//
// Input: num = "00", target = 0
// Output: ["0*0","0+0","0-0"]
// Explanation: "0*0", "0+0", and "0-0" all evaluate to 0.
// Note that "00" is not a valid expression because the 0 has a leading zero.
//
// Input: num = "3456237490", target = 9191
// Output: []
// Explanation: There are no expressions that can be created from "3456237490" to evaluate to 9191.
//
// Runtime: 212 ms
// Memory Usage: 14 MB
//
// Runtime: 132 ms
// Memory Usage: 14.1 MB
//
char ** addOperators(char * num, int target, int* returnSize){
  char Record[21];
  int  UsedSize;
  int  Index;
  char **ReturnBuffer;
  int  ProvidedSize;

  //
  // The idea is using DFS to find all of the expressions and use the
  // calculate () in 227_Basic_Calculator_II.c to calculate the result.
  // first time is 212 ms.
  // find this question needn't handle / so remove the handle / code.
  // become 132 ms.
  // TODO: can calculate the number wihle parsing the expressions
  //
  ProvidedSize = BASE_SIZE;
  ReturnBuffer = (char **)malloc (ProvidedSize * sizeof (char *));
  UsedSize     = 0;
  *returnSize  = 0;
  AddOpHelper (num, target, returnSize, Record, 0, &ReturnBuffer, &ProvidedSize);
  return ReturnBuffer;
}

int
main (
  void
  )
{
  int  ReturnSize;
  char **ReturnBffer;

  ReturnBffer = addOperators ("123", 6, &ReturnSize);
  PrintStringArray (ReturnBffer, ReturnSize);
  ReturnBffer = addOperators ("232", 8, &ReturnSize);
  PrintStringArray (ReturnBffer, ReturnSize);
  ReturnBffer = addOperators ("105", 5, &ReturnSize);
  PrintStringArray (ReturnBffer, ReturnSize);
  ReturnBffer = addOperators ("00", 0, &ReturnSize);
  PrintStringArray (ReturnBffer, ReturnSize);
  ReturnBffer = addOperators ("3456237490", 9191, &ReturnSize);
  PrintStringArray (ReturnBffer, ReturnSize);
  ReturnBffer = addOperators ("2147483648", -2147483648, &ReturnSize);
  PrintStringArray (ReturnBffer, ReturnSize);
}



