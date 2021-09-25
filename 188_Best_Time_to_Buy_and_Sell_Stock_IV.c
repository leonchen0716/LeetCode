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

  PrintTwoDimensionalArray (Dp, k + 1, pricesSize);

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

  PrintArray (prices1, sizeof(prices1)/ sizeof(int));
  printf ("The MaxProfit is %d\n", maxProfit (2, prices1, sizeof(prices1)/ sizeof(int)));
  printf ("The MaxProfit is %d\n", maxProfit (3, prices1, sizeof(prices1)/ sizeof(int)));
  printf ("The MaxProfit is %d\n", maxProfit (2, prices2, sizeof(prices2)/ sizeof(int)));
  printf ("The MaxProfit is %d\n", maxProfit (2, prices3, sizeof(prices3)/ sizeof(int)));
  printf ("The MaxProfit is %d\n", maxProfit (2, prices4, sizeof(prices4)/ sizeof(int)));
  printf ("The MaxProfit is %d\n", maxProfit (2, prices5, sizeof(prices6)/ sizeof(int)));
  printf ("The MaxProfit is %d\n", maxProfit (2, prices6, sizeof(prices6)/ sizeof(int)));

}