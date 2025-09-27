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

void
PrintStrings (char **matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %s", matrix[Row]);
  }
  printf ("\n");
}

double CalculateArea (int *P1, int *P2, int *P3) {
  double  D1;
  double  D2;
  double  D3;
  double  s;
  //
  // Use Heron's formula
  //
  D1 = sqrt (pow ((double)(P1[0] - P2[0]), 2.0) + pow ((double)(P1[1] - P2[1]), 2.0));
  D2 = sqrt (pow ((double)(P1[0] - P3[0]), 2.0) + pow ((double)(P1[1] - P3[1]), 2.0));
  D3 = sqrt (pow ((double)(P2[0] - P3[0]), 2.0) + pow ((double)(P2[1] - P3[1]), 2.0));
  s=(D1 + D2 + D3)/2.00000;
  return sqrt (s * (s - D1) * (s - D2) * (s - D3));
}
//
// Given an array of points on the X-Y plane points where points[i] = [xi, yi], return the area of
// the largest triangle that can be formed by any three different points. Answers within 10^-5 of the
// actual answer will be accepted.
//
// Constraints:
//
// 3 <= points.length <= 50
// -50 <= xi, yi <= 50
// All the given points are unique.
//
//
// Runtime  3    ms  Beats  32.08%
// Memory   8.76 MB  Beats  20.75%
//
double largestTriangleArea(int** points, int pointsSize, int* pointsColSize) {
  double   MaxSize;
  double   Size;

  //
  // Brute force to calcuate area and return the max one.
  //
  MaxSize = 0;
  for (int i = 0; i < pointsSize - 2; i++) {
    for (int j = i + 1; j < pointsSize - 1; j++) {
      for (int k = j + 1; k < pointsSize; k++) {
        Size = CalculateArea (points[i], points[j], points[k]);
        if (Size > MaxSize) {
          MaxSize = Size;
        }
      }
    }
  }

  return MaxSize;
}


int
main (
  void
  )
{
  double    Result;
  int       nums1[5][2] = {{0,0},{0,1},{1,0},{0,2},{2,0}};
  int       nums2[3][2] = {{1,0},{0,0},{0,1}};
  int       nums3[5][2] = {{2,5},{7,7},{10,8},{10,10},{1,1}};
  int       Col;
  int       Row;
  int       **nums;
  //
  // Example 1:
  //
  //
  // Input: points = [[0,0],[0,1],[1,0],[0,2],[2,0]]
  // Output: 2.00000
  // Explanation: The five points are shown in the above figure. The red triangle is the largest.
  // Example 2:
  //
  // Input: points = [[1,0],[0,0],[0,1]]
  // Output: 0.50000
  //
  printf ("\n\n");

//  Row = 5;
//  Col = 2;
//  nums = malloc (Row * sizeof (int));
//  for (int i = 0; i < Row; i++) {
//    nums[i] = malloc (Col * sizeof (int));
//    memcpy (nums[i], nums1[i], Col * sizeof (int));
//  }
//
//  Result = largestTriangleArea (nums, Row, &Col);
//  if (Result <= 2.0 + 0.00001 && Result >= 2.0 - 0.00001) {
//    printf ("The test reuslt is passed and the result is %llf\n", Result);
//  } else {
//    printf ("The test reuslt is failed. The expected result is %llf but it is %llg\n", 2.0, Result);
//  }
//
//  Row = 3;
//  Col = 2;
//  nums = malloc (Row * sizeof (int));
//  for (int i = 0; i < Row; i++) {
//    nums[i] = malloc (Col * sizeof (int));
//    memcpy (nums[i], nums2[i], Col * sizeof (int));
//  }
//
//  Result = largestTriangleArea (nums, Row, &Col);
//  if (Result <= 0.5 + 0.00001 && Result >= 0.5 - 0.00001) {
//    printf ("The test reuslt is passed and the result is %llf\n", Result);
//  } else {
//    printf ("The test reuslt is failed. The expected result is %llf but it is %llg\n", 0.5, Result);
//  }

  Row = 5;
  Col = 2;
  nums = malloc (Row * sizeof (int));
  for (int i = 0; i < Row; i++) {
    nums[i] = malloc (Col * sizeof (int));
    memcpy (nums[i], nums3[i], Col * sizeof (int));
  }

  Result = largestTriangleArea (nums, Row, &Col);
  if (Result <= 14.5 + 0.00001 && Result >= 14.5 - 0.00001) {
    printf ("The test reuslt is passed and the result is %llf\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %llf but it is %llg\n", 14.5, Result);
  }

  return 0;
}