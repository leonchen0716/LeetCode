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
// We have two special characters:
//
// The first character can be represented by one bit 0.
// The second character can be represented by two bits (10 or 11).
// Given a binary array bits that ends with 0, return true if the last
// character must be a one-bit character.
//
// Runtime: 4 ms
// Memory Usage: 6 MB
//
bool isOneBitCharacter(int* bits, int bitsSize){
  int  Index;
  int  Count;

  if (bits[bitsSize - 1] == 1) {
    return false;
  }
  if (bitsSize == 1) {
    return true;
  }
  if (bits[bitsSize - 2] == 0) {
    return true;
  }
  Count = 1;
  for (Index = bitsSize - 3; Index >= 0; Index--) {
    if (bits[Index] == 0) {
      break;
    }
    Count++;
  }
  return (Count & 1) == 0;
}
//
// Example 1:
//
// Input: bits = [1,0,0]
// Output: true
// Explanation: The only way to decode it is two-bit character and one-bit character.
// So the last character is one-bit character.
// Example 2:
//
// Input: bits = [1,1,1,0]
// Output: false
// Explanation: The only way to decode it is two-bit character and two-bit character.
// So the last character is not one-bit character.
//
void
main (
  void
  )
{
  int  Nums1[] = {1,0,0};
  int  Nums2[] = {1,1,1,0};

  printf ("isOneBitCharacter is %s\n", isOneBitCharacter (Nums1, 3) ? "True" : "False");
  printf ("isOneBitCharacter is %s\n", isOneBitCharacter (Nums2, 4) ? "True" : "False");

}


