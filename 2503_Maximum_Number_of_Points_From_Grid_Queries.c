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

//typedef struct {
//  int  Row;
//  int  Col;
//} COORDINATE;
//
//typedef struct {
//  int  Value;
//  int  Index;
//} MAP;
//
//
//int cmp(const void *a, const void *b)
//{
// return ((MAP *)a)->Value - ((MAP *)b)->Value;
//}
//
//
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
//// Still TLE.....
//// May need reduce unnecessary actions.
////
//int* maxPoints(int** grid, int gridSize, int* gridColSize, int* queries, int queriesSize, int* returnSize) {
//  int         *Queue;
//  int         QueueSize;
//  int         Index;
//  int         Left;
//  int         Right;
//  char       *Record;
//  int         *Result;
//  int         Action;
//  int         Row;
//  int         Col;
//  int         CurrentRow;
//  int         CurrentCol;
//  COORDINATE  Changes[4] = {{0, 1}, {0, -1},{1, 0}, {-1, 0}};
//  MAP         *MapData;
//
//
//  QueueSize = gridSize * gridColSize[0];
//  Queue   = malloc (QueueSize * sizeof (int));
//  Record  = malloc (QueueSize * sizeof (char));
//  memset (Record, 0, QueueSize);
//  Result  = malloc (queriesSize * sizeof (int));
//  MapData = malloc (queriesSize * sizeof (MAP));
//
//  for (Index = 0; Index < queriesSize; Index++) {
//    MapData[Index].Index = Index;
//    MapData[Index].Value = queries[Index];
//  }
//
//  qsort (MapData, queriesSize, sizeof(MAP), cmp);
//
//  Right = 1;
//  Queue[0] = 0;
//  Record[0] = 1;
//  for (Index = 0; Index < queriesSize; Index++) {
//    if (MapData[Index].Value <= grid[0][0]) {
//      Result[MapData[Index].Index] = 0;
//      continue;
//    }
//    Left  = 0;
//    while (Right > Left) {
//      Row = Queue[Left] >> 16;
//      Col = Queue[Left] & 0xFFFF;
//      Left++;
//      for (Action = 0; Action < 4; Action++) {
//        CurrentRow = Row + Changes[Action].Row;
//        CurrentCol = Col + Changes[Action].Col;
//        if ((CurrentRow >= 0 && CurrentRow < gridSize) &&
//            (CurrentCol >= 0 && CurrentCol < gridColSize[0]) &&
//            Record[CurrentRow * gridColSize[0] + CurrentCol] == 0 &&
//            MapData[Index].Value > grid[CurrentRow][CurrentCol]) {
//          Queue[Right++] = (CurrentRow << 16) + CurrentCol;
//          Record[CurrentRow * gridColSize[0] + CurrentCol] = 1;
//        }
//      }
//    }
//    Result[MapData[Index].Index] = Right;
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

typedef struct {
  int       Row;
  int       Col;
  int       Value;
} NODE;

typedef struct {
  NODE  *Heap;
  int   Size;
  int   Capacity;
} HEAP;


int cmp(const void *a, const void *b)
{
 return ((MAP *)a)->Value - ((MAP *)b)->Value;
}


void AddHeap (HEAP    *Heap, NODE *Node) {
   int Child;
   int Parent;

   if (Heap->Size == 0) {
      memcpy (&Heap->Heap[0], Node, sizeof (NODE));
      Heap->Size++;
     return;
   }
   //
   // Add Min heap
   //
   Child = Heap->Size;
   while (true) {
     Parent = (Child - 1) / 2;
     if (Node->Value < Heap->Heap[Parent].Value) {
       memcpy (&Heap->Heap[Child], &Heap->Heap[Parent], sizeof (NODE));
       if (Child == 0) {
         break;
       }
     } else {
       break;
     }
     Child = Parent;
   }
   memcpy (&Heap->Heap[Child], Node, sizeof (NODE));
   Heap->Size++;
}

void DeleteHeap (HEAP    *Heap) {
  int  Child;
  int  Parent;
  NODE Node;

  if (Heap->Size == 1) {
    Heap->Size = 0;
    return;
  }
  //
  // Move last item to first item and minus size 1 to remove first item first.
  //
  memcpy (&Heap->Heap[0], &Heap->Heap[Heap->Size - 1], sizeof (NODE));
  Heap->Size--;
  //
  // Handle Min heap case:
  // Move parenet to child if parent is larger than child.
  // Need do this again and again. Until the first item is smaller
  // than both of 2 children.
  //
  Parent = 0;
  while (true) {
    Child = Parent * 2 + 1;
    if (Child < Heap->Size) {
      if (Child + 1 < Heap->Size) {
        if (Heap->Heap[Child + 1].Value <  Heap->Heap[Child].Value) {
          Child++;
        }
      }
      if (Heap->Heap[Child].Value < Heap->Heap[Parent].Value) {
        memcpy (&Node,               &Heap->Heap[Child],  sizeof (NODE));
        memcpy (&Heap->Heap[Child],  &Heap->Heap[Parent], sizeof (NODE));
        memcpy (&Heap->Heap[Parent], &Node,               sizeof (NODE));
      } else {
        break;
      }
    } else {
      break;
    }
    Parent = Child;
  }
}


void HeapCreate (HEAP  *Heap, int Capacity) {
  Heap->Capacity = Capacity;
  Heap->Size = 0;
  Heap->Heap = malloc (Capacity * sizeof (NODE));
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
// TLE - need improve priority queue algorithm
//
int* maxPoints(int** grid, int gridSize, int* gridColSize, int* queries, int queriesSize, int* returnSize) {
  int         Index;
  char       **Record;
  int         *Result;
  int         Action;
  int         CurrentRow;
  int         CurrentCol;
  COORDINATE  Changes[4] = {{0, 1}, {0, -1},{1, 0}, {-1, 0}};
  MAP         *MapData;
  NODE        *Node;
  NODE        CurrentNode;
  int         Cnt;
  HEAP        Heap;

  //
  // Initialize resources
  //
  Record  = malloc (gridSize * sizeof (char *));
  for (Index = 0; Index < gridSize; Index++) {
    Record[Index]  = calloc (gridColSize[0], sizeof (char));
  }
  Result  = malloc (queriesSize * sizeof (int));
  MapData = malloc (queriesSize * sizeof (MAP));
  for (Index = 0; Index < queriesSize; Index++) {
    MapData[Index].Index = Index;
    MapData[Index].Value = queries[Index];
  }
  //
  // Sort query from low to high to record the index.
  //
  qsort (MapData, queriesSize, sizeof(MAP), cmp);

  //
  // 1. create min heap to store the node to this min heap.
  // 2. push the left-upper node to heap and set Record[0][0] to 1.
  // 3. If head data is smaller than query value, Count++, copy the data from head data to Node.
  //    remove this head data from heap. expand the Node data (up, down, left, right) and put data to
  //    heap if Record[Row][High] != 0.
  //
  HeapCreate (&Heap, gridSize * gridColSize[0]);
  Node = malloc (sizeof (NODE));
  Node->Row = 0;
  Node->Col = 0;
  Node->Value = grid[0][0];
  AddHeap (&Heap, Node);
  Record[0][0] = 1;
  Cnt = 0;
  for (Index = 0; Index < queriesSize; Index++) {
    while (Heap.Size != 0 && Heap.Heap[0].Value < MapData[Index].Value){
      Cnt++;
      memcpy (&CurrentNode, &Heap.Heap[0], sizeof (NODE));
      DeleteHeap (&Heap);
      for (Action = 0; Action < 4; Action++) {
        CurrentRow = CurrentNode.Row + Changes[Action].Row;
        CurrentCol = CurrentNode.Col + Changes[Action].Col;
        if ((CurrentRow >= 0 && CurrentRow < gridSize) &&
            (CurrentCol >= 0 && CurrentCol < gridColSize[0]) &&
             Record[CurrentRow][CurrentCol] == 0) {
          Node = malloc (sizeof (NODE));
          Node->Row = CurrentRow;
          Node->Col = CurrentCol;
          Node->Value = grid[CurrentRow][CurrentCol];
          AddHeap (&Heap, Node);
          Record[CurrentRow][CurrentCol] = 1;
        }
      }
    }
    Result[MapData[Index].Index] = Cnt;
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