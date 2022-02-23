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

int cmp2(const void *a, const void *b)
{
 int *A = *(int **)a;
 int *B = *(int **)b;

 if (A[1] != B[1]) {
   return A[1] - B[1];
 }
 return A[0] - B[0];
}

//
// You are given an array of n pairs pairs where pairs[i] = [lefti, righti]
// and lefti < righti.
//
// A pair p2 = [c, d] follows a pair p1 = [a, b] if b < c. A chain of pairs
//   can be formed in this fashion.
//
// Return the length longest chain which can be formed.
//
// You do not need to use up all the given intervals. You can select
// pairs in any order.
//
// Runtime: 59 ms
// Memory Usage: 8.8 MB
//
int findLongestChain(int** pairs, int pairsSize, int* pairsColSize){
  int  Count;
  int  Index;
  int  EndValue;

  //
  // The idea is sorted by end of value form small to large.
  // and then using greedy method to find the first item can
  // match the rule value.
  //
  qsort (pairs, pairsSize, sizeof (int*), cmp2);
  Count    = 1;
  EndValue = pairs[0][1];
  for (Index = 1; Index < pairsSize; Index++) {
    if (pairs[Index][0] > EndValue) {
      Count++;
      EndValue = pairs[Index][1];
    }
  }

  return Count;
}
//
// Example 1:
//
// Input: pairs = [[1,2],[2,3],[3,4]]
// Output: 2
// Explanation: The longest chain is [1,2] -> [3,4].
// Example 2:
//
// Input: pairs = [[1,2],[7,8],[4,5]]
// Output: 3
// Explanation: The longest chain is [1,2] -> [4,5] -> [7,8].
//
void
main (
  void
  )
{
  int Matrix1Temp[3][2] = {{1,2}, {2,3}, {3,4}};
  int **Matrix1;
  int Matrix2Temp[3][2] = {{1,2},{7,8},{4,5}};
  int **Matrix2;
  int Index;
  int Col;

  Col = 2;
  Matrix1 = (int **)malloc (3 * sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Matrix1[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Matrix1[Index], Matrix1Temp[Index], sizeof (int) * 2);
  }
//  PrintTwoDimensionalArray (Matrix1, 3, 2);
  printf ("The findLongestChain is %d\n", findLongestChain (Matrix1, 3, &Col));


  Matrix2 = (int **)malloc (3 * sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Matrix2[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Matrix2[Index], Matrix2Temp[Index], sizeof (int) * 2);
  }
//  PrintTwoDimensionalArray (Matrix2, 3, 2);
  printf ("The findLongestChain is %d\n", findLongestChain (Matrix2, 3, &Col));

}

