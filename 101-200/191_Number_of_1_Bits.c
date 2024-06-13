#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
//
// Write a function that takes an unsigned integer and returns the number of '1' bits
// it has (also known as the Hamming weight).
//
// Note:
//
// Note that in some languages, such as Java, there is no unsigned integer type. In this
// case, the input will be given as a signed integer type. It should not affect your
// implementation, as the integer's internal binary representation is the same, whether it
// is signed or unsigned.
// In Java, the compiler represents the signed integers using 2's complement notation. Therefore,
// in Example 3, the input represents the signed integer. -3.
//
// Input: n = 00000000000000000000000000001011
// Output: 3
// Explanation: The input binary string 00000000000000000000000000001011 has a total of three '1' bits.
//
// Input: n = 00000000000000000000000010000000
// Output: 1
// Explanation: The input binary string 00000000000000000000000010000000 has a total of one '1' bit.
//
// Input: n = 11111111111111111111111111111101
// Output: 31
// Explanation: The input binary string 11111111111111111111111111111101 has a total of thirty one '1' bits.
//
int hammingWeight(uint32_t n) {
#if 0
  int  Result;
  int  Index;

  Result = 0;
  for (Index = 0; Index < 32; Index++) {
    if ((n >> Index) & 1) {
      Result++;
    }
  }
  return Result;
#endif
  //
  // Practice on 2024/06/13
  //
  int  Result;
  int  Index;

  Result = 0;
  for (Index = 0; Index < 32; Index++) {
    Result +=  ((n >> Index) & 1);
  }
  return Result;
}
void PrintUintWithBinaryFormat (uint32_t Num) {
  int Index;

  printf ("0b");
  for (Index = 31; Index >= 0; Index--) {
    printf ("%d", (Num >> Index) & 1);
  }
  printf ("\n");
}





int
main (
  void
  )
{
  uint32_t Num1;
  uint32_t Num2;

  Num1 = 0b00000010100101000001111010011100;
  Num2 = 0b11111111111111111111111111111101;

  printf ("The hammingWeight is %d\n", hammingWeight (Num1));
  printf ("The hammingWeight is %d\n", hammingWeight (Num2));
}