#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %d", matrix[Row]);
  }
  printf ("\n");
}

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
#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))

typedef struct {
  int Start;
  int End;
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
   //
   // Add Min heap
   //
   Child = Heap->Size;
   while (true) {
     Parent = (Child - 1) / 2;
     if (Node->End < Heap->Heap[Parent].End) {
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
        if (Heap->Heap[Child + 1].End <  Heap->Heap[Child].End) {
          Child++;
        }
      }
      if (Heap->Heap[Child].End < Heap->Heap[Parent].End) {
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
// Quick sort for dobule pointer example
//
int cmp2(const void *a, const void *b)
{
 int *A = *(int **)a;
 int *B = *(int **)b;

 if (A[0] != B[0]) {
   return A[0] - B[0];
 }
 return B[1] - A[1];
}

//
//
// You are given an array of events where events[i] = [startDayi, endDayi]. Every event i starts at
// startDayi and ends at endDayi.
//
// You can attend an event i at any day d where startTimei <= d <= endTimei. You can only attend one
// event at any time d.
//
// Return the maximum number of events you can attend.
//
// Constraints:
//
// 1 <= events.length <= 10^5
// events[i].length == 2
// 1 <= startDayi <= endDayi <= 10^5
//
// Runtime  87    ms   Beats   9.09%
// Memory   40.59 MB   Beats   9.09%
//
int maxEvents(int** events, int eventsSize, int* eventsColSize) {
  int  Cnt;
  int  Day;
  HEAP Heap;
  int  Index;
  NODE *Node;


  Cnt = 0;
  qsort(events, eventsSize, sizeof(int *), cmp2);

  HeapCreate (&Heap, eventsSize);
  Day = events[0][0];
  Node = malloc (sizeof (NODE));
  Node->Start = events[0][0];
  Node->End   = events[0][1];
  AddHeap (&Heap, Node);
  Index = 1;
  Cnt = 0;
  while (Heap.Size != 0 || Index < eventsSize) {
    while (Index < eventsSize && events[Index][0] == Day) {
      Node = malloc (sizeof (NODE));
      Node->Start = events[Index][0];
      Node->End   = events[Index][1];
      Index++;
      AddHeap (&Heap, Node);
    }
    while (Heap.Size != 0 && Day > Heap.Heap[0].End) {
      DeleteHeap (&Heap);
    }
    if (Heap.Size != 0) {
      DeleteHeap (&Heap);
      Cnt++;
      Day++;
    }
    if (Heap.Size == 0 && Index < eventsSize) {
      Day = events[Index][0];
      Node = malloc (sizeof (NODE));
      Node->Start = events[Index][0];
      Node->End   = events[Index][1];
      AddHeap (&Heap, Node);
      Index++;
    }
  }

  return Cnt;
}
#endif



typedef struct {
  int  *Heap;
  int   Size;
  int   Capacity;
} HEAP;


void AddHeap (HEAP    *Heap, int End) {
   int   Child;
   int   Parent;

   if (Heap->Size == 0) {
     Heap->Heap[0] = End;
     Heap->Size++;
     return;
   }
   //
   // Add Min heap
   //
   Child = Heap->Size;
   while (true) {
     Parent = (Child - 1) / 2;
     if (End < Heap->Heap[Parent]) {
       Heap->Heap[Child] = Heap->Heap[Parent];
       if (Child == 0) {
         break;
       }
     } else {
       break;
     }
     Child = Parent;
   }
   Heap->Heap[Child] = End;
   Heap->Size++;
}

void DeleteHeap (HEAP    *Heap) {
  int  Child;
  int  Parent;
  int  Temp;

  if (Heap->Size == 1) {
    Heap->Size = 0;
    return;
  }
  //
  // Move last item to first item and minus size 1 to remove first item first.
  //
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
        if (Heap->Heap[Child + 1] <  Heap->Heap[Child]) {
          Child++;
        }
      }
      if (Heap->Heap[Child] < Heap->Heap[Parent]) {
        Temp               = Heap->Heap[Child];
        Heap->Heap[Child]  = Heap->Heap[Parent];
        Heap->Heap[Parent] = Temp;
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
  Heap->Heap = malloc (Capacity * sizeof (int));
}

//
// Quick sort for dobule pointer example
//
int cmp2(const void *a, const void *b)
{
 int *A = *(int **)a;
 int *B = *(int **)b;

 return A[0] - B[0];
}

//
//
// You are given an array of events where events[i] = [startDayi, endDayi]. Every event i starts at
// startDayi and ends at endDayi.
//
// You can attend an event i at any day d where startTimei <= d <= endTimei. You can only attend one
// event at any time d.
//
// Return the maximum number of events you can attend.
//
// Constraints:
//
// 1 <= events.length <= 10^5
// events[i].length == 2
// 1 <= startDayi <= endDayi <= 10^5
//
// Runtime  43    ms   Beats  63.64%
// Memory   31.24 MB   Beats  63.64%
//
//
int maxEvents(int** events, int eventsSize, int* eventsColSize) {
  int  Cnt;
  int  Day;
  HEAP Heap;
  int  Index;

  //
  // 1. Enhance sort to only sort by start need sort by start first and then end.
  // 2. Only need store End needn't store Start.
  //

  qsort(events, eventsSize, sizeof(int *), cmp2);

  HeapCreate (&Heap, eventsSize);
  Day = events[0][0];
  AddHeap (&Heap, events[0][1]);
  Index = 0;
  Cnt = 0;
  while (Heap.Size != 0 || Index < eventsSize) {
    //
    // put all of the end day which condition is "start day == Day" min heap.
    //
    while (Index < eventsSize && events[Index][0] == Day) {
      AddHeap (&Heap, events[Index++][1]);
    }
    //
    // If end day in min heap is smaller than Day. Pup up them because these
    // days become invalid.
    //
    while (Heap.Size != 0 && Day > Heap.Heap[0]) {
      DeleteHeap (&Heap);
    }
    //
    // if still event in heap, remove one of it and add Count to indicate we add one event.
    //
    if (Heap.Size != 0) {
      DeleteHeap (&Heap);
      Cnt++;
      Day++;
    }
    //
    // In there is no any event in min heap, add one event to heap and update Day.
    //
    if (Heap.Size == 0 && Index < eventsSize) {
      Day = events[Index][0];
      AddHeap (&Heap, events[Index++][1]);
    }
  }

  return Cnt;
}

int
main (
  void
  )
{
  int Num1[3][2] = {{1,2},{2,3},{3,4}};
  int Num2[4][2] = {{1,2},{2,3},{3,4},{1,2}};
  int Result;
  int **Buffer;
  int Index;
  int Size;
  int ColSize;

  //
  //
  //  Example 1:
  //
  //
  //  Input: events = {[1,2],[2,3],[3,4]]
  //  Output: 3
  //  Explanation: You can attend all the three events.
  //  One way to attend them all is as shown.
  //  Attend the first event on day 1.
  //  Attend the second event on day 2.
  //  Attend the third event on day 3.
  //  Example 2:
  //
  //  Input: events= [[1,2],[2,3],[3,4],[1,2]]
  //  Output: 4
  //

  Buffer = malloc (3 * sizeof (int *));
  for (Index = 0; Index < 3; Index++) {
    Buffer[Index] = malloc (2 * sizeof (int));
    memcpy (Buffer[Index], Num1[Index], sizeof (int) * 2);
  }
  Size    = 3;
  ColSize = 2;
  Result = maxEvents (Buffer, Size, &ColSize);
  if (Result == 3) {
    printf ("The test result is passed and the value is %d\n",  Result);
  } else {
    printf ("The test result is failed. The expected value is %d but the value is %d\n", 3, Result);
  }

  Buffer = malloc (4 * sizeof (int *));
  for (Index = 0; Index < 4; Index++) {
    Buffer[Index] = malloc (2 * sizeof (int));
    memcpy (Buffer[Index], Num2[Index], sizeof (int) * 2);
  }
  Size    = 4;
  ColSize = 2;
  Result = maxEvents (Buffer, Size, &ColSize);
  if (Result == 4) {
    printf ("The test result is passed and the value is %d\n",  Result);
  } else {
    printf ("The test result is failed. The expected value is %d but the value is %d\n", 4, Result);
  }


  return 0;
}