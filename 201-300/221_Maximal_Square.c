#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

PrintTwoDimensionalArray (char ** matrix, int matrixSize, int matrixColSize) {

  int Row;
  int Col;

  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixColSize; Col++) {
       printf ("  %c", matrix [Row][Col]);
    }
    printf ("\n");
  }
  printf ("\n");

}

#if 0
IsSqaure (char** matrix, int matrixSize, int matrixColSize, int StartRow, int StartCol, int SquareSize) {
  int  Row;
  int  Col;

  if (StartRow + SquareSize > matrixSize || StartCol + SquareSize > matrixColSize) {
    return false;
  }
  for (Row = StartRow; Row < StartRow + SquareSize; Row++) {
    for (Col = StartCol; Col < StartCol + SquareSize; Col++) {
      if (matrix[Row][Col] != '1') {
        return false;
      }
    }
  }
  return true;
}
//
// Given an m x n binary matrix filled with 0's and 1's, find the largest
// square containing only 1's and return its area.
//
// Input: matrix = [["1","0","1","0","0"],["1","0","1","1","1"],["1","1","1","1","1"],["1","0","0","1","0"]]
// Output: 4
//
// Input: matrix = [["0","1"],["1","0"]]
// Output: 1
//
// Input: matrix = [["0"]]
// Output: 0
//
// Runtime: 16 ms
// Memory Usage: 7.6 MB
//
int maximalSquare(char** matrix, int matrixSize, int* matrixColSize){
  int  Row;
  int  Col;
  int  Max ;

  //
  // check every item if it has any sqaure is larger than MAX sqaure. Update MAX sqaure
  // if finding new MAX sqaure.
  //
  Max = 0;
  for (Row = 0; Row < matrixSize; Row++) {
    if (Row >= matrixSize - Max) {
      break;
    }
    for (Col = 0; Col < matrixColSize[0]; Col++) {
      while (IsSqaure (matrix, matrixSize, matrixColSize[0], Row, Col, Max + 1)) {
        Max++;
      }
    }
  }
  return Max * Max;
}
#endif

int MinValues (int a, int b, int c) {
  int Min;

  Min = a < b ? a : b;
  return Min < c ? Min : c;
}
//
// Given an m x n binary matrix filled with 0's and 1's, find the largest
// square containing only 1's and return its area.
//
// Input: matrix = [["1","0","1","0","0"],["1","0","1","1","1"],["1","1","1","1","1"],["1","0","0","1","0"]]
// Output: 4
//
// Input: matrix = [["0","1"],["1","0"]]
// Output: 1
//
// Input: matrix = [["0"]]
// Output: 0
//
// Revisit this problem. I check  my original solution and find it is very fast.
// it only takes about 16 ms. But it seems a bit strange to me because I just use brute
// force method to resolve this problem. I check other submissions and most of them uses
// DP (Dynamic Programing) method. I don't believe brute force method will be faster than
// DP method. Therefore, I submitted my original solution again and the result is 131 ms. It
// it more reasonable. Now, I will sue DP method to implement solution for this problem
// again.
//
// Runtime 52 ms
// Beats 29.41%
// Memory 15.00 MB
// Beats 7.35%
//
int maximalSquare(char** matrix, int matrixSize, int* matrixColSize){
  int   **Dp;
  int   Row;
  int   Col;
  int   Max;
  //
  // Init DP table.
  //
  Dp = malloc (matrixSize * sizeof (int *));
  for (Row = 0; Row < matrixSize; Row++) {
    Dp[Row] = calloc (*matrixColSize, sizeof (int));
  }
  //
  // Calculate Max square
  //  Ex:
  //  0  1    1   2     3   3
  //  2  *1   1   *2    3   *4
  //
  Max = 0;
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < *matrixColSize; Col++) {
      if (matrix[Row][Col] != '1') {
        continue;
      }
      if (Row == 0 || Col == 0) {
        Dp[Row][Col] = 1;
      } else {
        Dp[Row][Col] = MinValues (Dp[Row - 1][Col - 1], Dp[Row][Col - 1], Dp[Row - 1][Col]) + 1;
      }
      if (Max < Dp[Row][Col]) {
        Max = Dp[Row][Col];
      }
    }
  }
  return Max * Max;
}

int
main (
  void
  )
{

//
// Input: matrix = [["1","0","1","0","0"],["1","0","1","1","1"],["1","1","1","1","1"],["1","0","0","1","0"]]
// Output: 4
//
// Input: matrix = [["0","1"],["1","0"]]
// Output: 1
//
// Input: matrix = [["0"]]
// Output: 0
//
  char  Matrix1Temp[4][5] = {{'1','0','1','0','0'}, {'1','0','1','1','1'}, {'1','1','1','1','1'}, {'1','0','0','1','0'}};
  char **Matrix1;
  char Matrix2Temp[2][2] = {{'0','1'},{'1','0'}};
  char **Matrix2;
  char Matrix3Temp[1][1] = {{'0'}};
  char **Matrix3;
  int Index;
  int matrixColSize[1];

  Matrix1 = (char **)malloc (4 * sizeof (char *));
  for (Index = 0; Index < 4; Index++) {
    Matrix1[Index] = (char *)malloc (5 * sizeof (char));
    memcpy (Matrix1[Index], Matrix1Temp[Index], sizeof (char) * 5);
  }


  PrintTwoDimensionalArray (Matrix1, 4, 5);
  matrixColSize[0] = 5;
  printf ("The maximalSquare is %d\n", maximalSquare (Matrix1, 4, matrixColSize));

  Matrix2 = (char **)malloc (2 * sizeof (char *));
  for (Index = 0; Index < 2; Index++) {
    Matrix2[Index] = (char *)malloc (2 * sizeof (char));
    memcpy (Matrix2[Index], Matrix2Temp[Index], sizeof (char) * 2);
  }


  PrintTwoDimensionalArray (Matrix2, 2, 2);
  matrixColSize[0] = 2;
  printf ("The maximalSquare is %d\n", maximalSquare (Matrix2, 2, matrixColSize));

  Matrix3 = (char **)malloc (1 * sizeof (char *));
  for (Index = 0; Index < 1; Index++) {
    Matrix3[Index] = (char *)malloc (1 * sizeof (char));
    memcpy (Matrix3[Index], Matrix3Temp[Index], sizeof (char) * 1);
  }


  PrintTwoDimensionalArray (Matrix3, 1, 1);
  matrixColSize[0] = 1;
  printf ("The maximalSquare is %d\n", maximalSquare (Matrix3, 1, matrixColSize));
  return 0;
}



