#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "uthash.h"
//
// The Hamming distance between two integers is the number of positions at which
// the corresponding bits are different.
//
// Given two integers x and y, return the Hamming distance between them.
//
// Runtime: 0 ms
// Memory Usage: 5.7 MB
//
int hammingDistance(int x, int y){
  int  Index;
  int  Count;
  int  Result;

  Result = x ^ y;
  Count = 0;
  for (Index = 0; Index < 31; Index++) {
    if (Result & 1 != 0) {
      Count++;
    }
    Result >>= 1;
  }

  return Count;
}
//
// Example 1:
//
// Input: x = 1, y = 4
// Output: 2
// Explanation:
// 1   (0 0 0 1)
// 4   (0 1 0 0)
//        ¡ô   ¡ô
// The above arrows point to positions where the corresponding bits are different.
// Example 2:
//
// Input: x = 3, y = 1
// Output: 1
//
void
main (
  void
  )
{

  printf ("hammingDistance is %d\n", hammingDistance (1, 4));
  printf ("hammingDistance is %d\n", hammingDistance (3, 1));

}
