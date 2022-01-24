#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

void GetRealImagi (char *Str, int *Real, int *Imagi) {
  char *Ptr;
  char *Ptr2;

  Ptr = strchr (Str, '+');
  *Ptr = 0;
  *Real = atoi (Str);
  *Ptr = '+';
  Ptr2 = strchr (Ptr + 1, 'i');
  *Ptr2 = 0;
  *Imagi = atoi (Ptr + 1);
  *Ptr = 'i';

}
//
// A complex number can be represented as a string on the form "real+imaginaryi" where:
//
// real is the real part and is an integer in the range [-100, 100].
// imaginary is the imaginary part and is an integer in the range [-100, 100].
// i2 == -1.
// Given two complex numbers num1 and num2 as strings, return a string of the complex number that represents their multiplications.
//
char * complexNumberMultiply(char * num1, char * num2){
  int   AReal;
  int   BReal;
  int   AImagi;
  int   BImagi;
  char  *Ret;

  Ret = malloc (30);

  GetRealImagi (num1, &AReal, &AImagi);
  GetRealImagi (num2, &BReal, &BImagi);

  sprintf (Ret, "%d+%di", AReal * BReal - AImagi * BImagi, AReal * BImagi + AImagi * BReal);
  return Ret;
}
//
// Input: num1 = "1+1i", num2 = "1+1i"
// Output: "0+2i"
// Explanation: (1 + i) * (1 + i) = 1 + i2 + 2 * i = 2i, and you need convert it to the form of 0+2i.
// Example 2:
//
// Input: num1 = "1+-1i", num2 = "1+-1i"
// Output: "0+-2i"
// Explanation: (1 - i) * (1 - i) = 1 + i2 - 2 * i = -2i, and you need convert it to the form of 0+-2i.
//
main (
  void
  )
{
  printf ("complexNumberMultiply is %s\n", complexNumberMultiply ("1+1i", "1+1i"));
  printf ("complexNumberMultiply is %s\n", complexNumberMultiply ("1+-1i", "1+-1i"));
}