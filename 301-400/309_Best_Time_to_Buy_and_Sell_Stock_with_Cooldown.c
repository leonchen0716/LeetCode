#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
//
// You are given an array prices where prices[i] is the price of a given stock on the ith day.
//
// Find the maximum profit you can achieve. You may complete as many transactions as you like
// (i.e., buy one and sell one share of the stock multiple times) with the following restrictions:
//
// After you sell your stock, you cannot buy stock on the next day (i.e., cooldown one day).
// Note: You may not engage in multiple transactions simultaneously (i.e., you must sell the
// stock before you buy again).
//
// Input: prices = [1,2,3,0,2]
// Output: 3
// Explanation: transactions = [buy, sell, cooldown, buy, sell]
//
// Input: prices = [1]
// Output: 0
// If condition
// Runtime: 2 ms
// Memory Usage: 6.2 MB
// Macro
// Runtime: 10 ms
// Memory Usage: 6.2 MB
//
int maxProfit(int* prices, int pricesSize){
#if 0
  int   Index;
  int   Buy;
  int   Sell;
  int   Rest;
  int   PreSell;

  Buy = INT_MIN;
  Rest = 0;
  Sell = 0;

  //
  // Sold only can from Hold.
  // Hold can be from Rest or Hold itself
  // Rest can be from Sold or Reset itself
  //
  // Note: Hold is negative value because we need pay money to bus stock
  // Sold = Hold + Current Price
  // Hold = Max (Rest - Current Price, Hold);
  // Rest = Max (Sold, Reset) <--- here Sold value is previous sold value.
  // Finally, the result is Max (Rest, Sold)
  //
  // Sell <--> Sold
  // Buy  <--> Hold
  // Rest <--> Reset
  // Add picture from https://zxi.mytechroad.com/blog/dynamic-programming/leetcode-309-best-time-to-buy-and-sell-stock-with-cooldown/
  // to explain this solution.
  for (Index = 0; Index < pricesSize; Index++) {
    PreSell = Sell;

    Sell = Buy + prices[Index];
    if (Buy < Rest - prices[Index]) {
      Buy = Rest - prices[Index];
    }
    if (Rest < PreSell) {
      Rest = PreSell;
    }

//    Buy  = MAX (Buy, Rest - prices[Index]);
//    Rest = MAX (Rest, PreSell);
  }
  return MAX (Rest, Sell);
#endif
#if 1
  //
  //                Reset
  //   |<----------------------------------|
  //   |       Buy          Sell           |
  //    Rest -------> Hold -------> Sold---|
  //   |   |          |   |
  //   |___|          |___|
  //   Rest           Rest
  //
  //
  //  Rest[i]  = max(Rest[i - 1], Sold[i - 1]);
  //	Hold[i]  = max(Hold[i - 1], Rest[i - 1] - prices[i]);
  //	Sold[i]  = Hold[i - 1] + prices[i];
  //
  //  Reorder the order to Sold -> Hold -> Reset
  //  PreSold = Sold;
  //  Sold = Hold + price[i];
  //  Hold = max (Hold, Rest - price[i]);
  //  Rest = max (Rest, PreSold);
  //
  int  Rest;
  int  Hold;
  int  Sold;
  int  PreSold;
  int  Index;

  Sold  = 0;
  Hold  = INT_MIN;
  Rest  = 0;

  for (Index = 0; Index < pricesSize; Index++) {
    PreSold = Sold;
    Sold = Hold + prices[Index];
    Hold = MAX(Hold, Rest - prices[Index]);
    Rest = MAX(Rest, PreSold);
  }
  return MAX(Sold, Rest);
#endif
}

int
main (
  void
  )
{
  int          Nums[5] = {1,2,3,0,2};


  printf ("The max profit is %d\n", maxProfit (Nums, 5));





}



