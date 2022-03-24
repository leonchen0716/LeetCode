#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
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
// Brute Force -- TLE
//
bool IsAllZero (int* needs, int needsSize) {
  int Index;

  for (Index = 0; Index < needsSize; Index++) {
    if (needs[Index] != 0) {
      return false;
    }
  }
  return true;
}

bool IsSAnymallerThanZero (int* needs, int needsSize, int *Special) {
  int  Index;

  for (Index = 0; Index < needsSize; Index++) {
    if (needs[Index] - Special[Index] < 0) {
      return true;
    }
  }
  return false;
}


void  Dfs (int *price, int priceSize, int** special, int specialSize, int* needs, int *Value, int *MinResult) {
  int  Index;
  int  CurrentValue;
  int  Col;

  if (IsAllZero (needs, priceSize)) {
    if (*Value < *MinResult) {
      *MinResult = *Value;
      return;
    }
  }
  for (Index = 0; Index < priceSize; Index++) {
    if (needs[Index] - 1 >= 0) {
      CurrentValue = *Value + price[Index];
      needs[Index] -= 1;
      Dfs (price, priceSize, special, specialSize, needs, &CurrentValue, MinResult);
      needs[Index] += 1;
    }
  }
  for (Index = 0; Index < specialSize; Index++) {
    if (IsSAnymallerThanZero (needs, priceSize, special[Index])) {
      continue;
    }
    for (Col = 0; Col < priceSize; Col++) {
      needs[Col] -= special[Index][Col];
    }
    CurrentValue = *Value + special[Index][priceSize];
    Dfs (price, priceSize, special, specialSize, needs, &CurrentValue, MinResult);
    for (Col = 0; Col < priceSize; Col++) {
      needs[Col] += special[Index][Col];
    }
  }
}
//
// In LeetCode Store, there are n items to sell. Each item has a price. However, there are some special
// offers, and a special offer consists of one or more different kinds of items with a sale price.
//
// You are given an integer array price where price[i] is the price of the ith item, and an integer array
// needs where needs[i] is the number of pieces of the ith item you want to buy.
//
// You are also given an array special where special[i] is of size n + 1 where special[i][j] is the number
// of pieces of the jth item in the ith offer and special[i][n] (i.e., the last integer in the array) is the
// price of the ith offer.
//
// Return the lowest price you have to pay for exactly certain items as given, where you could make optimal
// use of the special offers. You are not allowed to buy more items than you want, even if that would lower
// the overall price. You could use any of the special offers as many times as you want.
//
int shoppingOffers(int* price, int priceSize, int** special, int specialSize, int* specialColSize, int* needs, int needsSize){
  int MinResult;
  int Value;

  Value = 0;
  MinResult = INT_MAX;
  Dfs (price, priceSize, special, specialSize, needs, &Value, &MinResult);
  return MinResult;
}
#endif

#if 1

bool IsSAnySmallerThanZero (int* needs, int needsSize, int *Special) {
  int  Index;

  for (Index = 0; Index < needsSize; Index++) {
    if (needs[Index] - Special[Index] < 0) {
      return true;
    }
  }
  return false;
}

int
BuyDirectly (int *price, int priceSize, int* needs) {
  int  Index;
  int  Value;

  Value = 0;
  for (Index = 0; Index < priceSize; Index++) {
    Value += price[Index] * needs[Index];
  }
  return Value;
}

int  Dfs (int *price, int priceSize, int** special, int specialSize, int* needs, int Pos) {
  int  LocalMin;
  int  Col;
  int  Value;
  int  Index;

  LocalMin = BuyDirectly (price, priceSize, needs);
  for (Index = Pos; Index < specialSize; Index++) {
    if (IsSAnySmallerThanZero (needs, priceSize, special[Index])) {
      continue;
    }
    for (Col = 0; Col < priceSize; Col++) {
      needs[Col] -= special[Index][Col];
    }
    Value = Dfs (price, priceSize, special, specialSize, needs, Index);
    if (LocalMin > Value + special[Index][priceSize]) {
      LocalMin = Value + special[Index][priceSize];
    }
    for (Col = 0; Col < priceSize; Col++) {
      needs[Col] += special[Index][Col];
    }
  }
  return LocalMin;
}
//
// In LeetCode Store, there are n items to sell. Each item has a price. However, there are some special
// offers, and a special offer consists of one or more different kinds of items with a sale price.
//
// You are given an integer array price where price[i] is the price of the ith item, and an integer array
// needs where needs[i] is the number of pieces of the ith item you want to buy.
//
// You are also given an array special where special[i] is of size n + 1 where special[i][j] is the number
// of pieces of the jth item in the ith offer and special[i][n] (i.e., the last integer in the array) is the
// price of the ith offer.
//
// Return the lowest price you have to pay for exactly certain items as given, where you could make optimal
// use of the special offers. You are not allowed to buy more items than you want, even if that would lower
// the overall price. You could use any of the special offers as many times as you want.
//
// Runtime: 0 ms
// Memory Usage: 6.4 MB
//
int shoppingOffers(int* price, int priceSize, int** special, int specialSize, int* specialColSize, int* needs, int needsSize){
  int Value;
  int Index;
  int Start;
  int PIndex;

  //
  // Remove not cheaper special first
  //
  Start = 0;
  for (Index = 0; Index < specialSize; Index++) {
    Value = 0;
    for (PIndex = 0; PIndex < priceSize; PIndex++) {
      Value += price[PIndex] * special[Index][PIndex];
    }
    if (special[Index][priceSize] > Value) {
      continue;
    }
    special[Start++] = special[Index];
  }
  specialSize = Start;

  return Dfs (price, priceSize, special, specialSize, needs, 0);
}
#endif
//
// Example 1:
//
// Input: price = [2,5], special = [[3,0,5],[1,2,10]], needs = [3,2]
// Output: 14
// Explanation: There are two kinds of items, A and B. Their prices are $2 and $5 respectively.
// In special offer 1, you can pay $5 for 3A and 0B
// In special offer 2, you can pay $10 for 1A and 2B.
// You need to buy 3A and 2B, so you may pay $10 for 1A and 2B (special offer #2), and $4 for 2A.
// Example 2:
//
// Input: price = [2,3,4], special = [[1,1,0,4],[2,2,1,9]], needs = [1,2,1]
// Output: 11
// Explanation: The price of A is $2, and $3 for B, $4 for C.
// You may pay $4 for 1A and 1B, and $9 for 2A ,2B and 1C.
// You need to buy 1A ,2B and 1C, so you may pay $4 for 1A and 1B (special offer #1), and $3 for 1B, $4 for 1C.
// You cannot add more items, though only $9 for 2A ,2B and 1C.
//
void
main (
  void
  )
{
  int Prices1[2] = {2, 5};
  int Needs1[2] = {3, 2};
  int Matrix1Temp[2][3] = {{3,0,5},{1,2,10}};
  int **Matrix1;
  int Prices2[3] = {2, 3, 4};
  int Needs2[3] = {1, 2, 1};
  int Matrix2Temp[2][4] = {{1,1,0,4},{2,2,1,9}};
  int **Matrix2;
  int Prices3[6] = {4,3,2,9,8,8};
  int Needs3[6] = {6,5,5,6,4,1};
  int Matrix3Temp[2][7] = {{1,5,5,1,4,0,18},{3,3,6,6,4,2,32}};
  int **Matrix3;
  int Prices4[6] = {9, 9};
  int Needs4[6] = {2, 2};
  int Matrix4Temp[1][3] = {{1,1,1}};
  int **Matrix4;

  int Index;
  int Cols;

  Matrix1 = (int **)malloc (2 * sizeof (int *));
  for (Index = 0; Index < 2; Index++) {
    Matrix1[Index] = (int *)malloc (3 * sizeof (int));
    memcpy (Matrix1[Index], Matrix1Temp[Index], sizeof (int) * 3);
  }
  Cols = 3;
  printf ("The shoppingOffers is %d\n", shoppingOffers(Prices1, 2, Matrix1, 2, &Cols, Needs1, 2));

  PrintTwoDimensionalArray (Matrix1, 2, Cols);

  Matrix2 = (int **)malloc (2 * sizeof (int *));
  for (Index = 0; Index < 2; Index++) {
    Matrix2[Index] = (int *)malloc (4 * sizeof (int));
    memcpy (Matrix2[Index], Matrix2Temp[Index], sizeof (int) * 4);
  }
  Cols = 4;
  printf ("The shoppingOffers is %d\n", shoppingOffers(Prices2, 3, Matrix2, 2, &Cols, Needs2, 3));
  PrintTwoDimensionalArray (Matrix2, 2, Cols);

  Matrix3 = (int **)malloc (2 * sizeof (int *));
  for (Index = 0; Index < 2; Index++) {
    Matrix3[Index] = (int *)malloc (7 * sizeof (int));
    memcpy (Matrix3[Index], Matrix3Temp[Index], sizeof (int) * 7);
  }
  Cols = 7;
  printf ("The shoppingOffers is %d\n", shoppingOffers(Prices3, 6, Matrix3, 2, &Cols, Needs3, 6));
  PrintTwoDimensionalArray (Matrix3, 2, Cols);


  Matrix4 = (int **)malloc (1 * sizeof (int *));
  for (Index = 0; Index < 1; Index++) {
    Matrix4[Index] = (int *)malloc (3 * sizeof (int));
    memcpy (Matrix4[Index], Matrix4Temp[Index], sizeof (int) * 3);
  }
  Cols = 3;
  printf ("The shoppingOffers is %d\n", shoppingOffers(Prices4, 2, Matrix4, 1, &Cols, Needs4, 2));
  PrintTwoDimensionalArray (Matrix4, 1, Cols);
  //
  // TLE, need improve.
  //
  //Last executed input:
  //[4,3,2,9,8,8]
  //[[1,5,5,1,4,0,18],[3,3,6,6,4,2,32]]
  //[6,5,5,6,4,1]
//
//[9,9]
//[[1,1,1]]
//[2,2]
// expect 2
// wrong 36

}

