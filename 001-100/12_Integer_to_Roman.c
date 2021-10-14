#include <stdio.h>
#include <stdbool.h>
char *mRomanChar[]={"", "", "", "M", "CM", "D", "CD", "C", "XC", "L", "XL", "X", "IX", "V", "IV", "I"};

char * intToRoman(int num){

  int     Index;
  char    *Result;
  int     DividValue;
  char    *Ptr;
  int     Temp;

  DividValue = 1000;

  Result = (char *)malloc (17);
  Index = 0;
  Ptr = Result;
  while (num !=0) {
    Temp = num / DividValue;
    if (Temp == 0) {
      DividValue /= 10;
      Index += 4;
      continue;
    }
    if (Temp == 9) {
      memcpy (Ptr, mRomanChar[Index], 2);
      Ptr += 2;
    } else if (Temp == 4) {
      memcpy (Ptr, mRomanChar[Index + 2], 2);
      Ptr += 2;
    } else if (Temp < 4) {
      while (Temp != 0) {
        memcpy (Ptr, mRomanChar[Index + 3], 1);
        Ptr += 1;
        Temp--;
      }
    } else {
      memcpy (Ptr, mRomanChar[Index + 1], 1);
      Ptr += 1;
      Temp -= 5;
      while (Temp != 0) {
        memcpy (Ptr, mRomanChar[Index + 3], 1);
        Ptr += 1;
        Temp--;
      }
    }
    num %= DividValue;
    DividValue /= 10;
    Index += 4;
  }
  *Ptr = 0;
  return Result;

}
main (
  void
  )
{
  int num1 = 3;
  int num2 = 4;
  int num3 = 9;
  int num4 = 58;
  int num5 = 1994;
  int num6 = 3021;

  printf ("The value %d is %s\n", num1, intToRoman (num1));
  printf ("The value %d is %s\n", num2, intToRoman (num2));
  printf ("The value %d is %s\n", num3, intToRoman (num3));
  printf ("The value %d is %s\n", num4, intToRoman (num4));
  printf ("The value %d is %s\n", num5, intToRoman (num5));
  printf ("The value %d is %s\n", num6, intToRoman (num6));
}