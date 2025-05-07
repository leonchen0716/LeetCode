#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))

typedef struct {
  int  Row;
  int  Col;
} COORDINATE;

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
   if (Heap->Size == Heap->Capacity) {
     Heap->Capacity *= 2;
     Heap->Heap = realloc (Heap->Heap, Heap->Capacity * sizeof(NODE));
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
// There is a dungeon with n x m rooms arranged as a grid.
//
// You are given a 2D array moveTime of size n x m, where moveTime[i][j] represents the minimum time
// in seconds when you can start moving to that room. You start from the room (0, 0) at time t = 0 and
// can move to an adjacent room. Moving between adjacent rooms takes exactly one second.
//
// Return the minimum time to reach the room (n - 1, m - 1).
//
// Two rooms are adjacent if they share a common wall, either horizontally or vertically.
//
// Constraints:
//
// 2 <= n == moveTime.length <= 50
// 2 <= m == moveTime[i].length <= 50
// 0 <= moveTime[i][j] <= 10^9
//
//
int minTimeToReach(int** moveTime, int moveTimeSize, int* moveTimeColSize) {
  int         **Result;
  int          Row;
  int          Col;
  int          Index;
  HEAP         Heap;
  NODE         Node = {0};
  int          X;
  int          Y;
  int          NewX;
  int          NewY;
  int          CurrentTime;
  int          NewTime;
  COORDINATE   Help[4] = {{1,0}, {-1,0}, {0,1}, {0,-1}};
  //
  // Although this problem is marked as medium, I think it should be hard.
  // After a quick glance, I think we can use DP to resolve this problem. But this problem
  // can move four direction not only right and down so it doesn't work.
  // Rethink again, we can use min heap to do this But how to handle the case if the spend second
  // decreases. Doing any sort will cause performance impact.
  // Check the solution from https://leetcode.com/problems/find-minimum-time-to-reach-last-room-i/solutions/6000225/easy-clear-solution-java-c-python3/?envType=daily-question&envId=2025-05-07
  // Finally, I realize we needn't sort it. if the spend seconds decreases, just add it to mini heap directly. We needn't check all of
  // the min heap and can return the result directly if we arrive destination.
  //
  Result = malloc (moveTimeSize * sizeof(int *));
  for (Row = 0; Row < moveTimeSize; Row++) {
   Result[Row] = malloc (moveTimeColSize[0] * sizeof(int));
   for (Col = 0; Col < moveTimeColSize[0]; Col++) {
     Result[Row][Col] = INT_MAX;
   }
  }

  HeapCreate (&Heap, moveTimeSize * moveTimeColSize[0]);
  Result[0][0] = 0;
  AddHeap (&Heap, &Node);

  while (Heap.Size > 0) {
    memcpy (&Node, &Heap.Heap[0], sizeof(NODE));
    DeleteHeap (&Heap);
    if (Node.Row == moveTimeSize - 1 && Node.Col == moveTimeColSize[0] - 1) {
      break;
    }
    X           = Node.Row;
    Y           = Node.Col;
    CurrentTime = Node.Value;
    for (Index = 0; Index < 4; Index++) {
      NewX = X + Help[Index].Row;
      NewY = Y + Help[Index].Col;
      if (NewX < 0 || NewX >= moveTimeSize ||
          NewY < 0 || NewY >= moveTimeColSize[0]) {
        continue;
      }
      NewTime = MAX (moveTime[NewX][NewY], CurrentTime) + 1;
      if (Result[NewX][NewY] > NewTime) {
        Result[NewX][NewY] = NewTime;
        Node.Row           = NewX;
        Node.Col           = NewY;
        Node.Value         = NewTime;
        AddHeap (&Heap, &Node);
      }
    }
  }

  return Result[moveTimeSize - 1][moveTimeColSize[0] - 1];
}

int
main (
  void
  )
{
  int Logs1[2][2] = {{0,4},{4,4}};
  int Logs2[2][3] = {{0,0,0},{0,0,0}};
  int Logs3[2][2] = {{0,1},{1,2}};
  int Logs4[2][6] = {{94,79,62,27,69,84},{6,32,11,82,42,30}};

  int **Logs;;
  int Result;
  int ColSize;
  int Index;
  //
  // Example 1:
  //
  // Input: moveTime = [[0,4],[4,4]]
  //
  // Output: 6
  //
  // Explanation:
  //
  // The minimum time required is 6 seconds.
  //
  // At time t == 4, move from room (0, 0) to room (1, 0) in one second.
  // At time t == 5, move from room (1, 0) to room (1, 1) in one second.
  // Example 2:
  //
  // Input: moveTime = [[0,0,0],[0,0,0]]
  //
  // Output: 3
  //
  // Explanation:
  //
  // The minimum time required is 3 seconds.
  //
  // At time t == 0, move from room (0, 0) to room (1, 0) in one second.
  // At time t == 1, move from room (1, 0) to room (1, 1) in one second.
  // At time t == 2, move from room (1, 1) to room (1, 2) in one second.
  // Example 3:
  //
  // Input: moveTime = [[0,1],[1,2]]
  //
  // Output: 3
  //
  printf ("\n\n");

  Logs = malloc (2 * sizeof (int *));
  for (Index = 0; Index < 2; Index++) {
    Logs[Index] = malloc (2 * sizeof (int));
    memcpy (Logs[Index], Logs1[Index], sizeof (int) * 2);
  }
  ColSize = 2;
  Result = minTimeToReach (Logs, 2, &ColSize);
  if (Result == 6) {
    printf ("The minTimeToReach is 6 and result is passed.\n");
  } else {
    printf ("The minTimeToReach expected value is 6 but the result is %d so it is failed.\n", Result);
  }

  Logs = malloc (2 * sizeof (int *));
  for (Index = 0; Index < 2; Index++) {
    Logs[Index] = malloc (3 * sizeof (int));
    memcpy (Logs[Index], Logs2[Index], sizeof (int) * 3);
  }
  ColSize = 3;
  Result = minTimeToReach (Logs, 2, &ColSize);
  if (Result == 3) {
    printf ("The minTimeToReach is 3 and result is passed.\n");
  } else {
    printf ("The minTimeToReach expected value is 3 but the result is %d so it is failed.\n", Result);
  }

  Logs = malloc (2 * sizeof (int *));
  for (Index = 0; Index < 2; Index++) {
    Logs[Index] = malloc (2 * sizeof (int));
    memcpy (Logs[Index], Logs3[Index], sizeof (int) * 2);
  }
  ColSize = 2;
  Result = minTimeToReach (Logs, 2, &ColSize);
  if (Result == 3) {
    printf ("The minTimeToReach is 3 and result is passed.\n");
  } else {
    printf ("The minTimeToReach expected value is 3 but the result is %d so it is failed.\n", Result);
  }

  Logs = malloc (2 * sizeof (int *));
  for (Index = 0; Index < 2; Index++) {
    Logs[Index] = malloc (6* sizeof (int));
    memcpy (Logs[Index], Logs4[Index], sizeof (int) * 6);
  }
  ColSize = 6;
  Result = minTimeToReach (Logs, 2, &ColSize);
  if (Result == 72) {
    printf ("The minTimeToReach is 72 and result is passed.\n");
  } else {
    printf ("The minTimeToReach expected value is 72 but the result is %d so it is failed.\n", Result);
  }


}