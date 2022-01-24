#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))

int RemoveBoxHelper (int* Boxes, int Left, int Right, int Same, int ***Dp) {
  int LeftOrg;
  int SameOrg;
  int Result;
  int Select;

  if (Left > Right) {
    return 0;
  }
  if (Dp[Left][Right][Same] != 0) {
    return Dp[Left][Right][Same];
  }
  LeftOrg  = Left;
  SameOrg  = Same;
  for ( ; Left + 1 <= Right && Boxes[Left] == Boxes[Left + 1]; Left++, Same++);
  Result = (Same + 1) * (Same + 1) + RemoveBoxHelper (Boxes, Left + 1, Right, 0, Dp);
  for (Select = Left + 1; Select <= Right; Select++) {
    if (Boxes[Left] == Boxes[Select]) {
      Result = MAX (Result, RemoveBoxHelper (Boxes, Left + 1, Select - 1, 0, Dp) + RemoveBoxHelper (Boxes, Select, Right, Same + 1, Dp));
    }
  }
  Dp[LeftOrg][Right][SameOrg] = Result;
  return Result;
}

//
// You are given several boxes with different colors represented by different positive numbers.
//
// You may experience several rounds to remove boxes until there is no box left. Each time you
// can choose some continuous boxes with the same color (i.e., composed of k boxes, k >= 1),
// remove them and get k * k points.
//
// Return the maximum points you can get.
//
int removeBoxes(int* boxes, int boxesSize){
  int  ***Dp;
  int  Row;
  int  Col;
  int  Result;

  //
  // Refer to https://leetcode.com/problems/remove-boxes/discuss/101310/Java-top-down-and-bottom-up-DP-solutions
  //
  Dp = malloc (boxesSize * sizeof (int **));
  for (Row = 0; Row < boxesSize; Row++) {
    Dp[Row]  = malloc (boxesSize * sizeof (int *));
  }
  for (Row = 0; Row < boxesSize; Row++) {
    for (Col = 0; Col < boxesSize; Col++) {
      Dp[Row][Col] = calloc (boxesSize, sizeof (int));
    }
  }

  Result = RemoveBoxHelper (boxes, 0, boxesSize - 1, 0, Dp);

  for (Row = 0; Row < boxesSize; Row++) {
    for (Col = 0; Col < boxesSize; Col++) {
      free (Dp[Row][Col]);
    }
  }
  for (Row = 0; Row < boxesSize; Row++) {
    free (Dp[Row]);
  }
  free (Dp);
  return Result;
}
//
// Example 1:
//
// Input: boxes = [1,3,2,2,2,3,4,3,1]
// Output: 23
// Explanation:
// [1, 3, 2, 2, 2, 3, 4, 3, 1]
// ----> [1, 3, 3, 4, 3, 1] (3*3=9 points)
// ----> [1, 3, 3, 3, 1] (1*1=1 points)
// ----> [1, 1] (3*3=9 points)
// ----> [] (2*2=4 points)
// Example 2:
//
// Input: boxes = [1,1,1]
// Output: 9
// Example 3:
//
// Input: boxes = [1]
// Output: 1
//
void
main (
  void
  )
{
  int  Nums1[9] = {1,3,2,2,2,3,4,3,1};
  int  Nums2[3] = {1,1,1};
  int  Nums3[1] = {1};

  printf ("removeBoxes is %d\n", removeBoxes (Nums1, 9));
  printf ("removeBoxes is %d\n", removeBoxes (Nums2, 3));
  printf ("removeBoxes is %d\n", removeBoxes (Nums3, 1));
}