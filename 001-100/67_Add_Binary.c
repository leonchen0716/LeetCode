#include <stdio.h>
#include <stdLib.h>
#include <stdbool.h>


#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
//
// Given two binary strings a and b, return their sum as a binary string.
//
//
// Input: a = "11", b = "1"
// Output: "100"
//
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
char* addBinary(char * a, char * b){
  int  LenA;
  int  LenB;
  int  MaxLen;
  char *Ret;
  char Carry;
  char ValA;
  char ValB;
  int  IndexA;
  int  IndexB;
  int  Index;


  LenA = strlen (a);
  LenB = strlen (b);

  MaxLen = MAX (LenA, LenB) + 1;
  Ret = (char *)calloc (MaxLen + 1, sizeof (char));
  if (LenA == 1 && LenB == 1 && a[0] == '0' && b[0] == '0') {
    Ret[0] = '0';
    return Ret;
  }
  Carry = 0;
  IndexA = LenA - 1;
  IndexB = LenB - 1;
  for (Index = MaxLen - 1; Index >= 0; Index--) {
    if (IndexA >= 0) {
      ValA = a[IndexA] - '0';
      IndexA--;
    } else {
      ValA = 0;
    }
    if (IndexB >= 0) {
      ValB = b[IndexB] - '0';
      IndexB--;
    } else {
      ValB = 0;
    }
    Ret[Index] = ValA + ValB + '0' + Carry;
    if (Ret[Index] > '1') {
      Ret[Index] -= 2;
      Carry = 1;
    } else {
      Carry = 0;
    }
  }
  if (Ret[0] == '0') {
    for (Index = 0; Index < MaxLen; Index++) {
      Ret[Index] = Ret[Index + 1];
    }
  }
  return Ret;
}


void
main (
  void
  )
{
  printf ("%s\n", addBinary ("11", "1"));
  printf ("%s\n", addBinary ("10", "10"));
  printf ("%s\n", addBinary ("10000", "10"));
  printf ("%s\n", addBinary ("0", "0"));
}