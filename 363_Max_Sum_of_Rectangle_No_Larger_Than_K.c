#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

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

//
// This is O(n^2) time complexity algorithm. Should find better way to improve this
// algorithm.
//
int NotLargerThanSubArray (int* Nums, int NumsSize, int Ceil) {
  int  Start;
  int  End;
  int  Max;
  int  Total;

  Max = INT_MIN;
  for (Start = 0; Start < NumsSize; Start++) {
    Total = 0;
    for (End = Start; End >= 0; End--) {
      Total += Nums[End];
      if (Total <= Ceil && Max < Total) {
        Max = Total;
      }
    }
  }
  return Max;
}

//
// This is O(n) time complexity algorithm.
// Kadane's algorithm
//
int MaxSubArray(int* Nums, int NumsSize) {
  int  Index;
  int  Max;
  int  BestMax;

  Max = Nums[0];
  BestMax = Nums[0];
  for (Index = 1; Index < NumsSize; Index++) {
    Max += Nums[Index];
    if (Max < Nums[Index]) {
      Max = Nums[Index];
    }
    if (BestMax < Max) {
      BestMax = Max;
    }
  }
  return BestMax;
}

void AddRecord (int** matrix, int Row, int Col, int matrixSize, int *Record) {
  int  Index;

  for (Index = Row; Index < matrixSize; Index++) {
    Record[Index] += matrix[Index][Col];
  }
}


//
// Given an m x n matrix matrix and an integer k, return the max sum of a rectangle in
// the matrix such that its sum is no larger than k.
//
// It is guaranteed that there will be a rectangle with a sum no larger than k.
//
// Runtime: 96 ms
// Memory Usage: 7 MB
//
int maxSumSubmatrix(int** matrix, int matrixSize, int* matrixColSize, int k){
  int  *Record;
  int  Row;
  int  Col;
  int  Max;
  int  BestMax;
  int  Index;

  //
  // refer to https://www.youtube.com/watch?v=-FgseNO-6Gk&t=1457s
  // and https://leetcode.com/problems/max-sum-of-rectangle-no-larger-than-k/discuss/363968/C%2B%2B-20-ms-99-solution
  //
  // loop 1 - from Col 0 to last Col
  // loop 2 - form Loop 1 Col to last Col.
  // loop 3 - Add value to record.
  //
  BestMax = INT_MIN;
  Record = (int *)malloc (matrixSize * sizeof (int));
  for (Index = 0; Index < matrixColSize[0]; Index++) {
    //
    // Return as eqarly as possible to improve performance.
    //
    if (BestMax == k) {
      return k;
    }
    memset (Record, 0, matrixSize * sizeof (int));
    for (Col = Index; Col < matrixColSize[0]; Col++) {
      for (Row = 0; Row < matrixSize; Row++) {
        Record[Row] += matrix[Row][Col];
      }
      //
      // Try to find max value by Kadane's algorithm first to improve performance.
      // if Max value is equal or smaller than ceil. needn't do slower algorithm to
      // find max value is smaller or equal tahn ceil.
      //
      Max = MaxSubArray (Record, matrixSize);
      if (Max <= k) {
        if (Max > BestMax) {
          BestMax = Max;
        }
        continue;
      }
      //
      // Slower algorithm to find max value which isn't larger than ceil
      // O(n^2).
      // TODO; find a way to improve the performance for this algorithm.
      //
      Max = NotLargerThanSubArray (Record, matrixSize, k);
      if (Max > BestMax) {
        BestMax = Max;
      }
    }
  }
  free (Record);
  return BestMax;
}

void
main (
  void
  )
{
  //
  // Input: matrix = [[1,0,1],[0,-2,3]], k = 2
  // Output: 2
  // Explanation: Because the sum of the blue rectangle [[0, 1], [-2, 3]] is 2, and 2 is the max number no larger than k (k = 2).
  // Example 2:
  //
  // Input: matrix = [[2,2,-1]], k = 3
  // Output: 3
  //
  int    Matrix1Temp[2][3] = {{1,0,1}, {0,-2,3}};
  int    **Matrix1;
  int    Matrix2Temp[1][3] = {{2,2,-1}};
  int    **Matrix2;
  int   Index;
  int   ColSize;
  int   Test[5] = {1, -2, 3 , 5, -4};

//  Matrix1 = (int **)malloc (2 * sizeof (int *));
//  for (Index = 0; Index < 2; Index++) {
//    Matrix1[Index] = (int *)malloc (3 * sizeof (int));
//    memcpy (Matrix1[Index], Matrix1Temp[Index], sizeof (int) * 3);
//  }
//  PrintTwoDimensionalArray (Matrix1, 2, 3);
//  ColSize = 3;
//  printf ("The maxSumSubmatrix value is %d\n", maxSumSubmatrix (Matrix1, 2, &ColSize, 2));

  Matrix2 = (int **)malloc (1 * sizeof (int *));
  for (Index = 0; Index < 1; Index++) {
    Matrix2[Index] = (int *)malloc (3 * sizeof (int));
    memcpy (Matrix2[Index], Matrix2Temp[Index], sizeof (int) * 3);
  }
  PrintTwoDimensionalArray (Matrix2, 1, 3);
  ColSize = 3;
  printf ("The maxSumSubmatrix value is %d\n", maxSumSubmatrix (Matrix2, 1, &ColSize, 1));

//  PrintArray (Test, 5);
//  printf ("The MaxSubArray is %d\n", MaxSubArray (Test, 5));
//  printf ("The NotLargerThanSubArray is %d\n", NotLargerThanSubArray (Test, 5, 0));
}



