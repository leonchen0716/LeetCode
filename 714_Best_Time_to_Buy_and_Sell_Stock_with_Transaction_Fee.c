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


#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
//
// You are given an array prices where prices[i] is the price of a given stock on
// the ith day, and an integer fee representing a transaction fee.
//
// Find the maximum profit you can achieve. You may complete as many transactions as you like,
// but you need to pay the transaction fee for each transaction.
//
// Note: You may not engage in multiple transactions simultaneously (i.e., you must sell the stock
// before you buy again).
//
// Runtime: 136 ms
// Memory Usage: 14.7 MB
//
int maxProfit(int* prices, int pricesSize, int fee){
  int  *Bought;
  int  *Sold;
  int  Index;
  int  Profit;


  Bought = malloc (pricesSize * sizeof (int));
  Sold   = malloc (pricesSize * sizeof (int));
  //
  // The fee can be paied when buy or sell.
  // Selecting pay fee while selling time for this case.
  //
  Bought[0] = -prices[0];
  Sold[0]   = 0;
  for (Index = 1; Index < pricesSize; Index++) {
    Bought[Index] = MAX (Bought[Index - 1], Sold[Index - 1] - prices[Index]);
    Sold[Index]   = MAX (Sold[Index - 1],   Bought[Index - 1] + prices[Index] - fee);
  }
  Profit = Sold[pricesSize - 1];
  free (Bought);
  free (Sold);

  return Profit;

}
//
// Example 1:
//
// Input: prices = [1,3,2,8,4,9], fee = 2
// Output: 8
// Explanation: The maximum profit can be achieved by:
// - Buying at prices[0] = 1
// - Selling at prices[3] = 8
// - Buying at prices[4] = 4
// - Selling at prices[5] = 9
// The total profit is ((8 - 1) - 2) + ((9 - 4) - 2) = 8.
// Example 2:
//
// Input: prices = [1,3,7,5,10,3], fee = 3
// Output: 6
//
void
main (
  void
  )
{
  int  Nums1[] = {1,3,2,8,4,9};
  int  Nums2[] = {1,3,7,5,10,3};

  printf ("maxProfit is %d\n", maxProfit (Nums1, 6, 2));
  printf ("maxProfit is %d\n", maxProfit (Nums2, 7, 3));

}


