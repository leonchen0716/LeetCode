#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

PrintTwoDimensionalArray (int ** matrix, int matrixSize, int matrixColSize) {

  int Row;
  int Col;

  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixColSize; Col++) {
       printf ("  %3d", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");

}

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
void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

#if 0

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

int maxProfit1 (int* prices, int pricesSize){
//  int Start;
//  int End;
//  int Max;
//
//  Max = 0;
//
//  for (Start = 0; Start < pricesSize - 1; Start++) {
//    for (End = Start + 1; End < pricesSize; End++) {
//      if (prices[End] - prices[Start] > Max) {
//        Max = prices[End] - prices[Start];
//      }
//    }
//  }
//  return Max;
  int Min;
  int MaxProfit;
  int Index;

  Min = prices[0];
  MaxProfit = 0;
  for (Index = 1; Index < pricesSize; Index++) {
    if (Min > prices[Index]) {
      Min = prices[Index];
    } else {
      MaxProfit = prices[Index] - Min > MaxProfit ? prices[Index] - Min : MaxProfit;
    }
  }
  return MaxProfit;
}
//
//You are given an array prices where prices[i] is the price of a given stock on the ith day.
//
//Find the maximum profit you can achieve. You may complete at most two transactions.
//
//Note: You may not engage in multiple transactions simultaneously (i.e., you must sell the stock before you buy again).
//
//Input: prices = [3,3,5,0,0,3,1,4]
//Output: 6
//Explanation: Buy on day 4 (price = 0) and sell on day 6 (price = 3), profit = 3-0 = 3.
//Then buy on day 7 (price = 1) and sell on day 8 (price = 4), profit = 4-1 = 3.
//
//Input: prices = [1,2,3,4,5]
//Output: 4
//Explanation: Buy on day 1 (price = 1) and sell on day 5 (price = 5), profit = 5-1 = 4.
//Note that you cannot buy on day 1, buy on day 2 and sell them later, as you are engaging multiple transactions at the same time. You must sell before buying again.
//
//Input: prices = [7,6,4,3,1]
//Output: 0
//Explanation: In this case, no transaction is done, i.e. max profit = 0.
//
int maxProfit(int* prices, int pricesSize){
  int  Min;
  int  MaxProfit;
  int  Index;
  bool Buy;
  int  UsedSize;
  int  First;
  int  Second;

  Buy = false;
  UsedSize = 0;
  for (Index = 0; Index < pricesSize - 1; Index++) {
    if (!Buy) {
      if (prices[Index] < prices[Index + 1]) {
        Buy = true;
        prices[UsedSize++] = prices[Index];
      }
    } else {
      if (prices[Index] > prices[Index + 1]) {
        prices[UsedSize++] = prices[Index];
        Buy = false;
      }
    }
  }
  if (Buy) {
    prices[UsedSize++] = prices[Index];
  }

  //
  // Time Limit Exceed error. it spend O(n^2)
  //
  MaxProfit = 0;
  for (Index = 0; Index < UsedSize; Index += 2) {
    First = maxProfit1 (prices, Index);
    Second = maxProfit1 (prices + Index, UsedSize - Index);
    if (MaxProfit < First + Second) {
      MaxProfit = First + Second;
    }
  }

  return MaxProfit;
}

#endif

#if 0
#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))
//
//You are given an array prices where prices[i] is the price of a given stock on the ith day.
//
//Find the maximum profit you can achieve. You may complete at most two transactions.
//
//Note: You may not engage in multiple transactions simultaneously (i.e., you must sell the stock before you buy again).
//
//Input: prices = [3,3,5,0,0,3,1,4]
//Output: 6
//Explanation: Buy on day 4 (price = 0) and sell on day 6 (price = 3), profit = 3-0 = 3.
//Then buy on day 7 (price = 1) and sell on day 8 (price = 4), profit = 4-1 = 3.
//
//Input: prices = [1,2,3,4,5]
//Output: 4
//Explanation: Buy on day 1 (price = 1) and sell on day 5 (price = 5), profit = 5-1 = 4.
//Note that you cannot buy on day 1, buy on day 2 and sell them later, as you are engaging multiple transactions at the same time. You must sell before buying again.
//
//Input: prices = [7,6,4,3,1]
//Output: 0
//Explanation: In this case, no transaction is done, i.e. max profit = 0.
//
int maxProfit(int* prices, int pricesSize){
  int *Dp[3];
  int Index;
//  int Profit;
  int Min;
  int Row;
  int Col;

  if (pricesSize == 0) {
    return 0;
  }
  //
  // Using DP to do this.
  //
  for (Index = 0; Index < 3; Index++) {
    Dp[Index] = calloc (pricesSize, sizeof (int));
  }

//  for (Row = 1; Row < 3; Row++) {
//    Profit = -prices[0];
//    for (Col = 1; Col < pricesSize; Col++) {
//      Dp[Row][Col] = MAX (prices[Col] + Profit, Dp[Row][Col - 1]);
//      Profit = MAX (Profit, Dp[Row - 1][Col] - prices[Col]);
//    }
//  }

  for (Row = 1; Row < 3; Row++) {
    Min = prices[0];
    for (Col = 1; Col < pricesSize; Col++) {
      Dp[Row][Col] = MAX (prices[Col] - Min, Dp[Row][Col - 1]);
      if (Min > prices[Col] - Dp[Row - 1][Col]) {
        Min = prices[Col] - Dp[Row - 1][Col];
      }
//      Min = MIN (Min, prices[Col] - Dp[Row - 1][Col]);
    }
  }

  PrintTwoDimensionalArray (Dp, 3, pricesSize);

  return Dp[2][pricesSize - 1];
}
#endif
#if 1
#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))
//
// You are given an array prices where prices[i] is the price of a given stock on the ith day.
//
// Find the maximum profit you can achieve. You may complete at most two transactions.
//
// Note: You may not engage in multiple transactions simultaneously (i.e., you must sell the stock before you buy again).
//
// Input: prices = [3,3,5,0,0,3,1,4]
// Output: 6
// Explanation: Buy on day 4 (price = 0) and sell on day 6 (price = 3), profit = 3-0 = 3.
// Then buy on day 7 (price = 1) and sell on day 8 (price = 4), profit = 4-1 = 3.
//
// Input: prices = [1,2,3,4,5]
// Output: 4
// Explanation: Buy on day 1 (price = 1) and sell on day 5 (price = 5), profit = 5-1 = 4.
// Note that you cannot buy on day 1, buy on day 2 and sell them later, as you are engaging multiple transactions at the same time. You must sell before buying again.
//
// Input: prices = [7,6,4,3,1]
// Output: 0
// Explanation: In this case, no transaction is done, i.e. max profit = 0.
//
// Runtime
// Details
// 104ms
// Beats 32.56%of users with C
// Memory
// Details
// 13.00MB
// Beats 95.35%of users with C
//
int maxProfit(int* prices, int pricesSize){
  int    Buy1;
  int    Profit1;
  int    Buy2;
  int    Profit2;
  int    Index;

  //
  // Try to simplify to use local variable or one-dimension to handle this
  //
  if (pricesSize == 0) {
    return 0;
  }
  Buy1     = INT_MAX;
  Profit1  = INT_MIN;
  Buy2     = INT_MAX;
  Profit2  = INT_MIN;
  //
  //           Buy          Sell          Buy        Sell
  //  state 0  -->  State 1 ---> State 2 ---> State3 ---> State 4
  //  |   |         |   |        |   |        |   |
  //  |___|         |___|        |___|        |___|
  //  Reset         Reset        Reset        Reset
  //
  //  We begin at state 0, where we can either rest (i.e. do nothing) or buy stock at a given price.
  //
  //  If we choose to rest, we remain in state 0
  //  If we buy, we spend some money (price of the stock on that day) and go to state 1
  //  From state 1, we can once again choose to do nothing or we can sell our stock.
  //
  //  If we choose to rest, we remain in state 1
  //  If we sell, we earn some money (price of the stock on that day) and go to state 2
  //  This completes one transaction for us. Remember, we can only do atmost 2 transactions.
  //
  //  From state 2, we can choose to do nothing or buy more stock.
  //
  //  If we choose to rest, we remain in state 2
  //  If we buy, we go to state 3
  //  From state 3, we can once again choose to do nothing or we can sell our stock for the last time.
  //
  //  If we choose to rest, we remain in state 3
  //  If we sell, we have utilized our allowed transactions and reach the final state 4
  //
  for (Index = 0; Index < pricesSize; Index++) {
    Buy1    = MIN (Buy1, prices[Index]);
    Profit1 = MAX (Profit1, prices[Index] - Buy1);
    Buy2    = MIN (Buy2, prices[Index] - Profit1);
    Profit2 = MAX (Profit2, prices[Index] - Buy2);
  }
  return Profit2;
}
#endif
int
main (
  void
  )
{

  int  prices1[10] = {1,2,4,2,5,7,2,4,9,0};
  int  prices2[8] = {3,3,5,0,0,3,1,4};
  int  prices3[5] = {1,2,3,4,5};
  int  prices4[5] = {7,6,4,3,1};
  int  prices5[1] = {1};
  int  prices6[2] = {1,2};
  int  Size = 10;
  int  MaxProfit;


  printf ("The MaxProfit is %d\n", maxProfit (prices1, sizeof(prices1)/ sizeof(int)));
  printf ("The MaxProfit is %d\n", maxProfit (prices2, sizeof(prices2)/ sizeof(int)));
  printf ("The MaxProfit is %d\n", maxProfit (prices3, sizeof(prices3)/ sizeof(int)));
  printf ("The MaxProfit is %d\n", maxProfit (prices4, sizeof(prices4)/ sizeof(int)));
  printf ("The MaxProfit is %d\n", maxProfit (prices5, sizeof(prices6)/ sizeof(int)));
  printf ("The MaxProfit is %d\n", maxProfit (prices6, sizeof(prices6)/ sizeof(int)));

// int prices1[7] = {7,1,5,3,6,4,2};
// int prices2[5] = {1,2,3,4,5};
// int prices3[5] = {7,6,4,3,1};
// int prices4[1] = {1};
// int prices5[2] = {3, 7};
//// int prices2[5] = {7,6,4,3,1};
//// int prices3[1] = {1};
//// int prices4[2] = {2,1};
// printf ("The max profit is %d\n", maxProfit (prices1, sizeof (prices1) / sizeof (int)));
// printf ("The max profit is %d\n", maxProfit (prices2, sizeof (prices2) / sizeof (int)));
// printf ("The max profit is %d\n", maxProfit (prices3, sizeof (prices3) / sizeof (int)));
// printf ("The max profit is %d\n", maxProfit (prices4, sizeof (prices4) / sizeof (int)));
// printf ("The max profit is %d\n", maxProfit (prices5, sizeof (prices5) / sizeof (int)));

}