#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"


void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

//
// You are given an integer array coins representing coins of different
// denominations and an integer amount representing a total amount of money.
//
// Return the number of combinations that make up that amount. If that amount
//   of money cannot be made up by any combination of the coins, return 0.
//
// You may assume that you have an infinite number of each kind of coin.
//
// The answer is guaranteed to fit into a signed 32-bit integer.
//
// Runtime: 4 ms
// Memory Usage: 5.8 MB
//
int change(int amount, int* coins, int coinsSize){
  int  Index;
  int  CIndex;
  int  *Dp;
  int  Result;

  Dp = calloc ((amount + 1), sizeof (int));
  Dp[0] = 1;

  for (CIndex = 0; CIndex < coinsSize; CIndex++) {
    for (Index = coins[CIndex]; Index <= amount; Index ++) {
      Dp[Index] += Dp[Index - coins[CIndex]];
    }
  }
  Result = Dp[amount];
  free (Dp);

  return Result;
}
//
//
// Example 1:
//
// Input: amount = 5, coins = [1,2,5]
// Output: 4
// Explanation: there are four ways to make up the amount:
// 5=5
// 5=2+2+1
// 5=2+1+1+1
// 5=1+1+1+1+1
// Example 2:
//
// Input: amount = 3, coins = [2]
// Output: 0
// Explanation: the amount of 3 cannot be made up just with coins of 2.
// Example 3:
//
// Input: amount = 10, coins = [10]
// Output: 1
//
void
main (
  void
  )
{
  int Nums1[3] = {1, 2, 5};
  int Nums2[1] = {2};
  int Nums3[1] = {10};

  printf ("change is %d\n", change (5,  Nums1, 3));
  printf ("change is %d\n", change (3,  Nums2, 1));
  printf ("change is %d\n", change (10, Nums3, 1));
}


