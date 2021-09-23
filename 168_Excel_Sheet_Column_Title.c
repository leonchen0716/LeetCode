#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define SWAP(x, y) \
    int tmp = x;\
    x = y;\
    y = tmp;
//
// Given an integer columnNumber, return its
// corresponding column title as it appears in an Excel sheet.
//
// Input: columnNumber = 1
// Output: "A"
//
// Input: columnNumber = 28
// Output: "AB"
//
// Input: columnNumber = 701
// Output: "ZY"
//
// Input: columnNumber = 2147483647
// Output: "FXSHRXW"

char * convertToTitle(int columnNumber){
  char   *Ret;
  int    Remainder;
  int    StrCount;
  int    Index;

  Ret = (char *)malloc (8);

  StrCount = 0;
  while (columnNumber != 0) {
    Remainder = (columnNumber - 1) % 26;
    Ret[StrCount++] = Remainder + 'A';
    columnNumber = (columnNumber - 1) / 26;
  }
  for (Index = 0; Index < StrCount / 2; Index++) {
    SWAP (Ret[Index], Ret[StrCount - 1 - Index]);
  }

  Ret[StrCount] = 0;
  return Ret;
}

void
main (
  void
  )
{
  printf ("The string is %s\n", convertToTitle (1));
  printf ("The string is %s\n", convertToTitle (28));
  printf ("The string is %s\n", convertToTitle (701));
  printf ("The string is %s\n", convertToTitle (2147483647));
  printf ("The string is %s\n", convertToTitle (52));
  printf ("The string is %s\n", convertToTitle (51));
  printf ("The string is %s\n", convertToTitle (53));
}
