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

#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))
//
// The demons had captured the princess and imprisoned her in the bottom-right corner of a dungeon.
// The dungeon consists of m x n rooms laid out in a 2D grid. Our valiant knight was initially
// positioned in the top-left room and must fight his way through dungeon to rescue the princess.
//
// The knight has an initial health point represented by a positive integer. If at any point his
//   health point drops to 0 or below, he dies immediately.
//
// Some of the rooms are guarded by demons (represented by negative integers), so the knight loses
// health upon entering these rooms; other rooms are either empty (represented as 0) or contain magic
// orbs that increase the knight's health (represented by positive integers).
//
// To reach the princess as quickly as possible, the knight decides to move only rightward or downward in each step.
//
// Return the knight's minimum initial health so that he can rescue the princess.
//
// Note that any room can contain threats or power-ups, even the first room the knight enters and the
// bottom-right room where the princess is imprisoned.
//
// Input: dungeon = [[-2,-3,3],[-5,-10,1],[10,30,-5]]
// Output: 7
// Explanation: The initial health of the knight must be at least 7 if he follows the optimal path: RIGHT-> RIGHT -> DOWN -> DOWN.
//
// Input: dungeon = [[0]]
// Output: 1
//
// Runtime: 8 ms
// Memory Usage: 7.1 MB
//
int calculateMinimumHP(int** dungeon, int dungeonSize, int* dungeonColSize){
#if 0
  int    **Dp;
  int    Row;
  int    Col;
  int    Result;
  int    RowSize;
  int    ColSize;

//
// Runtime: 8 ms
// Memory Usage: 7.1 MB
//
  //
  // This should be a very classic question for DP algorithm.
  // knight from top right and pricess at bottom left. In any case, the knight must have life
  // larger or equal to alive. What is minimum value the knight need have.
  // The idea is the knight has at last 1 life after enter bottom left.
  // if last place is threat, the life must be 1 + threat value.
  // If last place is power-up, the life should still 1. (Note: the life must be larager or equal 1).
  // Because we reverse the road so we only can use up and left. (orignal is down and right).
  //
  //
  // What is definition of the field in DP ?
  // The field is the health value before the action by the dungeon is actived.
  // explain: we start from Dp[RowSize - 1][ColSize - 1]. If dungeon[RowSize - 1][ColSize - 1] is
  //          0 or postive value, then the value in Dp[RowSize - 1][ColSize - 1] is 1 can make the
  //          health is larger or equal to 1. if the dungeon[RowSize - 1][ColSize - 1] is negative
  //          value, the Dp[RowSize - 1][ColSize - 1] is 1 - dungeon[RowSize - 1][ColSize - 1].
  // ex: dungeon[RowSize - 1][ColSize - 1] is 0,  Dp[RowSize - 1][ColSize - 1] is 1
  //     dungeon[RowSize - 1][ColSize - 1] is 3,  Dp[RowSize - 1][ColSize - 1] is 1
  //     dungeon[RowSize - 1][ColSize - 1] is -3, Dp[RowSize - 1][ColSize - 1] is 4
  //     so "Dp[RowSize - 1][ColSize - 1] = MAX (1, 1 - dungeon[RowSize - 1][ColSize - 1]);"
  //
  //
  RowSize = dungeonSize;
  ColSize = dungeonColSize[0];
  Dp = (int **)malloc (RowSize * sizeof (int *));
  for (Row = 0; Row < RowSize; Row++) {
    Dp[Row] = (int *)malloc (ColSize * sizeof (int));
  }
  //
  // Set initial poiner
  //
  Dp[RowSize - 1][ColSize - 1] = MAX (1, 1 - dungeon[RowSize - 1][ColSize - 1]);
  if (RowSize == 1 && ColSize == 1) {
    goto Done;
  }
  //
  // Set last row and last col
  //

  for (Col = ColSize - 2; Col >= 0; Col--) {
     Dp[RowSize - 1][Col] = MAX (1, Dp[RowSize - 1][Col + 1] - dungeon[RowSize - 1][Col]);
  }

  if (RowSize == 1) {
    Dp[0][0] = MAX (1, Dp[0][1] - dungeon[0][0]);
    goto Done;
  }
  for (Row = RowSize - 2; Row >= 0; Row--) {
    Dp[Row][ColSize - 1] = MAX (1, Dp[Row + 1][ColSize - 1] - dungeon[Row][ColSize - 1]);
  }
  if (ColSize == 1) {
    Dp[0][0] = MAX (1, Dp[1][0] - dungeon[0][0]);
    goto Done;
  }
  //
  // Set Central part
  //
  for (Row = RowSize - 2; Row >= 0; Row--) {
    for (Col = ColSize - 2; Col >= 0; Col--) {
      Dp[Row][Col] = MAX (1, MIN (Dp[Row][Col + 1], Dp[Row + 1][Col]) - dungeon[Row][Col]);
    }
  }

Done:
  Result = Dp[0][0];
//  PrintTwoDimensionalArray (Dp, RowSize, ColSize);
  for (Row = 0; Row < RowSize; Row++) {
    free (Dp[Row]);
  }
  free (Dp);

  return Result;
#endif
  //
  // Try to using one dimensional array to reduce memory usage.
  //
//
// Runtime: 8 ms
// Memory Usage: 7.1 MB
//
  int    *Dp;
  int    Row;
  int    Col;
  int    Result;
  int    RowSize;
  int    ColSize;

  RowSize = dungeonSize;
  ColSize = dungeonColSize[0];
  Dp = (int *)malloc (ColSize * sizeof (int ));


  //
  // Set Central part
  //
  for (Row = RowSize - 1; Row >= 0; Row--) {
    for (Col = ColSize - 1; Col >= 0; Col--) {
      if (Row == RowSize - 1 && Col == ColSize - 1) {
        Dp[ColSize - 1] = MAX (1, 1 - dungeon[Row][Col]);
      } else if (Row == RowSize - 1) {
        Dp[Col] = MAX (1, Dp[Col + 1] - dungeon[Row][Col]);
      } else if (Col == ColSize - 1) {
        Dp[Col] = MAX (1, Dp[Col] - dungeon[Row][Col]);
      } else {
        Dp[Col] = MAX (1, MIN (Dp[Col + 1], Dp[Col]) - dungeon[Row][Col]);
      }
    }
  }

Done:
  Result = Dp[0];
  free (Dp);

  return Result;

}

void
main (
  void
  )
{
  int Matrix1Temp[3][3] = {{-2,-3,3}, {-5,-10,1}, {10,30,-5}};
  int **Matrix1;


  int Matrix2Temp[1][1] = {0};
  int **Matrix2;

  int Matrix3Temp[1][3] = {{1, -2, 3}};
  int **Matrix3;

  int Matrix4Temp[3][1] = {{1}, {-2}, {3}};
  int **Matrix4;


  int Matrix5Temp[3][3] = {{1,-3,2}, {0,-1,2}, {0,0,-2}};
  int **Matrix5;

  int Index;
  int *Rows;

  Matrix1 = (int **)malloc (3 * sizeof (int *));
  Rows    = (int *)malloc (3 * sizeof (int));
  for (Index = 0; Index < 3; Index++) {
    Matrix1[Index] = (int *)malloc (3 * sizeof (int));
    Rows[Index] = 3;
    memcpy (Matrix1[Index], Matrix1Temp[Index], sizeof (int) * 3);
  }
//  PrintTwoDimensionalArray (Matrix1, 3, 3);
  printf ("The minimum HP is %d\n", calculateMinimumHP (Matrix1, 3, Rows));

  Matrix2 = (int **)malloc (1 * sizeof (int *));
  Rows    = (int *)malloc (1 * sizeof (int));
  for (Index = 0; Index < 1; Index++) {
    Matrix2[Index] = (int *)malloc (1 * sizeof (int));
    Rows[Index] = 1;
    memcpy (Matrix2[Index], Matrix2Temp[Index], sizeof (int) * 1);
  }
//  PrintTwoDimensionalArray (Matrix2, 1, 1);
  printf ("The minimum HP is %d\n", calculateMinimumHP (Matrix2, 1, Rows));

  Matrix3 = (int **)malloc (1 * sizeof (int *));
  Rows    = (int *)malloc (1 * sizeof (int));
  for (Index = 0; Index < 1; Index++) {
    Matrix3[Index] = (int *)malloc (3 * sizeof (int));
    Rows[Index] = 3;
    memcpy (Matrix3[Index], Matrix3Temp[Index], sizeof (int) * 3);
  }
//  PrintTwoDimensionalArray (Matrix3, 1, 3);
  printf ("The minimum HP is %d\n", calculateMinimumHP (Matrix3, 1, Rows));


  Matrix4 = (int **)malloc (3 * sizeof (int *));
  Rows    = (int *)malloc (3 * sizeof (int));
  for (Index = 0; Index < 3; Index++) {
    Matrix4[Index] = (int *)malloc (1 * sizeof (int));
    Rows[Index] = 1;
    memcpy (Matrix4[Index], Matrix4Temp[Index], sizeof (int) * 1);
  }
//  PrintTwoDimensionalArray (Matrix4, 3, 1);
  printf ("The minimum HP is %d\n", calculateMinimumHP (Matrix4, 3, Rows));

  Matrix5 = (int **)malloc (3 * sizeof (int *));
  Rows    = (int *)malloc (3 * sizeof (int));
  for (Index = 0; Index < 3; Index++) {
    Matrix5[Index] = (int *)malloc (3 * sizeof (int));
    Rows[Index] = 3;
    memcpy (Matrix5[Index], Matrix5Temp[Index], sizeof (int) * 3);
  }
//  PrintTwoDimensionalArray (Matrix5, 3, 3);
  printf ("The minimum HP is %d\n", calculateMinimumHP (Matrix5, 3, Rows));  // Expect 1 but result is 2.
}
