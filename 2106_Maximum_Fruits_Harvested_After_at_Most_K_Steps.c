#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"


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

int GetTotalDistance (int** fruits, int fruitsSize, int startPos, int Left, int Right) {
  int  LeftDistance;
  int  RightDistance;
  int  TotalDistance;

  LeftDistance = 0;
  if (fruits[Left][0] < startPos) {
    LeftDistance = startPos - fruits[Left][0];
  }
  RightDistance = fruits[Right][0] - startPos;
  if (RightDistance > LeftDistance) {
    TotalDistance = RightDistance + 2 * LeftDistance;
  } else {
    TotalDistance = LeftDistance + 2 * RightDistance;
  }
  return TotalDistance;
}

//
// Fruits are available at some positions on an infinite x-axis. You are given a 2D integer array fruits where
// fruits[i] = [positioni, amounti] depicts amounti fruits at the position positioni. fruits is already sorted
// by positioni in ascending order, and each positioni is unique.
//
// You are also given an integer startPos and an integer k. Initially, you are at the position startPos. From any
// position, you can either walk to the left or right. It takes one step to move one unit on the x-axis, and you can
// walk at most k steps in total. For every position you reach, you harvest all the fruits at that position, and the
// fruits will disappear from that position.
//
// Return the maximum total number of fruits you can harvest.
//
// Constraints:
//
// 1 <= fruits.length <= 10^5
// fruits[i].length == 2
// 0 <= startPos, positioni <= 2 * 10^5
// positioni-1 < positioni for any i > 0 (0-indexed)
// 1 <= amounti <= 10^4
// 0 <= k <= 2 * 10^5
//
// Runtime  0     ms  Beats  100.00%
// Memory   38.52 MB  Beats  50.00%
//
int maxTotalFruits(int** fruits, int fruitsSize, int* fruitsColSize, int startPos, int k) {
  int  Left;
  int  Right;
  int  Profit;
  int  MaxProfit;
  int  TotalDistance;

  //
  // In my intuition, we can use sliding window to resolve this problem.
  //
  MaxProfit = 0;
  Profit    = 0;
  //
  // Try to find first item which is larger or equal startPos - k.
  // if not find any, there are no any fruit we can get so return 0 directly.
  //
  for (Left = 0; Left < fruitsSize; Left++) {
    if (fruits[Left][0] >= startPos - k) {
      break;
    }
  }
  if (Left == fruitsSize) {
    return MaxProfit;
  }

  //
  // Separate two cases to handle code.
  // 1. These is date at the left side of start pointer.
  // 2. There is no data at the left side of start pointer.
  //
  if (fruits[Left][0] <= startPos) {
    //
    // Add all of the profit at the left side and start pointer itself.
    //
    for (Right = Left; Right < fruitsSize && fruits[Right][0] <= startPos; Right++) {
      Profit += fruits[Right][1];
    }
    MaxProfit = Profit;
    if (Right == fruitsSize) {
      return MaxProfit;
    }
    //
    // Using sliding window to control left and right pointer to caculate profit in all of the cases.
    //
    for (; Right < fruitsSize && fruits[Right][0] <= startPos + k; Right++) {
      while (Left <= Right && GetTotalDistance (fruits, fruitsSize, startPos, Left, Right) > k) {
        Profit -= fruits[Left][1];
        Left++;
      }
      Profit += fruits[Right][1];
      if (MaxProfit < Profit) {
        MaxProfit = Profit;
      }
    }
  } else {
    //
    // If no any data at the left side. just need add all of the profit at the right side.
    //
    for (Right = Left; Right < fruitsSize && fruits[Right][0] <= startPos + k; Right++) {
      Profit += fruits[Right][1];
    }
    MaxProfit = Profit;
  }

  return MaxProfit;
}


int
main (
  void
  )
{
  int          fruits1[3][2] = {{2,8},{6,3},{8,6}};
  int          fruits2[6][2] = {{0,9},{4,1},{5,7},{6,2},{7,4},{10,9}};
  int          fruits3[3][2] = {{0,3},{6,4},{8,5}};
  int          **fruits;
  int          Result;
  int          FruitSize;
  int          FruitColSize;
  int          Row;
  //
  //Example 1:
  //
  //
  //Input: fruits = {[2,8],[6,3],[8,6]], startPos = 5, k = 4
  //Output: 9
  //Explanation:
  //The optimal way is to:
  //- Move right to position 6 and harvest 3 fruits
  //- Move right to position 8 and harvest 6 fruits
  //You moved 3 steps and harvested 3 + 6 = 9 fruits in total.
  //Example 2:
  //
  //
  //Input: fruits = [[0,9],[4,1],[5,7],[6,2],[7,4],[10,9]], startPos = 5, k = 4
  //Output: 14
  //Explanation:
  //You can move at most k = 4 steps, so you cannot reach position 0 nor 10.
  //The optimal way is to:
  //- Harvest the 7 fruits at the starting position 5
  //- Move left to position 4 and harvest 1 fruit
  //- Move right to position 6 and harvest 2 fruits
  //- Move right to position 7 and harvest 4 fruits
  //You moved 1 + 3 = 4 steps and harvested 7 + 1 + 2 + 4 = 14 fruits in total.
  //Example 3:
  //
  //
  //Input: fruits = [[0,3],[6,4],[8,5]], startPos = 3, k = 2
  //Output: 0
  //Explanation:
  //You can move at most k = 2 steps and cannot reach any position with fruits.
  //
  printf ("\n\n");

  FruitSize = 3;
  fruits = malloc (FruitSize * sizeof(int *));
  for (Row = 0; Row < FruitSize; Row++) {
    fruits[Row] = malloc (2 * sizeof (int));
    memcpy (fruits[Row], fruits1[Row], sizeof (int) * 2);
  }
  FruitColSize = 2;

  Result = maxTotalFruits (fruits, FruitSize, &FruitColSize, 5, 4);
  if (Result == 9) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed and the expected result is %d but the result is %d\n", 9, Result);
  }

  FruitSize = 6;
  fruits = malloc (FruitSize * sizeof(int *));
  for (Row = 0; Row < FruitSize; Row++) {
    fruits[Row] = malloc (2 * sizeof (int));
    memcpy (fruits[Row], fruits2[Row], sizeof (int) * 2);
  }
  FruitColSize = 2;

  Result = maxTotalFruits (fruits, FruitSize, &FruitColSize, 5, 4);
  if (Result == 14) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed and the expected result is %d but the result is %d\n", 14, Result);
  }

  FruitSize = 3;
  fruits = malloc (FruitSize * sizeof(int *));
  for (Row = 0; Row < FruitSize; Row++) {
    fruits[Row] = malloc (2 * sizeof (int));
    memcpy (fruits[Row], fruits3[Row], sizeof (int) * 2);
  }
  FruitColSize = 2;

  Result = maxTotalFruits (fruits, FruitSize, &FruitColSize, 3, 2);
  if (Result == 0) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed and the expected result is %d but the result is %d\n", 0, Result);
  }

}