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

bool FindStringInBuffer (char** Returnbuffer, int ReturnSize, char *Str) {
  int  Index;

  for (Index = 0; Index < ReturnSize; Index++) {
    if (strcmp (Returnbuffer[Index], Str) == 0) {
      return true;
    }
  }
  return false;
}


void RemoveHelper (char *s, int Left, int Right, int Pair, char *Record, int UsedSize, char*** ReturnBuffer, int* returnSize, int *BufferCnt) {
  char  *Buffer;

  if (*s == '\0') {
    if (Left == 0 && Right == 0 && Pair == 0) {
      Record[UsedSize] = '\0';
      if (FindStringInBuffer (*ReturnBuffer, *returnSize, Record)) {
        return;
      }
      if (*returnSize == *BufferCnt) {
        *BufferCnt *= 2;
        *ReturnBuffer = realloc (*ReturnBuffer, *BufferCnt * sizeof (char *));
      }
      Buffer = (char *)malloc (strlen (Record) + 1);
      strcpy (Buffer, Record);
      (*ReturnBuffer)[(*returnSize)++] = Buffer;
    }
    return;
  }
  if (*s == '(') {
    if (Left != 0) {
      RemoveHelper (s + 1, Left - 1, Right, Pair, Record, UsedSize, ReturnBuffer, returnSize, BufferCnt);
    }
    Record[UsedSize] = *s;
    RemoveHelper (s + 1, Left, Right, Pair + 1, Record, UsedSize + 1, ReturnBuffer, returnSize, BufferCnt);
  } else if (*s == ')') {
    if (Right != 0) {
      RemoveHelper (s + 1, Left, Right - 1, Pair, Record, UsedSize, ReturnBuffer, returnSize, BufferCnt);
    }
    if (Pair != 0) {
      Record[UsedSize] = *s;
      RemoveHelper (s + 1, Left, Right, Pair - 1, Record, UsedSize + 1, ReturnBuffer, returnSize, BufferCnt);
    }
  } else {
    Record[UsedSize] = *s;
    RemoveHelper (s + 1, Left, Right, Pair, Record, UsedSize + 1, ReturnBuffer, returnSize, BufferCnt);
  }
}

//
// Given a string s that contains parentheses and letters, remove the
// minimum number of invalid parentheses to make the input string valid.
//
// Return all the possible results. You may return the answer in any order.
//
// Input: s = "()())()"
// Output: ["(())()","()()()"]
//
// Input: s = "(a)())()"
// Output: ["(a())()","(a)()()"]
//
// Input: s = ")("
// Output: [""]
//
// Runtime: 44 ms
// Memory Usage: 6.1 MB
//
char ** removeInvalidParentheses(char * s, int* returnSize){
  int  Left;
  int  Right;
  int  Index;
  char *Record;
  char **ReturnBuffer;
  int  BufferCnt;

  //
  // Calculate how many left parenthese and right parenthese
  // need to be remove to make valid expression.
  // Try to remove the number of the parentheses and store
  // the result if the expression is valid.
  //
  Left  = 0;
  Right = 0;
  for (Index = 0; s[Index] != '\0'; Index++) {
    if (s[Index] == '(') {
      Left++;
    } else if (s[Index] == ')') {
      if (Left != 0) {
        Left--;
      } else {
        Right++;
      }
    }
  }
  BufferCnt = 1;
  for (Index = 0; Index < BufferCnt; Index++) {
    ReturnBuffer = (char **)malloc (BufferCnt * sizeof (char *));
  }

  *returnSize = 0;
  Record = (char *)malloc (strlen (s)  + 3);
  RemoveHelper (s, Left, Right, 0, Record, 0, &ReturnBuffer, returnSize, &BufferCnt);
  free (Record);
  return ReturnBuffer;
}


int
main (
  void
  )
{
  char **ReturnBuffer;
  int  ReturnSize;

  ReturnBuffer = removeInvalidParentheses ("()())()", &ReturnSize);
  PrintStringArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = removeInvalidParentheses ("(a)())()", &ReturnSize);
  PrintStringArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = removeInvalidParentheses (")(", &ReturnSize);
  PrintStringArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = removeInvalidParentheses ("((())(()()xr(()()(", &ReturnSize);
  PrintStringArray (ReturnBuffer, ReturnSize);

}



