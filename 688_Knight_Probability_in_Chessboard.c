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


double ***mDp;

double Find (int Size, int Step, int Row, int Col) {
  double Probability;

  if (Row < 0 || Row >= Size || Col < 0 || Col >= Size) {
    return 0;
  }
  if (Step == 0) {
    return 1;
  }
  if (mDp[Row][Col][Step] != 0) {
    return mDp[Row][Col][Step];
  }

  Probability = Find (Size, Step - 1, Row - 2, Col - 1) + Find (Size, Step - 1, Row + 2, Col + 1) +
                Find (Size, Step - 1, Row + 2, Col - 1) + Find (Size, Step - 1, Row - 2, Col + 1) +
                Find (Size, Step - 1, Row - 1, Col - 2) + Find (Size, Step - 1, Row + 1, Col + 2) +
                Find (Size, Step - 1, Row + 1, Col - 2) + Find (Size, Step - 1, Row - 1, Col + 2);
  Probability /= 8;
  mDp[Row][Col][Step] = Probability;
  return Probability;
}

//
// On an n x n chessboard, a knight starts at the cell (row, column) and attempts to
// make exactly k moves. The rows and columns are 0-indexed, so the top-left cell is
// (0, 0), and the bottom-right cell is (n - 1, n - 1).
//
// A chess knight has eight possible moves it can make, as illustrated below. Each move is
// two cells in a cardinal direction, then one cell in an orthogonal direction.
//
// Each time the knight is to move, it chooses one of eight possible moves uniformly at random
// (even if the piece would go off the chessboard) and moves there.
//
// The knight continues moving until it has made exactly k moves or has moved off the chessboard.
//
// Return the probability that the knight remains on the board after it has stopped moving.
//
// Runtime: 8 ms
// Memory Usage: 7.9 MB
//
double knightProbability(int n, int k, int row, int column){
  int    RIndex;
  int    CIndex;
  double Res;

  //
  // If it cause MLE, we can use only two tables (current and Next) to
  // record the Dp info to reduce memory consumption.
  //
  mDp = malloc (n * sizeof (double **));
  for (RIndex = 0; RIndex < n; RIndex++) {
    mDp[RIndex] = malloc (n * sizeof (double *));
  }
  for (RIndex = 0; RIndex < n; RIndex++) {
    for (CIndex = 0; CIndex < n; CIndex++) {
      mDp[RIndex][CIndex] = calloc (k + 1, sizeof (double));
    }
  }
  return Find (n, k, row, column);
}
//
// Example 1:
//
// Input: n = 3, k = 2, row = 0, column = 0
// Output: 0.06250
// Explanation: There are two moves (to (1,2), (2,1)) that will keep the knight on the board.
// From each of those positions, there are also two moves that will keep the knight on the board.
// The total probability the knight stays on the board is 0.0625.
// Example 2:
//
// Input: n = 1, k = 0, row = 0, column = 0
// Output: 1.00000
//
void
main (
  void
  )
{
  printf ("knightProbability is %lf\n", knightProbability (3, 2, 0, 0));
  printf ("knightProbability is %lf\n", knightProbability (1, 0, 0, 0));
  printf ("knightProbability is %lf\n", knightProbability (3, 3, 0, 0));
}


