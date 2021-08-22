#include <stdio.h>
#include <stdLib.h>
#include <stdbool.h>


#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))

#define START_STATE                     0
#define POSITIVE_NEGATIVE_STATE         1
#define NUMBER_STATE                    2
#define DOT_STATE                       3
#define EXPONENTIAL_STATE               4
#define DOT_NUMBER_STATE                5
#define EXP_POSITIVE_NEGATIVE_STATE     6
#define EXP_NUMBER_STATE                7
#define DOT_EXPONENTIAL_STATE           8

//
// Given a non-empty array of decimal digits representing a non-negative integer, increment one to the integer.
// The digits are stored such that the most significant digit is at the head of the list, and each element
// in the array contains a single digit.
// You may assume the integer does not contain any leading zero, except the number 0 itself.
//
//
//Input: digits = [1,2,3]
//Output: [1,2,4]
//Explanation: The array represents the integer 123.
//
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* plusOne(int* digits, int digitsSize, int* returnSize){

  int Index;
  int *ReturnBuffer;
  int Carry;

  for (Index = 0; Index < digitsSize; Index++) {
    if (digits[Index] != 9) {
      break;
    }
  }
  if (Index == digitsSize) {
    ReturnBuffer = (int *) calloc (digitsSize + 1, sizeof (int));
    ReturnBuffer[0] = 1;
    *returnSize = digitsSize + 1;
    return ReturnBuffer;
  }
  *returnSize = digitsSize;
  ReturnBuffer = (int *) calloc (digitsSize, sizeof (int));
  for (Index = 0; Index < digitsSize; Index++) {
    ReturnBuffer[Index] = digits[Index];
  }

  ReturnBuffer[digitsSize - 1] += 1;
  Carry = 0;
  for (Index = digitsSize - 1; Index >= 0; Index--) {
    ReturnBuffer[Index] += Carry;
    if (ReturnBuffer[Index] > 9) {
      ReturnBuffer[Index] -= 10;
      Carry = 1;
    } else {
      Carry = 0;
    }
  }
  return ReturnBuffer;
}


int
main (
  void
  )
{
  int Num1[3] = {1, 2, 3};
  int Num2[4] = {4, 3, 2, 1};
  int Num3[1] = {0};
  int Num4[4] = {9, 9, 9, 9};
  int ReturnSize;
  int *ReturnBuffer;
  int Index;

  ReturnBuffer = plusOne (Num1, 3, &ReturnSize);
  printf ("\n");
  for (Index = 0; Index < ReturnSize; Index++) {
    printf ("  %d", ReturnBuffer[Index]);
  }

  ReturnBuffer = plusOne (Num2, 4, &ReturnSize);
  printf ("\n");
  for (Index = 0; Index < ReturnSize; Index++) {
    printf ("  %d", ReturnBuffer[Index]);
  }

  ReturnBuffer = plusOne (Num3, 1, &ReturnSize);
  printf ("\n");
  for (Index = 0; Index < ReturnSize; Index++) {
    printf ("  %d", ReturnBuffer[Index]);
  }

  ReturnBuffer = plusOne (Num4, 4, &ReturnSize);
  printf ("\n");
  for (Index = 0; Index < ReturnSize; Index++) {
    printf ("  %d", ReturnBuffer[Index]);
  }
}