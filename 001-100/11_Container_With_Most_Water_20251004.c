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

#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))

//
// You are given an integer array height of length n. There are n vertical lines
// drawn such that the two endpoints of the ith line are (i, 0) and (i, height[i]).
//
// Find two lines that together with the x-axis form a container, such that the
// container contains the most water.
//
// Return the maximum amount of water a container can store.
//
// Notice that you may not slant the container.
//
// Constraints:
//
// n == height.length
// 2 <= n <= 10^5
// 0 <= height[i] <= 10^4
//
int maxArea(int* height, int heightSize) {
  int  Res;
  int  Left;
  int  Right;

  Res   = 0;
  Left  = 0;
  Right = heightSize - 1;
  while (Right > Left) {
    Res =  MAX (Res, (Right - Left) * MIN (height[Left], height[Right]));
    if (height[Left] < height[Right]) {
      Left++;
    } else {
      Right--;
    }
  }

  return Res;
}


int
main (
  void
  )
{
  int    Result;
  int    nums1[] = {1,8,6,2,5,4,8,3,7};
  int    nums2[] = {1,1};

  //
  // Example 1:
  //
  //
  // Input: height = [1,8,6,2,5,4,8,3,7]
  // Output: 49
  // Explanation: The above vertical lines are represented by array [1,8,6,2,5,4,8,3,7]. In this case,
  // the max area of water (blue section) the container can contain is 49.
  // Example 2:
  //
  // Input: height = [1,1]
  // Output: 1
  //
  printf ("\n\n");


  Result = maxArea (nums1, sizeof (nums1) / sizeof (int));
  if (Result == 49) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but it is %d\n", 49, Result);
  }

  Result = maxArea (nums2, sizeof (nums2) / sizeof (int));
  if (Result == 1) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but it is %d\n", 1, Result);
  }

  return 0;
}