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
     Heap->Heap[0] = *Node;
//     memcpy (&Heap->Heap[0], Node, sizeof (NODE));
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
       Heap->Heap[Child] = Heap->Heap[Parent];
//       memcpy (&Heap->Heap[Child], &Heap->Heap[Parent], sizeof (NODE));
       if (Child == 0) {
         break;
       }
     } else {
       break;
     }
     Child = Parent;
   }
   Heap->Heap[Child] = *Node;
//   memcpy (&Heap->Heap[Child], Node, sizeof (NODE));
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
//  memcpy (&Heap->Heap[0], &Heap->Heap[Heap->Size - 1], sizeof (NODE));
  Heap->Heap[0] = Heap->Heap[Heap->Size - 1];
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
        Node               = Heap->Heap[Child];
        Heap->Heap[Child]  = Heap->Heap[Parent];
        Heap->Heap[Parent] = Node;
//        memcpy (&Node,               &Heap->Heap[Child],  sizeof (NODE));
//        memcpy (&Heap->Heap[Child],  &Heap->Heap[Parent], sizeof (NODE));
//        memcpy (&Heap->Heap[Parent], &Node,               sizeof (NODE));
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
// Given an m x n integer matrix heightMap representing the height of each unit cell in a 2D
// elevation map, return the volume of water it can trap after raining.
//
// Constraints:
//
// m == heightMap.length
// n == heightMap[i].length
// 1 <= m, n <= 200
// 0 <= heightMap[i][j] <= 2 * 10^4
//
// Runtime  19    ms  Beats  25.00%
// Memory   11.45 MB  Beats  93.75%

int trapRainWater(int** heightMap, int heightMapSize, int* heightMapColSize) {
  HEAP      Heap;
  NODE      Node;
  int       Level;
  int       High;
  int       Direct[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
  int       X;
  int       Y;
  int       NewX;
  int       NewY;
  int       Res;
  int       Row;
  int       Col;

  Row = heightMapSize;
  Col = heightMapColSize[0];
  if (Row < 3 || Col < 3) {
    return 0;
  }

  HeapCreate (&Heap, Row * Col);

  for (int i = 0; i < Col; i++) {
     CreateNode (0, i, heightMap[0][i], &Node);
     AddHeap (&Heap, &Node);
     heightMap[0][i] = -1;
     CreateNode (Row - 1, i, heightMap[Row - 1][i], &Node);
     AddHeap (&Heap, &Node);
     heightMap[Row - 1][i] = -1;
  }
  for (int i = 1; i < Row - 1; i++) {
     CreateNode (i, 0, heightMap[i][0], &Node);
     AddHeap (&Heap, &Node);
     heightMap[i][0] = -1;
     CreateNode (i, Col - 1, heightMap[i][Col - 1], &Node);
     AddHeap (&Heap, &Node);
     heightMap[i][Col - 1] = -1;
  }
  Level = 0;
  Res   = 0;
  while (Heap.Size != 0) {
    X    = Heap.Heap[0].Row;
    Y    = Heap.Heap[0].Col;
    High = Heap.Heap[0].Value;
//    printf ("X=%d, Y=%d, High=%d\n", X, Y, High);
    Level = MAX (Level, High);
    DeleteHeap (&Heap);
    for (int i = 0; i < 4; i++) {
      NewX = X + Direct[i][0];
      NewY = Y + Direct[i][1];
      if (NewX < 0 || NewX >= Row || NewY < 0 || NewY >= Col ||
          heightMap[NewX][NewY] ==  -1) {
        continue;
      }
//      printf ("X=%d, Y=%d, NewX=%d, NewY=%d\n", X, Y, NewX, NewY);
      CreateNode (NewX, NewY, heightMap[NewX][NewY], &Node);
      AddHeap (&Heap, &Node);
      if (Level > heightMap[NewX][NewY]) {
//        printf ("Enter Res++\n");
        Res += Level - heightMap[NewX][NewY];
      }
      heightMap[NewX][NewY] = -1;
    }

  }

  return Res;
}


int
main (
  void
  )
{
  int    Result;
  int    nums1[3][6] = {{1,4,3,1,3,2}, {3,2,1,3,2,4}, {2,3,3,2,3,1}};
  int    nums2[5][5] = {{3,3,3,3,3}, {3,2,2,2,3}, {3,2,1,2,3}, {3,2,2,2,3}, {3,3,3,3,3}};
  int    **nums;
  int    Row;
  int    Col;
  //
  // Example 1:
  //
  //
  // Input: heightMap = [[1,4,3,1,3,2],[3,2,1,3,2,4],[2,3,3,2,3,1]]
  // Output: 4
  // Explanation: After the rain, water is trapped between the blocks.
  // We have two small ponds 1 and 3 units trapped.
  // The total volume of water trapped is 4.
  // Example 2:
  //
  //
  // Input: heightMap = [[3,3,3,3,3],[3,2,2,2,3],[3,2,1,2,3],[3,2,2,2,3],[3,3,3,3,3]]
  // Output: 10
  //
  printf ("\n\n");

  Row = 3;
  Col = 6;
  nums = malloc (Row * sizeof (int *));
  for (int i = 0; i < Row; i++) {
    nums[i] = malloc (Col * sizeof (int));
    memcpy (nums[i], nums1[i], Col * sizeof (int));
  }

  Result = trapRainWater (nums, Row, &Col);
  if (Result == 4) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but it is %d\n", 4, Result);
  }

  Row = 5;
  Col = 5;
  nums = malloc (Row * sizeof (int *));
  for (int i = 0; i < Row; i++) {
    nums[i] = malloc (Col * sizeof (int));
    memcpy (nums[i], nums2[i], Col * sizeof (int));
  }

  Result = trapRainWater (nums, Row, &Col);
  if (Result == 10) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but it is %d\n", 10, Result);
  }


  return 0;
}