#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
//
// Given an integer array nums where every element appears three times except
// for one, which appears exactly once. Find the single element and return it.
//
// You must implement a solution with a linear runtime complexity and use
// only constant extra space.
//
//
// Input: nums = [2,2,3,2]
// Output: 3
//
// Input: nums = [0,1,0,1,0,1,99]ms = [4,1,2,1,2]
// Output: 99
//
//Input: nums = [1]
//Output: 1
//

int singleNumber(int* nums, int numsSize){
//
// Runtime -- 9ms
//
#if 0
  unsigned int  Result;
  int          Index;
  int          Bit;
  int          Count;

  //
  // Calculate the count of every bit. if it is not a multiple of 3.
  // must have a value appears only once have this bit.
  // Add all of values then the result is what we want.
  //
  Result = 0;
  for (Bit = 0; Bit < 32; Bit++) {
    Count = 0;
    for (Index = 0; Index < numsSize; Index++) {
      if (((unsigned int)nums[Index] >> Bit & 1) != 0) {
        Count++;
      }
    }
    if (Count % 3 != 0) {
      Result |= (1U << Bit);
    }
  }

  return (int)Result;
#endif
//
// Runtime -- 10ms
//
#if 0
  //
  // The idea is use ^ to find the vlaue only opear once.
  // <1> 0 ^ value will be value. 0 ^ value ^ value will be 0. 0 ^ value ^ value ^ value will be Value.
  //     We need have a way to change 0 ^ value ^ value ^ value to 0. this is why need & ~three.
  // <2> 0 ^ Value & Value is Value. This is case for the value apear twice. Also need clear to 0.
  //     if three is not 0;
  // <3> three is both one and two is enabled. we can use binary to see it. one is bit 0  and two is bit 1
  //     01, 10, 11. Once 11 apears, we need clear 01 and 10 case to indicate it is three case.
  //
  int one = 0, two = 0, three = 0;
  for (int i = 0; i < numsSize; ++i) {
      two |= one & nums[i];
      one ^= nums[i];
      three = one & two;
      one &= ~three;
      two &= ~three;
  }
  return one;
#endif
//
// Runtime -- 4ms
//
  //
  // The idea is similar with previous solution. using 01, 10 and 11 to see it.
  // 00 (+) 1 = 01
  // 01 (+) 1 = 10
  // 10 (+) 1 = 00 ( mod 3)
  //
  int a = 0, b = 0;
  for (int i = 0; i < numsSize; ++i) {
      b = (b ^ nums[i]) & ~a;
      a = (a ^ nums[i]) & ~b;
  }
  return b;

}
int
main (
  void
  )
{
  int  Num1[4] = {2,2,3,2};
  int  Num2[7] = {0,1,0,1,0,1,99};
//  int  Num3[1] = {1};
//  int  Num4[9] = {3,6,7,8,9,3,6,7,8};


  printf ("The candy sum is %d\n", singleNumber (Num1, sizeof(Num1) /sizeof(int)));
  printf ("The candy sum is %d\n", singleNumber (Num2, sizeof(Num2) / sizeof(int)));
//  printf ("The candy sum is %d\n", singleNumber (Num3, sizeof(Num3) / sizeof(int)));
//  printf ("The candy sum is %d\n", singleNumber (Num4, sizeof(Num4) / sizeof(int)));
}