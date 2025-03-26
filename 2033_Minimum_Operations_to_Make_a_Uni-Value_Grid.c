#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

int Cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}

// 
// You are given a 2D integer grid of size m x n and an integer x. In one operation, 
// you can add x to or subtract x from any element in the grid.
// 
// A uni-value grid is a grid where all the elements of it are equal.
// 
// Return the minimum number of operations to make the grid uni-value. If it is not 
// possible, return -1.
//  
// Constraints:
// 
// m == grid.length
// n == grid[i].length
// 1 <= m, n <= 10^5
// 1 <= m * n <= 10^5
// 1 <= x, grid[i][j] <= 10^4  
//   
// Runtime  59    ms   Beats  100.00%
// Memory   32.86 MB   Beats  50.00%
//
int minOperations(int** grid, int gridSize, int* gridColSize, int x) {
  int   Row;
  int   Col;
  int   *Buffer;
  int   Count;
  int   Current;
  
  //
  // Conver 2-deminsions array to array and sort it to find median first.
  // Enhance code to return ASAP.
  //
  Buffer = malloc (gridSize * gridColSize[0] * sizeof(int));    
  for (Row = 0; Row < gridSize; Row++) {
    for (Col = 0; Col < gridColSize[0]; Col++) {
      if ((grid[Row][Col] - grid[0][0]) % x != 0) {
        return -1;
      }
      Buffer[Row * gridColSize[0] + Col] = grid[Row][Col];
    }
  }
  qsort (Buffer, gridSize * gridColSize[0], sizeof (int), Cmp);  
  Current = Buffer[gridSize * gridColSize[0] / 2];
  
  //
  // Using median to find minimum steps if possible
  //
  Count   = 0;
  for (Row = 0; Row < gridSize; Row++) {
    for (Col = 0; Col < gridColSize[0]; Col++) {   
      Count += abs ((grid[Row][Col] - Current) / x);
    }
  }   
  return Count;
}
  //
  // Not average but median.
  //

//int minOperations(int** grid, int gridSize, int* gridColSize, int x) {
//  int   Row;
//  int   Col;
//  int   Min;
//  int   Max;
//  int   Count;
//  int   Current;
//  int   Steps;
//  
//  //
//  // 
//  //
//  Min = INT_MAX;
//  Max = INT_MIN;
//  //
//  // Make sure if it is possible to make all of values in grid are the smae.
//  //
//  for (Row = 0; Row < gridSize; Row++) {
//    for (Col = 0; Col < gridColSize[0]; Col++) {
//      if ((grid[Row][Col] - grid[0][0]) % x != 0) {
//        return -1;
//      } 
//      if (Min > grid[Row][Col]) {
//        Min = grid[Row][Col];
//      }
//      if (Max < grid[Row][Col]) {
//        Max = grid[Row][Col];
//      }      
//    }
//  }
//  Steps = (Max - Min) / x / 2;
//  Current = Min + Steps * x; 
//  Count = 0;  
//  for (Row = 0; Row < gridSize; Row++) {
//    for (Col = 0; Col < gridColSize[0]; Col++) {  
//      Count += abs ((grid[Row][Col] - Current) / x);
//    }
//  }  
// 
//  return Count;
//}

int
main (
  void
  )
{
  int Number;
  int Cols;
  int Index;
  int Logs1[2][2] = {{2,4},{6,8}};
  int Logs2[2][2] = {{1,5},{2,3}};
  int Logs3[2][2] = {{1,2},{3,4}};
  int Logs4[2][2] = {{931,128},{639,712}};
  int **Logs;


  printf ("\n\n");

  Logs = malloc (2 * sizeof (int *));
  for (Index = 0; Index < 2; Index++) {
    Logs[Index] = malloc (2 * sizeof (int));
    memcpy (Logs[Index], Logs1[Index], sizeof (int) * 2);
  }
  Cols = 2;
  Number = minOperations ((int **)Logs, 2, &Cols, 2);
  if (Number == 4) {
    printf ("The minimum operations are %d and result is passed.\n", Number);
  } else {
    printf ("The minimum operations are %d and result is failed. The result should be 4.\n", Number);
  }

  Logs = malloc (2 * sizeof (int *));
  for (Index = 0; Index < 2; Index++) {
    Logs[Index] = malloc (2 * sizeof (int));
    memcpy (Logs[Index], Logs2[Index], sizeof (int) * 2);
  }
  Cols = 2;
  Number = minOperations ((int **)Logs, 2, &Cols, 1);
  if (Number == 5) {
    printf ("The minimum operations are %d and result is passed.\n", Number);
  } else {
    printf ("The minimum operations are %d and result is failed. The result should be 5.\n", Number);
  }

  Logs = malloc (2 * sizeof (int *));
  for (Index = 0; Index < 2; Index++) {
    Logs[Index] = malloc (2 * sizeof (int));
    memcpy (Logs[Index], Logs3[Index], sizeof (int) * 2);
  }
  Cols = 2;
  Number = minOperations ((int **)Logs, 2, &Cols, 2);
  if (Number == -1) {
    printf ("It's  impossible to make all of values in grid are equal and result is passed.\n", Number);
  } else {
    printf ("The minimum operations are %d and result is failed. It's impossible to make all of values in grid are equal and result is passed.\n", Number);
  }

  Logs = malloc (2 * sizeof (int *));
  for (Index = 0; Index < 2; Index++) {
    Logs[Index] = malloc (2 * sizeof (int));
    memcpy (Logs[Index], Logs4[Index], sizeof (int) * 2);
  }
  Cols = 2;
  Number = minOperations ((int **)Logs, 2, &Cols, 73);
  if (Number == 12) {
    printf ("The minimum operations are %d and result is passed.\n", Number);
  } else {
    printf ("The minimum operations are %d and result is failed. The result should be 12.\n", Number);
  }

  return 0;
}