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
//You are given an array prices where prices[i] is the price of a given stock on the ith day.
//
//You want to maximize your profit by choosing a single day to buy one stock and choosing a
//different day in the future to sell that stock.
//
//Return the maximum profit you can achieve from this transaction. If you cannot achieve any
//profit, return 0.
//
//Input: prices = [7,1,5,3,6,4]
//Output: 5
//Explanation: Buy on day 2 (price = 1) and sell on day 5 (price = 6), profit = 6-1 = 5.
//Note that buying on day 2 and selling on day 1 is not allowed because you must buy before you sell.
//
//Input: prices = [7,6,4,3,1]
//Output: 0
//Explanation: In this case, no transactions are done and the max profit = 0.
//
//
// My first idea is using two for loop to get the max profit. Unfortunately,
// The solution gest "Time Limit Exceed" error. This is becasue this soltution is
// O(n^2) time spend. We need think a method to only need O(n) time spend.
//
int maxProfit(int* prices, int pricesSize){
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
#if 0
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
#endif
  int Min;
  int MaxProfit;
  int Index;

  Min = INT_MAX;
  MaxProfit = 0;
  for (Index = 0; Index < pricesSize; Index++) {
    if (Min > prices[Index]) {
      Min = prices[Index];
    } else if (prices[Index] - Min > MaxProfit) {
      MaxProfit = prices[Index] - Min;
    }
  }
  return MaxProfit;
}
int
main (
  void
  )
{
 int prices1[6] = {7,1,5,3,6,4};
 int prices2[5] = {7,6,4,3,1};
 int prices3[1] = {1};
 int prices4[2] = {2,1};
 printf ("The max profit is %d\n", maxProfit (prices1, sizeof (prices1) / sizeof (int)));
 printf ("The max profit is %d\n", maxProfit (prices2, sizeof (prices2) / sizeof (int)));
 printf ("The max profit is %d\n", maxProfit (prices3, sizeof (prices3) / sizeof (int)));
 printf ("The max profit is %d\n", maxProfit (prices4, sizeof (prices4) / sizeof (int)));
}