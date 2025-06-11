#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

PrintTwoDimensionalArray (int ** matrix, int matrixSize, int matrixColSize) {

  int Row;
  int Col;

  printf ("\n ");
  for (Row = 0; Row < matrixSize; Row++) {
     printf ("    %c", Row + 'a');
  }
  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    printf ("%c", Row + 'a');
    for (Col = 0; Col < matrixColSize; Col++) {
       printf ("  %3d", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");

}

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %d", matrix[Row]);
  }
  printf ("\n");
}

//#define ODD_EVEN       2
//#define ODD_ODD        3
//#define EVEN_EVEN      0
//#define EVEN_ODD       1

//#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
//#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))


int GetState (int a, int b) {
  return ((a & 1) << 1) | (b & 1);
}

int MyMaxDifference (char *s, int a, int b, int k) {
  int Best[4] = {INT_MAX, INT_MAX, INT_MAX, INT_MAX};
  int CntA = 0;
  int CntB = 0;
  int PreA = 0;
  int PreB = 0;
  int Result;
  int Right;
  int Left;
  int LeftState;
  int RightState;
  int RequiredState;



  Left    = -1;
  Result  = INT_MIN;
  for (Right = 0; s[Right] != 0; Right++) {
    CntA += s[Right] == a ? 1 : 0;
    CntB += s[Right] == b ? 1 : 0;
    while (Right - Left >= k && CntB - 2 >= PreB) {
      LeftState = GetState (PreA, PreB);
      if (Best[LeftState] > PreA - PreB) {
        Best[LeftState] = PreA - PreB;
      }
      Left++;
      PreA += s[Left] == a ? 1 : 0;
      PreB += s[Left] == b ? 1 : 0;
    }
    RightState = GetState (CntA, CntB);
    RequiredState = RightState ^ 0b10;
    if (Best[RequiredState] != INT_MAX) {
      if (Result < CntA - CntB - Best[RequiredState]) {
        Result = CntA - CntB - Best[RequiredState];
      }
    }
  }
  return Result;
}
//
// You are given a string s and an integer k. Your task is to find the maximum difference between the frequency
// of two characters, freq[a] - freq[b], in a substring subs of s, such that:
//
// subs has a size of at least k.
// Character a has an odd frequency in subs.
// Character b has an even frequency in subs.
// Return the maximum difference.
//
// Note that subs can contain more than 2 distinct characters.
//
// Constraints:
//
// 3 <= s.length <= 3 * 10^4
// s consists only of digits '0' to '4'.
// The input is generated that at least one substring has a character with an even frequency and a character with an odd frequency.
// 1 <= k <= s.length
//
// Refere to https://leetcode.com/problems/maximum-difference-between-even-and-odd-frequency-ii/solutions/6831146/easy-to-understand-explanation-for-editorial-solution/?envType=daily-question&envId=2025-06-11
//
// Runtime  36   ms  Beats 75.00%
// Memory   9.95 MB  Beats 25.00%
//
int maxDifference(char* s, int k) {
  int a;
  int b;
  int Result;
  int Value;

  Result = INT_MIN;
  for (a = 0; a <= 4; a++) {
    for (b = 0; b <= 4; b++) {
      if (a != b) {
        Value = MyMaxDifference (s, a + '0', b + '0', k);
        if (Value > Result) {
          Result = Value;
        }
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
  int   Result;
  //
  //Example 1:
  //
  //Input: s = "12233", k = 4
  //
  //Output: -1
  //
  //Explanation:
  //
  //For the substring "12233", the frequency of '1' is 1 and the frequency of '3' is 2. The difference is 1 - 2 = -1.
  //
  //Example 2:
  //
  //Input: s = "1122211", k = 3
  //
  //Output: 1
  //
  //Explanation:
  //
  //For the substring "11222", the frequency of '2' is 3 and the frequency of '1' is 2. The difference is 3 - 2 = 1.
  //
  //Example 3:
  //
  //Input: s = "110", k = 3
  //
  //Output: -1
  //
  printf ("\n\n");

  Result = maxDifference ("12233", 4);
  if (Result == -1) {
    printf ("The test result is passed and the maxDifference () is %d\n", Result);
  } else {
    printf ("The test result is failed. the expected result of maxDifference () is %d but the result is %d\n", -1, Result);
  }

  Result = maxDifference ("1122211", 3);
  if (Result == 1) {
    printf ("The test result is passed and the maxDifference () is %d\n", Result);
  } else {
    printf ("The test result is failed. the expected result of maxDifference () is %d but the result is %d\n", 1, Result);
  }

  Result = maxDifference ("110", 3);
  if (Result == -1) {
    printf ("The test result is passed and the maxDifference () is %d\n", Result);
  } else {
    printf ("The test result is failed. the expected result of maxDifference () is %d but the result is %d\n", -1, Result);
  }

  return 0;
}