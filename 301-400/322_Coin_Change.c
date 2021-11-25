#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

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
// You are given an integer array coins representing coins of different denominations and an
// integer amount representing a total amount of money.
//
// Return the fewest number of coins that you need to make up that amount. If that amount of money
// cannot be made up by any combination of the coins, return -1.
//
// You may assume that you have an infinite number of each kind of coin.
//
// Input: coins = [1,2,5], amount = 11
// Output: 3
// Explanation: 11 = 5 + 5 + 1
//
// Input: coins = [2], amount = 3
// Output: -1
//
// Input: coins = [1], amount = 0
// Output: 0
//
// Input: coins = [1], amount = 1
// Output: 1
//
// Input: coins = [1], amount = 2
// Output: 2
//
// Runtime: 24 ms
// Memory Usage: 10.3 MB
//
int coinChange(int* coins, int coinsSize, int amount){
  int  *Dp;
  int  Count;
  int  Next;
  int  Index;
  int  IndexC;
  int  Result;

  Dp = (int *)malloc ((amount + 1) * sizeof (int));
  Dp[0] = 0;
  for (Index = 1; Index <= amount; Index++) {
    Dp[Index] = -1;
  }
  for (Index = 0; Index < amount; Index++) {
    if (Dp[Index] == -1) {
      continue;
    }
    for (IndexC = 0; IndexC < coinsSize; IndexC++) {
      if (amount - Index < coins[IndexC]) {
        continue;
      }
      Next = Index + coins[IndexC];

      if (Dp[Next] == -1 || Dp[Next] > Dp[Index] + 1) {
        Dp[Next] = Dp[Index] + 1;
      }

    }
  }
  Result = Dp[amount];
  free (Dp);
  return Result;
}

int
main (
  void
  )
{

// Input: coins = [1,2,5], amount = 11
// Output: 3
// Explanation: 11 = 5 + 5 + 1
//
// Input: coins = [2], amount = 3
// Output: -1
//
// Input: coins = [1], amount = 0
// Output: 0
//
// Input: coins = [1], amount = 1
// Output: 1
//
// Input: coins = [1], amount = 2
// Output: 2
//

  int Nums1[3] = {1,2,5};
  int Nums2[1] = {2};
  int Nums3[1] = {1};

  printf ("The result is %d\n", coinChange (Nums1, 3, 11));
  printf ("The result is %d\n", coinChange (Nums2, 1, 3));
  printf ("The result is %d\n", coinChange (Nums3, 1, 0));
  printf ("The result is %d\n", coinChange (Nums3, 1, 1));
  printf ("The result is %d\n", coinChange (Nums3, 1, 2));

}








