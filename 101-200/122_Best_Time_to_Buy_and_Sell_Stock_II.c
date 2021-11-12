#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

PrintDoulbePointer (int ** matrix, int matrixSize, int *returnColumnSizes) {

  int Row;
  int Col;

  printf ("The matrixSize is %d \n", matrixSize);
  for (Row = 0; Row < matrixSize; Row++) {
    printf ("(%03d). ", Row + 1);
    for (Col = 0; Col < returnColumnSizes[Row]; Col++) {
       printf ("  %3d", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");

}
//
// You are given an integer array prices where prices[i] is the price of a given stock on the ith day.
//
// On each day, you may decide to buy and/or sell the stock. You can only hold at most one share of the
// stock at any time. However, you can buy it then immediately sell it on the same day.
//
// Find and return the maximum profit you can achieve.
//
//
// Input: prices = [7,1,5,3,6,4]
// Output: 7
// Explanation: Buy on day 2 (price = 1) and sell on day 3 (price = 5), profit = 5-1 = 4.
// Then buy on day 4 (price = 3) and sell on day 5 (price = 6), profit = 6-3 = 3.
// Total profit is 4 + 3 = 7.
//
int maxProfit(int* prices, int pricesSize){
#if 0
  int  Min;
  int  MaxProfit;
  int  Index;
  bool Buy;

  Buy = false;
  MaxProfit = 0;
  for (Index = 0; Index < pricesSize - 1; Index++) {
    if (!Buy) {
      if (prices[Index] < prices[Index + 1]) {
        Buy = true;
        Min = prices[Index];
      }
    } else {
      if (Min > prices[Index]) {
        Min = prices[Index];
      } else if (prices[Index] > prices[Index + 1]) {
        MaxProfit += (prices[Index] - Min);
        Buy = false;
      }
    }
  }
  if (Buy) {
    MaxProfit += (prices[Index] - Min);
  }
  return MaxProfit;
#endif
//
// solution from leetcode. Just add of the range if the
// previous value is smaller than the current value.
// The result will be max profit.
//
#if 0
    int i, n, maxp;
    n = pricesSize;
    maxp = 0;

    for (i=0; i<n-1; i++) {
        if (prices[i+1] > prices[i])
            maxp = maxp + prices[i+1] - prices[i];
    }
    return maxp;
#endif
   //
   //Runtime: 4 ms
   //Memory Usage: 6.9 MB
   //
    int  Index;
    int  Diff;
    int  Max;

    Max = 0;
    for (Index = 0; Index < pricesSize - 1; Index++) {
      Diff = prices[Index + 1] - prices[Index];
      if (Diff > 0) {
        Max += Diff;
      }
    }
    return Max;

}
int
main (
  void
  )
{
 int prices1[7] = {7,1,5,3,6,4,9};
 int prices2[5] = {1,2,3,4,5};
 int prices3[5] = {7,6,4,3,1};
 int prices4[1] = {1};
 int prices5[2] = {3, 3};
// int prices2[5] = {7,6,4,3,1};
// int prices3[1] = {1};
// int prices4[2] = {2,1};
 printf ("The max profit is %d\n", maxProfit (prices1, sizeof (prices1) / sizeof (int)));
 printf ("The max profit is %d\n", maxProfit (prices2, sizeof (prices2) / sizeof (int)));
 printf ("The max profit is %d\n", maxProfit (prices3, sizeof (prices3) / sizeof (int)));
 printf ("The max profit is %d\n", maxProfit (prices4, sizeof (prices4) / sizeof (int)));
 printf ("The max profit is %d\n", maxProfit (prices5, sizeof (prices5) / sizeof (int)));

}