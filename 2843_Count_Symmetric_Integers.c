#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

// 
// You are given two positive integers low and high.
// 
// An integer x consisting of 2 * n digits is symmetric if the sum of the first n digits of x 
// is equal to the sum of the last n digits of x. Numbers with an odd number of digits are never symmetric.
// 
// Return the number of symmetric integers in the range [low, high].
// 
// Constraints:
// 
// 1 <= low <= high <= 104 
//
// Runtime   4 ms      Beats  82.61%
// Memory    9.10 MB   Beats  43.48%
//
int countSymmetricIntegers(int low, int high) {
  int   Index;
  int   Result;
  int   Left;
  int   Right;
  
  Result = 0;
  for (Index = low; Index <= high; Index++) {
    if (Index < 10 || (Index >= 100 && Index < 1000)) {
      continue;
    }
    if (Index < 100) {
      if (Index / 10 == Index % 10) {
        Result++;
      }
    } else {
      Left  = Index / 1000 + ((Index / 100) % 10);
      Right = (Index % 10) + ((Index % 100) / 10);
      if (Left == Right) {
        Result++;
      }
    }      
  }
  return Result;    
}




int
main (
  void
  )
{
  int  Result;
//  int  Logs1[5] =   {5,2,5,4,5};
//  int  Logs2[3] =   {2,1,2};
//  int  Logs3[4] =   {9,7,5,3};  
  // 
  // Example 1:
  // 
  // Input: low = 1, high = 100
  // Output: 9
  // Explanation: There are 9 symmetric integers between 1 and 100: 11, 22, 33, 44, 55, 66, 77, 88, and 99.
  // Example 2:
  // 
  // Input: low = 1200, high = 1230
  // Output: 4
  // Explanation: There are 4 symmetric integers between 1200 and 1230: 1203, 1212, 1221, and 1230.
  // 
  printf ("\n\n");

  Result = countSymmetricIntegers (1, 100);
  if (Result == 9) {
    printf ("The countSymmetricIntegers is 9 and result is passed.\n");
  } else {
    printf ("The minimum operation is 9 but the result is %d so it is failed.\n", Result);
  }
  
  Result = countSymmetricIntegers (1200, 1230);
  if (Result == 4) {
    printf ("The countSymmetricIntegers is 9 and result is passed.\n");
  } else {
    printf ("The minimum operation is 9 but the result is %d so it is failed.\n", Result);
  }

  
  return 0;
}