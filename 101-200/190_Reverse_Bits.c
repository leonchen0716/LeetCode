#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

//
// Reverse bits of a given 32 bits unsigned integer.
//
// Note:
//
// Note that in some languages, such as Java, there is no unsigned integer type. In this case,
// both input and output will be given as a signed integer type. They should not affect your
// implementation, as the integer's internal binary representation is the same, whether it is
// signed or unsigned.
// In Java, the compiler represents the signed integers using 2's complement notation.
// Therefore, in Example 2 above, the input represents the signed integer -3 and the output
// represents the signed integer -1073741825.
//
// Input: n = 00000010100101000001111010011100
// Output:    964176192 (00111001011110000010100101000000)
// Explanation: The input binary string 00000010100101000001111010011100 represents the unsigned integer 43261596,
//   so return 964176192 which its binary representation is 00111001011110000010100101000000.
//
// Runtime: 2 ms
// Memory Usage: 5.4 MB
//
uint32_t reverseBits(uint32_t n) {
#if 0
  uint32_t  Result;
  int       Index;

  Result = 0;
  for (Index = 0; Index < 32; Index++) {
    Result <<= 1;
    Result |= ((n >> Index) & 1);
  }
  return Result;
#endif
#if 0
  //
  // Runtime: 5 ms
  // Memory Usage: 5.6 MB
  //
  uint32_t  Result;
  int       Index;

  Result = 0;
  for (Index = 0; Index < 32; Index++) {
    Result <<= 1;
    Result |= (n & 1);
    n >>= 1;
  }
  return Result;
#endif
  //
  //  Runtime 0 ms
  //  Beats 100.00% of users with C
  //  Memory 5.35 MB
  //  Beats 40.83% of users with C
  //
  int  Result;
  int  Index;

  Result = 0;

  for (Index = 0; Index < 32; Index++) {
    Result |= ((n >> Index) & 1) << (31 - Index);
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

  printf ("The value is %d\n", Num1);
  PrintUintWithBinaryFormat (Num1);
  Num1 = reverseBits (Num1);
  printf ("The value is %d\n", Num1);
  PrintUintWithBinaryFormat (Num1);
  Num1 = reverseBits (Num1);
  printf ("The value is %d\n", Num1);
  PrintUintWithBinaryFormat (Num1);

  Num1 = Num2;
  printf ("The value is %u\n", Num1);
  PrintUintWithBinaryFormat (Num1);
  Num1 = reverseBits (Num1);
  printf ("The value is %u\n", Num1);
  PrintUintWithBinaryFormat (Num1);
  Num1 = reverseBits (Num1);
  printf ("The value is %u\n", Num1);
  PrintUintWithBinaryFormat (Num1);
}