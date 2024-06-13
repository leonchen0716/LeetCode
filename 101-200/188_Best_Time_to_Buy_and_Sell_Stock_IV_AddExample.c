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
    printf ("  %10d", matrix[Row]);
  }
  printf ("\n");
}


#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
//
// You are given an integer array prices where prices[i] is the price of a given stock on
// the ith day, and an integer k.
//
// Find the maximum profit you can achieve. You may complete at most k transactions.
//
// Note: You may not engage in multiple transactions simultaneously (i.e., you must sell
// the stock before you buy again).
//
// Input: k = 2, prices = [2,4,1]
// Output: 2
// Explanation: Buy on day 1 (price = 2) and sell on day 2 (price = 4), profit = 4-2 = 2.
//
// Input: k = 2, prices = [3,2,6,5,0,3]
// Output: 7
// Explanation: Buy on day 2 (price = 2) and sell on day 3 (price = 6), profit = 6-2 = 4.
// Then buy on day 5 (price = 0) and sell on day 6 (price = 3), profit = 3-0 = 3.
//
// Runtime: 4 ms
// Memory Usage: 6.7 MB
//
#if 0
int maxProfit(int k, int* prices, int pricesSize){
  int **Dp;
  int Index;
  int Min;
  int Row;
  int Col;

  if (pricesSize == 0 || k == 0) {
    return 0;
  }


  Dp = (int **)malloc ((k + 1) * sizeof (int *));
  //
  // Using DP to do this.
  //
  for (Index = 0; Index < k + 1; Index++) {
    Dp[Index] = calloc (pricesSize, sizeof (int));
  }


  for (Row = 1; Row < k + 1; Row++) {
    Min = prices[0];
    for (Col = 1; Col < pricesSize; Col++) {
      Dp[Row][Col] = MAX (prices[Col] - Min, Dp[Row][Col - 1]);
      if (Min > prices[Col] - Dp[Row - 1][Col]) {
        Min = prices[Col] - Dp[Row - 1][Col];
      }
    }
  }

//  PrintTwoDimensionalArray (Dp, k + 1, pricesSize);

  return Dp[k][pricesSize - 1];

#if 0
    int *single, *total, i, j, proceed;
    int result = 0;

     //
     // solution from leet code and it only uses one-dimensional array.
     // Spend time should be very similar with my solution. but it can
     // reduce much memory usage.
     // TODO: Study the code algorithm.
     //
    if (!prices || pricesSize <= 0) {
        return (0);
    }

    single = (int *)calloc(k + 1, sizeof(int));
    total = (int *)calloc(k + 1, sizeof(int));

    for (i = 0; i < pricesSize - 1; i++) {
        proceed = prices[i + 1] - prices[i];
        for (j = k; j >= 1; j--) {
            single[j] = MAX(single[j] + proceed, total[j - 1] + MAX(proceed, 0));
            total[j] = MAX(total[j], single[j]);
        }
    }

    result = total[k];
    free(single);
    free(total);
    return (result);
#endif
}
#endif


#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))
//
// You are given an integer array prices where prices[i] is the price of a given stock on
// the ith day, and an integer k.
//
// Find the maximum profit you can achieve. You may complete at most k transactions.
//
// Note: You may not engage in multiple transactions simultaneously (i.e., you must sell
// the stock before you buy again).
//
// Input: k = 2, prices = [2,4,1]
// Output: 2
// Explanation: Buy on day 1 (price = 2) and sell on day 2 (price = 4), profit = 4-2 = 2.
//
// Input: k = 2, prices = [3,2,6,5,0,3]
// Output: 7
// Explanation: Buy on day 2 (price = 2) and sell on day 3 (price = 6), profit = 6-2 = 4.
// Then buy on day 5 (price = 0) and sell on day 6 (price = 3), profit = 3-0 = 3.
//
// Runtime
// Details
// 0ms
// Beats 100.00%of users with C
// Memory
// Details
// 6.55MB
// Beats 80.95%of users with C
//
// refer to https://leetcode.com/problems/best-time-to-buy-and-sell-stock-iv/solutions/2555676/python-simple-dp-o-nk-uses-the-idea-of-reinvesting/
#if 1
int maxProfit(int k, int* prices, int pricesSize){

  //
  //           Buy          Sell          Buy        Sell
  //  state 0  -->  State 1 ---> State 2 ---> State3 ---> State 4 ....
  //  |   |         |   |        |   |        |   |       |   |
  //  |___|         |___|        |___|        |___|       |___|
  //  Reset         Reset        Reset        Reset       Reset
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
  //  ...
  //
  int  *Cost;
  int  *Profit;
  int  Index;
  int  PIndex;

  if (pricesSize == 0 || k == 0) {
    return 0;
  }

  //
  // Cost   is minimum cost   in the ith transaction.
  // Profit is maximum profit in the ith transaction.
  // Uisng {2, 10, 5, 15, 3, 12} and maximum 2 trancations as an example.
  // Day 1. price is 2,  Cost {2,  2},  Profit {0,  0}   <-- initail cost[i] = 0 and profit[i] = 0
  // Day 2. price is 10, Cost {2,  2},  Profit {8,  8}   <-- A high price found, Max porfit is 10 - 2 = 8
  // Day 3. price is 5,  Cost {2, -3},  Profit {8,  8}   <-- Price form high to low (10 to 5), Min Cost[1] become -3 (Min (2, 5 - 8))
  // Day 4. price is 15, Cost {2, -3},  Profit {13, 18}  <-- A high price found, Profit[0] increase by this high price Prfit[1] increases by high price and low cost.
  // Day 5. price is 3 , Cost {2, -10}, Profit {13, 18}  <-- Price form high to low (15 to 3), Min Cost[1] become -10 (Min (-3, 3 - 13))
  // Day 6. price is 12 ,Cost {2, -10}, Profit {13, 22}  <-- A high price found, Prfit[1] increases by high price and low cost.
  // price from high to low may update Cost[i] and Price from low to high may update Profit[i].
  // In this way, every new price is added, we can update the min cost and max profit in every transaction.
  // Note: The cost depends on prevoius transcation profit and price. prevoius transcation Profit increase and price decrease will cause cose decrease.
  //       The profit depends on price and cost. price increase and cost decrease wiill cause profit increase.
  //
  //

  Cost      = (int *)malloc ((k + 1) * sizeof (int));
  Profit    = (int *)malloc ((k + 1) * sizeof (int));
  Profit[0] = 0;
  Cost[0] = 0;
  for (Index = 1; Index < k + 1; Index++) {
    Cost  [Index] = INT_MAX;
    Profit[Index] = INT_MIN;
  }

  for (PIndex = 0; PIndex < pricesSize; PIndex++) {
    for (Index = 1; Index < k + 1; Index++) {
      Cost[Index]    = MIN (Cost[Index], prices[PIndex]   - Profit[Index - 1]);
      Profit[Index]  = MAX (Profit[Index], prices[PIndex] - Cost[Index]);
    }
    printf ("Input stock value is %d\n", prices[PIndex]);
    PrintArray (Cost,   k + 1);
    PrintArray (Profit, k + 1);
  }
  return Profit[k];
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
  int  prices7[6] = {2, 10, 5, 15, 3, 12};
  int  Size = 10;
  int  MaxProfit;

  printf ("The MaxProfit is %d\n", maxProfit (2, prices7, sizeof(prices7)/ sizeof(int)));
//  PrintArray (prices1, sizeof(prices1)/ sizeof(int));
//  printf ("The MaxProfit is %d\n", maxProfit (2, prices1, sizeof(prices1)/ sizeof(int)));
//  printf ("The MaxProfit is %d\n", maxProfit (3, prices1, sizeof(prices1)/ sizeof(int)));
//  printf ("The MaxProfit is %d\n", maxProfit (2, prices2, sizeof(prices2)/ sizeof(int)));
//  printf ("The MaxProfit is %d\n", maxProfit (2, prices3, sizeof(prices3)/ sizeof(int)));
//  printf ("The MaxProfit is %d\n", maxProfit (2, prices4, sizeof(prices4)/ sizeof(int)));
//  printf ("The MaxProfit is %d\n", maxProfit (2, prices5, sizeof(prices5)/ sizeof(int)));
//  printf ("The MaxProfit is %d\n", maxProfit (2, prices6, sizeof(prices6)/ sizeof(int)));

}