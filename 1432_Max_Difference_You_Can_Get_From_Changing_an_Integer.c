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

//
// You are given an integer num. You will apply the following steps to num two separate times:
//
// Pick a digit x (0 <= x <= 9).
// Pick another digit y (0 <= y <= 9). Note y can be equal to x.
// Replace all the occurrences of x in the decimal representation of num by y.
// Let a and b be the two results from applying the operation to num independently.
//
// Return the max difference between a and b.
//
// Note that neither a nor b may have any leading zeros, and must not be 0.
//
// Constraints:
//
// 1 <= num <= 10^8
//
// Runtime 0    ms  Beats  100.00%
// Memory  8.20 MB  Beats  -%
//
int maxDiff(int num) {
  int  Index;
  char  MaxStr[10];
  char  MinStr[10];
  int  ChangeValue;
  bool ReplaceToZero;

  //
  // int to string and copy to another string.
  //
  sprintf(MaxStr, "%d", num);
  strcpy (MinStr, MaxStr);
  //
  // For MaxStr:
  // Replace the highesst decimal value is not 9 to 9 and store this
  // value the change all of these values to 9
  //
  for (Index = 0; MaxStr[Index] == '9'; Index++);
  ChangeValue = MaxStr[Index];
  for (; MaxStr[Index] != 0; Index++) {
    if (ChangeValue == MaxStr[Index]) {
      MaxStr[Index] = '9';
    }
  }
  //
  // For MinStr.
  // if leading character is not '1'. Replace all of this character in string  to '1'
  // if leading character is '1', find the first character in this string is not '0' or '1'
  // and replace this character to '0'
  //
  Index = 0;
  if (MinStr[0] == '1') {
    for (; MinStr[Index] == '1' || MinStr[Index] == '0'; Index++);
    ChangeValue = MinStr[Index];
    ReplaceToZero = true;
  } else {
    ChangeValue = MinStr[0];
    ReplaceToZero = false;
  }
  for (; MinStr[Index] != 0; Index++) {
    if (ChangeValue == MinStr[Index]) {
      if (ReplaceToZero) {
        MinStr[Index] = '0';
      } else {
        MinStr[Index] = '1';
      }
    }
  }
  return atoi (MaxStr) - atoi (MinStr);
}

int
main (
  void
  )
{
  int Result;
  //
  // Example 1:
  //
  // Input: num = 555
  // Output: 888
  // Explanation: The first time pick x = 5 and y = 9 and store the new integer in a.
  // The second time pick x = 5 and y = 1 and store the new integer in b.
  // We have now a = 999 and b = 111 and max difference = 888
  // Example 2:
  //
  // Input: num = 9
  // Output: 8
  // Explanation: The first time pick x = 9 and y = 9 and store the new integer in a.
  // The second time pick x = 9 and y = 1 and store the new integer in b.
  // We have now a = 9 and b = 1 and max difference = 8
  //
  printf ("\n\n");

  Result = maxDiff (555);
  if (Result == 888) {
    printf ("The test result is passed and the data is %d\n", Result);
  } else {
    printf ("The test result is failed. the expected data is %d, but the result is %d\n",888, Result);
  }

  Result = maxDiff (9);
  if (Result == 8) {
    printf ("The test result is passed and the data is %d\n", Result);
  } else {
    printf ("The test result is failed. the expected data is %d, but the result is %d\n",8, Result);
  }

  return 0;
}