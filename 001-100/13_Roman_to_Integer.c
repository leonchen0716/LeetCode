#include <stdio.h>
#include <stdbool.h>

typedef struct {
  char  RomanChar;
  int   Value;
} ROMAN_MAP;

#define ROMAN_MAP_SIZE   7
ROMAN_MAP mRomanMap [ROMAN_MAP_SIZE] = {{'M', 1000}, {'D', 500}, {'C', 100}, {'L', 50}, {'X', 10}, {'V', 5}, {'I', 1}};



int romanToInt(char * s){
  int Index;
  int Total;
  int PreVal;
  int Value;

  Total = 0;
  PreVal = 0;
  while (*s != 0) {
    for (Index = 0; Index < ROMAN_MAP_SIZE; Index++) {
      if (*s == mRomanMap[Index].RomanChar) {
        Value = mRomanMap[Index].Value;
        if (PreVal != 0 && PreVal < Value) {
          Total -=  PreVal;
        } else {
          Total +=  PreVal;
        }
        PreVal = Value;
        break;
      }
    }
    s++;
  }
  Total +=  PreVal;
  return Total;

}
main (
  void
  )
{
  char  *s1 = "III";
  char  *s2 = "IV";
  char  *s3 = "IX";
  char  *s4 = "LVIII";
  char  *s5 = "MCMXCIV";

  printf ("The string %s is %d\n", s1, romanToInt (s1));
  printf ("The string %s is %d\n", s2, romanToInt (s2));
  printf ("The string %s is %d\n", s3, romanToInt (s3));
  printf ("The string %s is %d\n", s4, romanToInt (s4));
  printf ("The string %s is %d\n", s5, romanToInt (s5));
}