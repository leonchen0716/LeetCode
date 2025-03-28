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

//// 
//// You are given an m x n integer matrix grid and an array queries of size k.
//// 
//// Find an array answer of size k such that for each integer queries[i] you start in the 
//// top left cell of the matrix and repeat the following process:
//// 
//// If queries[i] is strictly greater than the value of the current cell that you are in, 
//// then you get one point if it is your first time visiting this cell, and you can move 
//// to any adjacent cell in all 4 directions: up, down, left, and right.
//// Otherwise, you do not get any points, and you end this process.
//// After the process, answer[i] is the maximum number of points you can get. Note that for each query you are allowed to visit the same cell multiple times.
//// 
//// Constraints:
//// 
//// m == grid.length
//// n == grid[i].length
//// 2 <= m, n <= 1000
//// 4 <= m * n <= 10^5
//// k == queries.length
//// 1 <= k <= 104
//// 1 <= grid[i][j], queries[i] <= 10^6
////
////  Return the resulting array answer.
////
//// TLE.....
//// May need reduce unnecessary actions.
//// 
//int* maxPoints(int** grid, int gridSize, int* gridColSize, int* queries, int queriesSize, int* returnSize) {
//  int *Queue;
//  int QueueSize;
//  int Index;
//  int Left;
//  int Right;
//  char *Record;
//  int *Result;
//  int Action;
//  int Row;
//  int Col;
//  int CurrentRow;
//  int CurrentCol;
//  
//  
//  QueueSize = gridSize * gridColSize[0];
//  Queue  = malloc (QueueSize * sizeof (int));
//  Record = malloc (QueueSize * sizeof (char));
//  Result = malloc (queriesSize * sizeof (int));
//  for (Index = 0; Index < queriesSize; Index++) {
//    if (queries[Index] <= grid[0][0]) {
//      Result[Index] = 0;
//      continue;
//    }
//    memset (Record, 0, QueueSize);
//    Left  = 0;
//    Right = 1;
//    Queue[0] = 0;
//    Record[0] = 1;
//    while (Right > Left) {
//      Row = Queue[Left] >> 16;
//      Col = Queue[Left] & 0xFFFF;
//      Left++;
//      for (Action = 0; Action < 4; Action++) {
//        if ((Action & 2) == 0) {
//          CurrentRow = (Action & 1) == 0 ? Row - 1 : Row + 1;
//          CurrentCol = Col; 
//        } else {
//          CurrentRow = Row;
//          CurrentCol = (Action & 1) == 0 ? Col - 1 : Col + 1;
//        }        
//        if ((CurrentRow >= 0 && CurrentRow < gridSize) && 
//            (CurrentCol >= 0 && CurrentCol < gridColSize[0]) &&
//            (queries[Index] > grid[CurrentRow][CurrentCol]) &&
//            Record[CurrentRow * gridColSize[0] + CurrentCol] == 0) { 
//          Queue[Right++] = (CurrentRow << 16) + CurrentCol;
//          Record[CurrentRow * gridColSize[0] + CurrentCol] = 1;
//        }        
//      }
//    }
//    Result[Index] = Right;    
//  }
//  
//  *returnSize = queriesSize;
//  return Result;
//}

typedef struct {
  int  Row;
  int  Col;
} COORDINATE;

typedef struct {
  int  Value;
  int  Index;
} MAP;


int cmp(const void *a, const void *b)
{
 return ((MAP *)a)->Value - ((MAP *)b)->Value;
}


// 
// You are given an m x n integer matrix grid and an array queries of size k.
// 
// Find an array answer of size k such that for each integer queries[i] you start in the 
// top left cell of the matrix and repeat the following process:
// 
// If queries[i] is strictly greater than the value of the current cell that you are in, 
// then you get one point if it is your first time visiting this cell, and you can move 
// to any adjacent cell in all 4 directions: up, down, left, and right.
// Otherwise, you do not get any points, and you end this process.
// After the process, answer[i] is the maximum number of points you can get. Note that for each query you are allowed to visit the same cell multiple times.
// 
// Constraints:
// 
// m == grid.length
// n == grid[i].length
// 2 <= m, n <= 1000
// 4 <= m * n <= 10^5
// k == queries.length
// 1 <= k <= 104
// 1 <= grid[i][j], queries[i] <= 10^6
//
//  Return the resulting array answer.
//
// Still TLE.....
// May need reduce unnecessary actions.
// 
int* maxPoints(int** grid, int gridSize, int* gridColSize, int* queries, int queriesSize, int* returnSize) {
  int         *Queue;
  int         QueueSize;
  int         Index;
  int         Left;
  int         Right;
  char       *Record;
  int         *Result;
  int         Action;
  int         Row;
  int         Col;
  int         CurrentRow;
  int         CurrentCol;
  COORDINATE  Changes[4] = {{0, 1}, {0, -1},{1, 0}, {-1, 0}};
  MAP         *MapData;
  
  
  QueueSize = gridSize * gridColSize[0];
  Queue   = malloc (QueueSize * sizeof (int));
  Record  = malloc (QueueSize * sizeof (char));
  memset (Record, 0, QueueSize);
  Result  = malloc (queriesSize * sizeof (int));  
  MapData = malloc (queriesSize * sizeof (MAP));
  
  for (Index = 0; Index < queriesSize; Index++) {
    MapData[Index].Index = Index;
    MapData[Index].Value = queries[Index];
  }
 
  qsort (MapData, queriesSize, sizeof(MAP), cmp);
  
  Right = 1;
  Queue[0] = 0;
  Record[0] = 1;  
  for (Index = 0; Index < queriesSize; Index++) {
    if (MapData[Index].Value <= grid[0][0]) {
      Result[MapData[Index].Index] = 0;
      continue;
    }
    Left  = 0;
    while (Right > Left) {
      Row = Queue[Left] >> 16;
      Col = Queue[Left] & 0xFFFF;
      Left++;
      for (Action = 0; Action < 4; Action++) {     
        CurrentRow = Row + Changes[Action].Row;
        CurrentCol = Col + Changes[Action].Col;     
        if ((CurrentRow >= 0 && CurrentRow < gridSize) && 
            (CurrentCol >= 0 && CurrentCol < gridColSize[0]) &&
            Record[CurrentRow * gridColSize[0] + CurrentCol] == 0 &&
            MapData[Index].Value > grid[CurrentRow][CurrentCol]) { 
          Queue[Right++] = (CurrentRow << 16) + CurrentCol;
          Record[CurrentRow * gridColSize[0] + CurrentCol] = 1;
        }        
      }
    }
    Result[MapData[Index].Index] = Right;    
  }
  
  *returnSize = queriesSize;
  return Result;
}


int
main (
  void
  )
{
  int ReturnSize;
  int  Cols;
  int Index;
  int *ReturnBuffer;
  int Logs1[3][3] = {{1,2,3},{2,5,7},{3,5,1}};
  int Query1[3] = {5, 6, 2};
  int Logs2[2][3] = {{5,2,1},{1,1,2}};
  int Query2[1] = {3};
  int **Logs;

  printf ("\n\n");

  Logs = malloc (3 * sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Logs[Index] = malloc (3 * sizeof (int));
    memcpy (Logs[Index], Logs1[Index], sizeof (int) * 3);
  }
//  PrintTwoDimensionalArray (Logs, 3, 3);
  Cols = 3;
  ReturnBuffer = maxPoints (Logs, 3, &Cols, Query1, sizeof(Query1) / sizeof(int),  &ReturnSize);
  printf ("The Result is :\n");
  PrintArray (ReturnBuffer, ReturnSize);

  printf ("\n\n");

  Logs = malloc (2 * sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Logs[Index] = malloc (3 * sizeof (int));
    memcpy (Logs[Index], Logs2[Index], sizeof (int) * 3);
  }
//  PrintTwoDimensionalArray (Logs, 2, 3);
  Cols = 3;
  ReturnBuffer = maxPoints (Logs, 2, &Cols, Query2, sizeof(Query2) / sizeof(int),  &ReturnSize);
  printf ("The Result is :\n");
  PrintArray (ReturnBuffer, ReturnSize);


   
 return 0;
}