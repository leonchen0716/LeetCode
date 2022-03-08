#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <limits.h>
#include "uthash.h"

//
// You are given an integer num. You can swap two digits at most once to get the maximum valued number.
//
// Return the maximum valued number you can get.
//
// Runtime: 2 ms
// Memory Usage: 5.7 MB
//
int maximumSwap(int num){
  char Digits[9] = {0};
  int  Buckets[10] = {0};
  int  Index;
  int  DigitLen;
  int  BucketIndex;
  char  Temp;

  sprintf (Digits, "%d", num);
  DigitLen = strlen (Digits);
  for (Index = 0; Index < DigitLen; Index++) {
    Buckets[Digits[Index] - '0'] = Index;
  }

  for (Index = 0; Index < DigitLen; Index++) {
    for (BucketIndex = 9; BucketIndex  > Digits[Index] - '0'; BucketIndex--) {
      //
      // Only can do at most one swap so return it if doing swap.
      //
      if (Buckets[BucketIndex] > Index) {
        Temp = Digits[Index];
        Digits[Index] = Digits[Buckets[BucketIndex]];
        Digits[Buckets[BucketIndex]] = Temp;
        return atoi (Digits);
      }
    }
  }
  //
  // return NULL if needn't swap.
  //
  return num;
}
//
// Example 1:
//
// Input: num = 2736
// Output: 7236
// Explanation: Swap the number 2 and the number 7.
// Example 2:
//
// Input: num = 9973
// Output: 9973
// Explanation: No swap.
//
void
main (
  void
  )
{

  printf ("The vlaue is %d\n", maximumSwap (2736));
  printf ("The vlaue is %d\n", maximumSwap (9973));
}


