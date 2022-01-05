#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>



//int minCut(char * s){
//
//  int  StrLen;
//  int  Index;
//
//  if (s == NULL || s[0] == 0 || s[1] == 0) {
//    return 0;
//  }
//  if (s[2] == 0) {
//    return 1;
//  }
//  StrLen = strlen (s);
//
//  for (Index = 0; Index < StrLen - 1; Index++) {
//    if (Ispalindrome (&s[0], Index) && Ispalindrome (&s[Index + 1], StrLen - Index - 2)) {
//      return Index;
//    }
//  }
//  return 0;
//}
#if 0
int   BaseSize;
char  ***ReturnBuffer;


bool Ispalindrome (char *Str, int End) {
  int Right;
  int Left;

  if (End < 0) {
    return false;
  }
  Left = 0;
  Right = End;
  while (Right > Left) {
    if (Str[Left] != Str[Right]) {
      return false;
    }
    Right--;
    Left++;
  }
  return true;
}

void Helper (char * s, int* returnSize, int** returnColumnSizes, char **Current, int Count) {

  int  Index;
  int  Len;

  if (*s == 0) {
    if (*returnSize == BaseSize) {
      BaseSize *= 2;
      ReturnBuffer = (char ***)realloc(ReturnBuffer, BaseSize * sizeof(char **));
      *returnColumnSizes = (int *)realloc (*returnColumnSizes, BaseSize * sizeof (int));
    }
    ReturnBuffer[*returnSize] = (char**)malloc(sizeof(char*) * Count);
    for(Index = 0; Index < Count; Index++) {
      ReturnBuffer[*returnSize][Index] = (char*)malloc (strlen (Current[Index]) + 1);
      strcpy(ReturnBuffer[*returnSize][Index], Current[Index]);
    }
    (*returnColumnSizes)[*returnSize] = Count;
    (*returnSize)++;
    return;
  }

  Len = strlen (s) + 1;
  for (Index = 0; Index < Len; Index++) {
    if (!Ispalindrome (s, Index)) {
      continue;
    }
    memcpy (Current[Count], s, Index + 1);
    Current[Count][Index + 1] = 0;
    Helper (s + Index + 1, returnSize, returnColumnSizes, Current, Count + 1);
  }
}

//
// using Backtracking algorithm.
//
/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
char *** partition(char * s, int* returnSize, int** returnColumnSizes){

  int   Len;
  int   Index;
  char  **Current;

  //
  // improve current DFS solution to add DP array to record the palindrome result.
  //
  if (s == NULL || s[0] == 0) {
    return NULL;
  }
  BaseSize = 0x10;
  *returnSize = 0;
  *returnColumnSizes = (int *) malloc (BaseSize * sizeof (int));
  ReturnBuffer = (char ***) malloc (BaseSize * sizeof (char **));
  Current = (char **) malloc (0x11 * sizeof (char *));
  for (Index = 0; Index < 0x11; Index++) {
    Current[Index] = (char *) malloc (0x11 * sizeof (char));
  }


  Helper (s, returnSize, returnColumnSizes, Current, 0);

  return ReturnBuffer;
}

#endif

int   BaseSize;
char  ***ReturnBuffer;
int   Dp[16][16];


bool Ispalindrome (char *Str, int Start, int End) {
  int Right;
  int Left;

  if (End < 0) {
    return false;
  }
  if (Dp[Start][End] != 0) {
    return Dp[Start][End] == 1;
  }
  Left = Start;
  Right = End;
  while (Right > Left) {
    if (Str[Left] != Str[Right]) {
      Dp[Start][End] = -1;
      return false;
    }
    Right--;
    Left++;
  }
  Dp[Start][End] = 1;
  return true;
}

void Helper (char * s, int Start, int End, int* returnSize, int** returnColumnSizes, char **Current, int Count) {

  int  Index;
  int  Len;

  if (Start == End) {
    if (*returnSize == BaseSize) {
      BaseSize *= 2;
      ReturnBuffer = (char ***)realloc(ReturnBuffer, BaseSize * sizeof(char **));
      *returnColumnSizes = (int *)realloc (*returnColumnSizes, BaseSize * sizeof (int));
    }
    ReturnBuffer[*returnSize] = (char**)malloc(sizeof(char*) * Count);
    for(Index = 0; Index < Count; Index++) {
      ReturnBuffer[*returnSize][Index] = (char*)malloc (strlen (Current[Index]) + 1);
      strcpy(ReturnBuffer[*returnSize][Index], Current[Index]);
    }
    (*returnColumnSizes)[*returnSize] = Count;
    (*returnSize)++;
    return;
  }


  for (Index = Start; Index < End; Index++) {
    if (!Ispalindrome (s, Start, Index)) {
      continue;
    }
    memcpy (Current[Count], &s[Start], Index - Start +  1);
    Current[Count][Index - Start +  1] = 0;
    Helper (s, Index + 1, End, returnSize, returnColumnSizes, Current, Count + 1);
  }
}

//
// using Backtracking algorithm.
//
/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
// Runtime: 543 ms
// Memory Usage: 84.1 MB
//
char *** partition(char * s, int* returnSize, int** returnColumnSizes){

  int   Len;
  int   Index;
  char  **Current;
  int   Row;
  int   Col;


  if (s == NULL || s[0] == 0) {
    return NULL;
  }
  BaseSize = 0x10;
  *returnSize = 0;
  *returnColumnSizes = (int *) malloc (BaseSize * sizeof (int));
  ReturnBuffer = (char ***) malloc (BaseSize * sizeof (char **));
  Current = (char **) malloc (0x11 * sizeof (char *));
  for (Index = 0; Index < 0x11; Index++) {
    Current[Index] = (char *) malloc (0x11 * sizeof (char));
  }
  for (Row = 0; Row < 16; Row++) {
    for (Col = 0; Col < 16; Col++) {
      Dp[Row][Col] = 0;
    }
  }
  Len = strlen (s);
  Helper (s, 0, Len, returnSize, returnColumnSizes, Current, 0);

  return ReturnBuffer;
}

void
main (
  void
  )
{
  char   *Str1 = "aab";
  char   *Str2 = "aabb";
  int    ReturnSize;
  int    *ReturnColSizes;
  char   ***ReturnBuffer;
  int    Index;
  int    IndexCol;

  ReturnBuffer = partition (Str1, &ReturnSize, &ReturnColSizes);

  printf ("The Return Size is %d\n", ReturnSize);

  for (Index = 0; Index < ReturnSize; Index++) {
    printf ("[");
    for (IndexCol = 0; IndexCol < ReturnColSizes[Index]; IndexCol++) {
       printf ("  \"%s\"", ReturnBuffer[Index][IndexCol]);
    }
    printf (" ]\n");
  }

  ReturnBuffer = partition (Str2, &ReturnSize, &ReturnColSizes);

  printf ("The Return Size is %d\n", ReturnSize);

  for (Index = 0; Index < ReturnSize; Index++) {
    printf ("[");
    for (IndexCol = 0; IndexCol < ReturnColSizes[Index]; IndexCol++) {
       printf ("  \"%s\"", ReturnBuffer[Index][IndexCol]);
    }
    printf (" ]\n");
  }
//  printf ("The minCut(\"aab\") is %d\n", minCut("aab"));
}