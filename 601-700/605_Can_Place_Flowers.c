#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

//
// You have a long flowerbed in which some of the plots are planted, and some are not. However, flowers cannot be planted in adjacent plots.
//
// Given an integer array flowerbed containing 0's and 1's, where 0 means empty and 1 means not empty, and an integer n, return if n new flowers
// can be planted in the flowerbed without violating the no-adjacent-flowers rule.
//
// Runtime: 32 ms
// Memory Usage: 7 MB
//
bool canPlaceFlowers(int* flowerbed, int flowerbedSize, int n){
  int  Zeros;
  int  Index;
  int  AllZero;


  if (n == 0) {
    return true;
  }
  Zeros = 0;
  AllZero = false;
  if (flowerbed[0] == 0) {
    Zeros++;
    AllZero = true;
    for (Index = 1; Index < flowerbedSize; Index++) {
      if (flowerbed[Index] == 0) {
        Zeros++;
      } else {
        n -= Zeros / 2;
        if (n <= 0) {
          return true;
        }
        Zeros = 0;
        AllZero = false;
        break;
      }
    }
  } else {
    Index = 0;
  }
  for (;Index < flowerbedSize; Index++) {
    if (flowerbed[Index] == 0) {
      Zeros++;
    } else if (Zeros != 0) {
      n -= (Zeros - 1) / 2;
      if (n <= 0) {
        return true;
      }
      Zeros = 0;
    }
  }
  if (Zeros >= 1) {
    if (AllZero) {
      Zeros++;
    }
    n -= Zeros / 2;
    if (n <= 0) {
      return true;
    }
  }
  return false;
}
//
// Example 1:
// Input: flowerbed = [1,0,0,0,1], n = 1
// Output: true
//
// Example 2:
// Input: flowerbed = [1,0,0,0,1], n = 2
// Output: false
//
void
main (
  void
  )
{
  int  Nums1[5] = {1,0,0,0,1};
  int  Nums2[6] = {1,0,0,0,0,1};
  int  Nums3[1] = {1};
  int  Nums4[1] = {0};
  int  Nums5[3] = {0,0,0};

  printf ("canPlaceFlowers is %d\n", canPlaceFlowers (Nums1, 5, 1));
  printf ("canPlaceFlowers is %d\n", canPlaceFlowers (Nums1, 5, 2));
  printf ("canPlaceFlowers is %d\n", canPlaceFlowers (Nums2, 6, 2));
  printf ("canPlaceFlowers is %d\n", canPlaceFlowers (Nums3, 1, 0));
  printf ("canPlaceFlowers is %d\n", canPlaceFlowers (Nums4, 1, 1));
  printf ("canPlaceFlowers is %d\n", canPlaceFlowers (Nums5, 3, 2));
}