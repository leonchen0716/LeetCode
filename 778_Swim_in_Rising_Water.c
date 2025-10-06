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

PrintTwoDimensionalBool (bool ** matrix, int matrixSize, int matrixColSize) {

  int Row;
  int Col;

  printf ("\n");
  for (Row = 0; Row < matrixSize; Row++) {
    for (Col = 0; Col < matrixColSize; Col++) {
       printf ("  %3d", matrix [Row][Col] ? 1 : 0);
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
#if 0
bool Dfs (int **h, bool **R, int Row, int Col, int x, int y, int Val) {
  int D[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
  int NewX;
  int NewY;

  if (x == 0 && y == 0) {
    return true;
  }
  R[x][y] = true;
  for (int i = 0; i < 4; i++) {
    NewX = x + D[i][0];
    NewY = y + D[i][1];
    if (NewX < 0 || NewX >= Row || NewY < 0 || NewY >= Col ||
        R[NewX][NewY] || Val < h[NewX][NewY]) {
      continue;
    }
    if (Dfs (h, R, Row, Col, NewX, NewY, Val)) {
      return true;
    }
  }
  return false;
}

bool Valid (int **h, int Row, int Col, int Val) {
  bool Reachable;
  bool **Record

  if (h[0][0] > Val || h[Row - 1][Col - 1] > Val) {
    return false;
  }
  Record   = malloc (Row * sizeof (bool *));
  for (int i = 0; i < Row; i++) {
    Record[i]  = calloc (Col, sizeof (bool));
  }
  Reachable = Dfs (h, Record, Row, Col, Row - 1, Col - 1, Val);

  for (int i = 0; i < Row; i++) {
    free (Record[i]);
  }
  free (Record);
  return Reachable;
}

//
// You are given an n x n integer matrix grid where each value grid[i][j] represents the elevation
// at that point (i, j).
//
// It starts raining, and water gradually rises over time. At time t, the water level is t, meaning any cell with
// elevation less than equal to t is submerged or reachable.
//
// You can swim from a square to another 4-directionally adjacent square if and only if the elevation of both squares
// individually are at most t. You can swim infinite distances in zero time. Of course, you must stay within the
// boundaries of the grid during your swim.
//
// Return the minimum time until you can reach the bottom right square (n - 1, n - 1) if you start at the top left square (0, 0).
//
// Runtime  11    ms  Beats  30.00%
// Memory   10.98 MB  Beats  10.00%
//
int swimInWater(int** grid, int gridSize, int* gridColSize) {
  int   Col;
  int   Row;
  int   Left;
  int   Right;
  int   Mid;

  //
  // Using binary search + DFS to resolve this problem.
  // Before doing DFS, make sure both start point and end point are valid to improve performance.
  //
  Row = gridSize;
  Col = gridColSize[0];

  Left = 0;
  Right = Row * Col - 1;
  while (Left <= Right) {
    Mid = (Left + Right) / 2;
    if (Valid (grid, Col, Row, Mid)) {
      Right = Mid - 1;
    } else {
      Left  = Mid + 1;
    }
  }

  return Left;
}

#endif


#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))
#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))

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

void AddHeap (HEAP    *Heap, NODE *Node) {
   int   Child;
   int   Parent;
   NODE  *TempNode;

   if (Heap->Size == 0) {
     memcpy (&Heap->Heap[0], Node, sizeof (NODE));
     Heap->Size++;
     return;
   }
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

void CreateNode (int Row, int Col, int Val, NODE *Node) {

  Node->Row = Row;
  Node->Col = Col;
  Node->Value = Val;
}


//
// You are given an n x n integer matrix grid where each value grid[i][j] represents the elevation
// at that point (i, j).
//
// It starts raining, and water gradually rises over time. At time t, the water level is t, meaning any cell with
// elevation less than equal to t is submerged or reachable.
//
// You can swim from a square to another 4-directionally adjacent square if and only if the elevation of both squares
// individually are at most t. You can swim infinite distances in zero time. Of course, you must stay within the
// boundaries of the grid during your swim.
//
// Return the minimum time until you can reach the bottom right square (n - 1, n - 1) if you start at the top left square (0, 0).
//
// Runtime  1     ms  Beats  100.00%
// Memory   10.24 MB  Beats  20.00%
//
int swimInWater(int** grid, int gridSize, int* gridColSize) {
  int   Col;
  int   Row;
  int   Ans;
  HEAP  Heap;
  NODE  Node;
  int   x;
  int   y;
  int   Value;
  bool  **Record;
  int   D[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
  int   NewX;
  int   NewY;

  Row = gridSize;
  Col = gridColSize[0];
  Record   = malloc (Row * sizeof (bool *));
  for (int i = 0; i < Row; i++) {
    Record[i]  = calloc (Col, sizeof (bool));
  }

  Ans = 0;
  Ans = MAX (Ans, grid[0][0]);
  HeapCreate (&Heap, Col * Row);
  CreateNode (0, 0, grid[0][0], &Node);
  AddHeap (&Heap, &Node);
  Record[0][0] = true;

  while (true) {
    x     = Heap.Heap[0].Row;
    y     = Heap.Heap[0].Col;
    Value = Heap.Heap[0].Value;
    Ans   = MAX (Value, Ans);
    if (Heap.Heap[0].Row == Row - 1 && Heap.Heap[0].Col == Col - 1) {
      break;
    }
    DeleteHeap (&Heap);
    for (int i = 0; i < 4; i++) {
      NewX = x + D[i][0];
      NewY = y + D[i][1];
      if (NewX < 0 || NewX >= Row || NewY < 0 || NewY >= Col ||
          Record[NewX][NewY]) {
        continue;
      }
      CreateNode (NewX, NewY, grid[NewX][NewY], &Node);
      AddHeap (&Heap, &Node);
      Record[NewX][NewY] = true;
    }

  }
  for (int i = 0; i < Row; i++) {
    free (Record[i]);
  }
  free (Record);
  return Ans;
}


int
main (
  void
  )
{
  int    nums1[2][2] = {{0, 2}, {1, 3}};
  int    nums2[5][5] = {{0,1,2,3,4}, {24,23,22,21,5}, {12,13,14,15,16}, {11,17,18,19,20}, {10,9,8,7,6}};
  int    **nums;
  int    Row;
  int    Col;
  int    Res;


  //
  // Example 1:
  //
  //
  // Input: grid = [[0,2],[1,3]]
  // Output: 3
  // Explanation:
  // At time 0, you are in grid location (0, 0).
  // You cannot go anywhere else because 4-directionally adjacent neighbors have a higher elevation than t = 0.
  // You cannot reach point (1, 1) until time 3.
  // When the depth of water is 3, we can swim anywhere inside the grid.
  // Example 2:
  //
  //
  // Input: grid = [[0,1,2,3,4],[24,23,22,21,5],[12,13,14,15,16],[11,17,18,19,20],[10,9,8,7,6]]
  // Output: 16
  // Explanation: The final route is shown.
  // We need to wait until time 16 so that (0, 0) and (4, 4) are connected.
  //
  printf ("\n\n");

  Row = 2;
  Col = 2;
  nums = malloc (Row * sizeof (int *));
  for (int i = 0; i < Row; i++) {
    nums[i] = malloc (Col * sizeof (int));
    memcpy (nums[i], nums1[i], Col * sizeof (int));
  }


  Res = swimInWater (nums, Row, &Col);

  if (Res == 3) {
    printf ("The test reuslt is passed and the result is %d\n", Res);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 3, Res);
  }

  Row = 5;
  Col = 5;
  nums = malloc (Row * sizeof (int *));
  for (int i = 0; i < Row; i++) {
    nums[i] = malloc (Col * sizeof (int));
    memcpy (nums[i], nums2[i], Col * sizeof (int));
  }


  Res = swimInWater (nums, Row, &Col);

  if (Res == 16) {
    printf ("The test reuslt is passed and the result is %d\n", Res);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 16, Res);
  }

  return 0;
}