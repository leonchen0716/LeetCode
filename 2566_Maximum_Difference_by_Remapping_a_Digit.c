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

void lexicalOrderHelp (int Value, int *UsedSize, int *Buffer, int Max) {
  int  Index;

  if (Value > Max) {
    return;
  }
  Buffer[(*UsedSize)++] = Value;
  Value *= 10;
  for (Index = Value; Index <= Value + 9; Index++) {
    lexicalOrderHelp (Index, UsedSize, Buffer, Max);
  }
}
#if 0
//
// You are given an integer num. You know that Bob will sneakily remap one of the 10 possible digits (0 to 9) to another digit.
//
// Return the difference between the maximum and minimum values Bob can make by remapping exactly one digit in num.
//
// Notes:
//
// When Bob remaps a digit d1 to another digit d2, Bob replaces all occurrences of d1 in num with d2.
// Bob can remap a digit to itself, in which case num does not change.
// Bob can remap different digits for obtaining minimum and maximum values respectively.
// The resulting number after remapping can contain leading zeroes.
//
// Constraints:
//
// 1 <= num <= 10^8
//
// Runtime 0     ms    Beats  100.00%
// Memory  7.97  MB    Beats  33.33%
//
int minMaxDifference(int num) {
  int  Index;
  int  StartIndex;
  int  MaxArray[10];
  int  MinArray[10];
  int  Max;
  int  Min;
  int  ChangeValue;
  bool Found;

  //
  // int to array and copy the array data to another array....
  //
  for (Index = 9; num != 0; Index--) {
    MaxArray[Index] = num % 10;
    num /= 10;
  }
  StartIndex = Index + 1;
  memcpy (MinArray, MaxArray, sizeof (MaxArray));

  //
  // For MaxArray.
  // 1. Replace the highesst decimal value is not 9 to 9 and store this
  //    value the change all of these values to 9
  // 2. Covert this array to int.
  //
  for (Index = StartIndex; Index <= 9; Index++) {
    if (!Found ) {
      if (MaxArray[Index] != 9) {
        Found = true;
        ChangeValue = MaxArray[Index];
        MaxArray[Index] = 9;
      }
    } else if (ChangeValue == MaxArray[Index]) {
      MaxArray[Index] = 9;
    }
  }
  Max = 0;
  for (Index = StartIndex; Index <= 9; Index++) {
    Max *= 10;
    Max += MaxArray[Index];
  }

  //
  // For MaxArray.
  // 1. Replace the highest decimal value 0 and store this
  //    value the change all of these values to 0
  // 2. Covert this array to int.
  //
  for (Index = StartIndex; Index <=9; Index++) {
    if (Index == StartIndex) {
      ChangeValue = MinArray[Index];
      MinArray[Index] = 0;
    } else if (ChangeValue == MinArray[Index]) {
      MinArray[Index] = 0;
    }
  }

  Min = 0;
  for (Index = StartIndex; Index <= 9; Index++) {
    Min *= 10;
    Min += MinArray[Index];
  }

  return Max - Min;
}
#endif

//
// You are given an integer num. You know that Bob will sneakily remap one of the 10 possible digits (0 to 9) to another digit.
//
// Return the difference between the maximum and minimum values Bob can make by remapping exactly one digit in num.
//
// Notes:
//
// When Bob remaps a digit d1 to another digit d2, Bob replaces all occurrences of d1 in num with d2.
// Bob can remap a digit to itself, in which case num does not change.
// Bob can remap different digits for obtaining minimum and maximum values respectively.
// The resulting number after remapping can contain leading zeroes.
//
// Constraints:
//
// 1 <= num <= 10^8
//
// Runtime 0     ms  Beats  100.00%
// Memory  8.00  MB   Beats  9.52%
//
int minMaxDifference(int num) {
  int  Index;
  char  MaxStr[10];
  char  MinStr[10];
  int  ChangeValue;
  bool Found;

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
  Found = false;
  for (Index = 0; MaxStr[Index] != 0; Index++) {
    if (!Found ) {
      if (MaxStr[Index] != '9') {
        Found = true;
        ChangeValue = MaxStr[Index];
        MaxStr[Index] = '9';
      }
    } else if (ChangeValue == MaxStr[Index]) {
      MaxStr[Index] = '9';
    }
  }
  //
  // For MinStr.
  // Replace the highest decimal value 0 and store this
  // value the change all of these values to 0
  //
  for (Index = 0; MinStr[Index] != 0; Index++) {
    if (Index == 0) {
      ChangeValue = MinStr[Index];
      MinStr[Index] = '0';
    } else if (ChangeValue == MinStr[Index]) {
      MinStr[Index] = '0';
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
  //  Example 1:
  //
  //  Input: num = 11891
  //  Output: 99009
  //  Explanation:
  //  To achieve the maximum value, Bob can remap the digit 1 to the digit 9 to yield 99899.
  //  To achieve the minimum value, Bob can remap the digit 1 to the digit 0, yielding 890.
  //  The difference between these two numbers is 99009.
  //  Example 2:
  //
  //  Input: num = 90
  //  Output: 99
  //  Explanation:
  //  The maximum value that can be returned by the function is 99 (if 0 is replaced by 9) and the minimum value that can be returned by the function is 0 (if 9 is replaced by 0).
  //  Thus, we return 99.
  //
  printf ("\n\n");

  Result = minMaxDifference (11891);
  if (Result == 99009) {
    printf ("The test result is passed and the data is %d\n", Result);
  } else {
    printf ("The test result is failed. the expected data is %d, but the result is %d\n",99009, Result);
  }

  Result = minMaxDifference (90);
  if (Result == 99) {
    printf ("The test result is passed and the data is %d\n", Result);
  } else {
    printf ("The test result is failed. the expected data is %d, but the result is %d\n",99, Result);
  }

  return 0;
}