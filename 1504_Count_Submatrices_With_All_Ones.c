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
#if 0
int GetMatCnt (int **Matrix, int Row, int Col, int TotalRow, int TotalCol) {
  int  Min;
  int  Res;
  int  j;

  if (Matrix[Row][Col] == 0) {
    return 0;
  }
  Min = TotalCol - Col;
  Res = 0;
  for (int i = Row; i < TotalRow && Matrix[i][Col] == 1; i++) {
    for (j = Col; j < Col + Min && Matrix[i][j] == 1; j++);
    if (j - Col < Min) {
      Min = j - Col;
    }
    Res += Min;
  }
  return Res;
}

//
// Given an m x n binary matrix mat, return the number of submatrices that have all ones.
//
// Constraints:
//
// 1 <= m, n <= 150
// mat[i][j] is either 0 or 1.
//
//
// Runtime  220   ms   Beats   14.29%
// Memory   11.14 MB   Beats  35.71%
//
int numSubmat(int** mat, int matSize, int* matColSize) {
  int  Row;
  int  Col;
  int  Cnt;

  //
  // Using every item in 2-dimension array as up-left pointer to calcuate if this
  // item can contain how many squares and sum all of them.
  //
  Cnt = 0;
  for (Row = 0; Row < matSize; Row++) {
    for (Col = 0; Col < matColSize[0]; Col++) {
      Cnt += GetMatCnt (mat, Row, Col, matSize, matColSize[0]);
    }
  }

  return Cnt;
}
#endif

#if 0
//
// Given an m x n binary matrix mat, return the number of submatrices that have all ones.
//
// Constraints:
//
// 1 <= m, n <= 150
// mat[i][j] is either 0 or 1.
//
//
// Runtime  5     ms  Beats  64.29%
// Memory   11.96 MB  Beats  7.14%
//
int numSubmat(int** mat, int matSize, int* matColSize) {
  int  **Record;
  int  Row;
  int  Col;
  int  Res;
  int  Min;
  int  i;

  //
  // Enhance brute force solution to record the counter in
  // 2-dimension array to enhance perofrmance.
  //
  Record = malloc (matSize * sizeof (int *));
  for (Row = 0; Row < matSize; Row++) {
    Record[Row] = calloc (matColSize[0], sizeof (int));
  }
  for (Row = 0; Row < matSize; Row++) {
    for (Col = matColSize[0] - 1; Col >= 0; Col--) {
      if (mat[Row][Col] == 1) {
        Record[Row][Col] = 1;
        if (Col != matColSize[0] - 1) {
          Record[Row][Col] += Record[Row][Col + 1];
        }
      }
    }
  }
  Res = 0;
  for (Row = 0; Row < matSize; Row++) {
    for (Col = 0; Col < matColSize[0]; Col++) {
      if (Record[Row][Col] == 0) {
        continue;
      }
      Min = Record[Row][Col];
      for (i = Row; i < matSize && Record[i][Col] != 0; i++) {
        if (Min > Record[i][Col]) {
          Min = Record[i][Col];
        }
        Res += Min;
      }
    }
  }
  for (Row = 0; Row < matSize; Row++) {
    free (Record[Row]);
  }
  free (Record);
  return Res;
}
#endif

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

#if 1
int Helper (int *R, int Cnt) {
  int  *Sum;
  int  *Stack;
  int  Top;
  int  Pre;
  int  Res;

  Sum   = malloc (Cnt * sizeof (int));
  Stack = malloc (Cnt * sizeof (int));
  Top = -1;

  for (int i = 0; i < Cnt; i++) {
    while (Top >= 0 && R[Stack[Top]] >= R[i]) {
      Top--;
    }
    if (Top >= 0) {
      Pre  = Stack[Top];
      Sum[i] = Sum[Pre];
      Sum[i] += R[i] * (i - Pre);
    } else {
      Sum[i] = R[i] * (i + 1);
    }
    Stack[++Top] = i;
  }
  Res = 0;

  for (int i = 0; i < Cnt; i++) {
    Res += Sum[i];
  }
  free (Sum);
  free (Stack);

  return Res;
}


//
// Given an m x n binary matrix mat, return the number of submatrices that have all ones.
//
// Constraints:
//
// 1 <= m, n <= 150
// mat[i][j] is either 0 or 1.
//
//
// Runtime  7     ms  Beats  57.14%
// Memory   12.96 MB  Beats  7.14%
//
// Runtime 3     ms  Beats  85.71%
// Memory  11.20 MB  Beats  28.57%
//
int numSubmat(int** mat, int matSize, int* matColSize) {
  int  Record[150] = {0};
  int  Stack[150];
  int  Sum[150];
  int  Top;
  int  Row;
  int  Col;
  int  Res;
  int  Pre;

  //
  // Refer to https://leetcode.com/problems/count-submatrices-with-all-ones/solutions/720265/java-detailed-explanation-from-o-mnm-to-o-mn-by-using-stack/?envType=daily-question&envId=2025-08-21https://leetcode.com/problems/count-submatrices-with-all-ones/solutions/720265/java-detailed-explanation-from-o-mnm-to-o-mn-by-using-stack/?envType=daily-question&envId=2025-08-21
  // to implement solution by using monotonic stack
  Res = 0;
  for (Row = 0; Row < matSize; Row++) {
    for (Col = 0; Col < matColSize[0]; Col++) {
      if (mat[Row][Col] == 0) {
        Record[Col] = 0;
      } else {
        Record[Col] += 1;
      }
    }
    Top = -1;
    for (int i = 0; i < matColSize[0]; i++) {
      while (Top >= 0 && Record[Stack[Top]] >= Record[i]) {
        Top--;
      }
      if (Top >= 0) {
        Pre  = Stack[Top];
        Sum[i] = Sum[Pre];
        Sum[i] += Record[i] * (i - Pre);
      } else {
        Sum[i] = Record[i] * (i + 1);
      }
      Stack[++Top] = i;
    }
    for (int i = 0; i < matColSize[0]; i++) {
      Res += Sum[i];
    }
  }
  return Res;
}
#endif

int
main (
  void
  )
{
  int  Result;
  int  nums1[3][3] = {{1,0,1}, {1,1,0}, {1,1,0}};
  int  nums2[3][4] = {{0,1,1,0}, {0,1,1,1}, {1,1,1,0}};
  int  **nums;
  int  Row;
  int  Col;
  //
  // Example 1:
  //
  //
  // Input: mat = [[1,0,1],[1,1,0],[1,1,0]]
  // Output: 13
  // Explanation:
  // There are 6 rectangles of side 1x1.
  // There are 2 rectangles of side 1x2.
  // There are 3 rectangles of side 2x1.
  // There is 1 rectangle of side 2x2.
  // There is 1 rectangle of side 3x1.
  // Total number of rectangles = 6 + 2 + 3 + 1 + 1 = 13.
  // Example 2:
  //
  //
  // Input: mat = [[0,1,1,0],[0,1,1,1],[1,1,1,0]]
  // Output: 24
  // Explanation:
  // There are 8 rectangles of side 1x1.
  // There are 5 rectangles of side 1x2.
  // There are 2 rectangles of side 1x3.
  // There are 4 rectangles of side 2x1.
  // There are 2 rectangles of side 2x2.
  // There are 2 rectangles of side 3x1.
  // There is 1 rectangle of side 3x2.
  // Total number of rectangles = 8 + 5 + 2 + 4 + 2 + 2 + 1 = 24.
  //
  printf ("\n\n");

  nums = malloc (3 * sizeof (int *));
  for (Row = 0; Row < 3; Row++) {
    nums[Row] = malloc (3 * sizeof (int));
    memcpy (nums[Row], nums1[Row], sizeof (int) * 3);
  }
  Col = 3;
  Result = numSubmat (nums, 3, &Col);
  if (Result == 13) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 13, Result);
  }


  nums = malloc (3 * sizeof (int *));
  for (Row = 0; Row < 3; Row++) {
    nums[Row] = malloc (4 * sizeof (int));
    memcpy (nums[Row], nums2[Row], sizeof (int) * 4);
  }
  Col = 4;
  Result = numSubmat (nums, 3, &Col);
  if (Result == 24) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 24, Result);
  }



  return 0;
}