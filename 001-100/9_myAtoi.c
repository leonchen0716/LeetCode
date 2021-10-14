#include <stdio.h>


int myAtoi(char * s){
  int Index;
  char IsStart;
  char IsNegtive;
  char IsReadValue;
  long long Value;

  IsStart   = 1;
  IsNegtive = 0;
  IsReadValue = 0;
  Value = 0;

  for (Index = 0; s[Index] != 0; Index++) {
    if (s[Index] < '0' || s[Index] > '9') {
      if (isspace (s[Index])) {
        if (IsStart == 1) {
          continue;
        } else {
          return IsNegtive == 0 ? (int)Value : (int)(0ll - Value);
        }
      }
      IsStart = 0;
      if (s[Index] == '-') {
        if (IsReadValue == 0) {
          IsReadValue = 1;
          IsNegtive = 1;
          continue;
        } else {
          return IsNegtive == 0 ? (int)Value : (int)(0ll - Value);
        }
      }
      if (s[Index] == '+') {
        if (IsReadValue == 0) {
          IsReadValue = 1;
          IsNegtive = 0;
          continue;
        } else {
          return IsNegtive == 0 ? (int)Value : (int)(0ll - Value);
        }
      }
      return IsNegtive == 0 ? (int)Value : (int)(0ll - Value);
    }
    IsReadValue = 1;
    IsStart = 0;
    Value = Value * 10 + s[Index] - '0';

    if (IsNegtive == 0 && Value > 0x7FFFFFFF) {
      return 0x7FFFFFFF;
    }
    if (IsNegtive == 1 && Value > 0x80000000ll) {
      return -0x80000000;
    }

  }
  return IsNegtive == 0 ? (int)Value : (int)(0ll - Value);
}
int
main (
  void
  )
{
  char *String1 = "42";
  char *String2 = "   -42";
  char *String3 = "4193 with words";
  char *String4 = "words and 987";
  char *String5 = "-91283472332";
  char *String6 = "3.14159";
  char *String7 = "+-12";
  char *String8 = "+1-2";
  char *String9 = "  -0012a42";
  char *String10 = "0  123";



  printf ("The Value is %d\n", myAtoi (String1));
  printf ("The Value is %d\n", myAtoi (String2));
  printf ("The Value is %d\n", myAtoi (String3));
  printf ("The Value is %d\n", myAtoi (String4));
  printf ("The Value is %d\n", myAtoi (String5));
  printf ("The Value is %d\n", myAtoi (String6));
  printf ("The Value is %d\n", myAtoi (String7));
  printf ("The Value is %d\n", myAtoi (String8));
  printf ("The Value is %d\n", myAtoi (String9));
  printf ("The Value is %d\n", myAtoi (String10));
}