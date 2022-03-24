#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <limits.h>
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

#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))

int GetCount(int Row, int Col, int Mid) {
  int Ans;
  int Index;
  int Value;

  Ans = 0;
  for(Index = 1; Index <= Row; Index++) {
    Value = MIN(Mid / Index, Col);
    if (Value == 0) {
      return Ans;
    }
    Ans += Value;
  }
  return Ans;
}

//
//Nearly everyone has used the Multiplication Table. The multiplication table of size m x n
//is an integer matrix mat where mat[i][j] == i * j (1-indexed).
//
//Given three integers m, n, and k, return the kth smallest element in the m x n multiplication table.
//
int findKthNumber(int m, int n, int k){
  //
  // Same with 378. Kth Smallest Element in a Sorted Matrix.
  // Using binary search to resolve this question.
  // refer to https://leetcode.com/problems/kth-smallest-element-in-a-sorted-matrix/discuss/1322101/C%2B%2BJavaPython-MaxHeap-MinHeap-Binary-Search-Picture-Explain-Clean-and-Concise
  //
  int Left;
  int Right;
  int Mid;
  int Ans;

  Left = 1;
  Right = m * n;
  while (Left <= Right) {
    Mid = (Left + Right) / 2;
    if(GetCount (m, n, Mid) >= k) {
      Right = Mid - 1;
      Ans = Mid;
    } else {
      Left = Mid + 1;
    }
  }

  return Ans;
}
//
// Example 1:
// Input: m = 3, n = 3, k = 5
// Output: 3
// Explanation: The 5th smallest number is 3.
// Example 2:
//
//
// Input: m = 2, n = 3, k = 6
// Output: 6
// Explanation: The 6th smallest number is 6.
//
void
main (
  void
  )
{
  printf ("findKthNumber is %d\n", findKthNumber (3, 3, 5));
  printf ("findKthNumber is %d\n", findKthNumber (2, 3, 6));

}


