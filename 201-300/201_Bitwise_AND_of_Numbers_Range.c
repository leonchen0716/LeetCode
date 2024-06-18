#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

#define SWAP(x, y) \
    unsigned int tmp = x;\
    x = y;\
    y = tmp;
#if 0
//
// Given two integers left and right that represent the range [left, right],
// return the bitwise AND of all numbers in this range, inclusive.
//
// Input: left = 5, right = 7
// Output: 4
//
// Input: left = 0, right = 0
// Output: 0
//
// Input: left = 1, right = 2147483647
// Output: 0
//
int rangeBitwiseAnd(int left, int right){
  //
  // 1. Any bit AND with 0 than it will be 0.
  // 2. If any bit the larger number is 1 and the smaller number is 0.
  //    it must have number the remaining bits are all 0
  //
  //    0b00001111 and 0b00001011 . you must can find 1100 or 11100...
  //    in the range to make remaing part is 0. so it will be 8.
  //
  //    0b11111111 and 0b00001011
  //    we can find b10000000 to AND 0b00001011 so it will be 0.
  //
  int             Index;
  unsigned int    Result;
  unsigned int    Large;
  unsigned int    Small;

  Large = (unsigned int)right;
  Small = (unsigned int)left;

  if (Large < Small) {
    SWAP (Large, Small);
  }

  Result = 0;
  for (Index = 31; Index >= 0; Index--) {
    if ((Large & (1u << Index)) != 0) {
      if ((Small & (1u << Index)) == 0) {
        break;
      }
      Result |= (1u << Index);
    }
  }
  return (int)Result;
}
#endif
#if 1
//
// Given two integers left and right that represent the range [left, right],
// return the bitwise AND of all numbers in this range, inclusive.
//
// Input: left = 5, right = 7
// Output: 4
//
// Input: left = 0, right = 0
// Output: 0
//
// Input: left = 1, right = 2147483647
// Output: 0
//
int rangeBitwiseAnd(int left, int right){
//  //
//  // 1. Any bit AND with 0 than it will be 0.
//  // 2. If any bit the larger number is 1 and the smaller number is 0.
//  //    it must have number the remaining bits are all 0
//  //
//  //    0b00001111 and 0b00001011 . you must can find 1100 or 11100...
//  //    in the range to make remaing part is 0. so it will be 8.
//  //
//  //    0b11111111 and 0b00001011
//  //    we can find b10000000 to AND 0b00001011 so it will be 0.
//  //
//  int    Index;
//  int    Result;
//
//  Result = 0;
//  for (Index = 31; Index >= 0; Index--) {
//    if (((right >> Index) & 1) == 1) {
//      if (((left >> Index) & 1) == 0) {
//        break;
//      }
//      Result |= (1 << Index);
//    }
//  }
//  return Result;
  while (left < right) {
    right &= right - 1;
  }
  return right;
}
#endif

void
main (
  void
  )
{
  printf ("The AND value is %d\n", rangeBitwiseAnd (5, 7));
  printf ("The AND value is %d\n", rangeBitwiseAnd (0, 0));
  printf ("The AND value is %d\n", rangeBitwiseAnd (1, 2147483647));
  printf ("The AND value is %d\n", rangeBitwiseAnd (0x0B, 0xFF));
  printf ("The AND value is %d\n", rangeBitwiseAnd (0x0B, 0x0C));
}