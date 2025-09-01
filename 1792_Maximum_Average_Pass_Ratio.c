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

typedef struct {
  int  Numerator;
  int  Denominator;
} ITEM;

typedef struct {
  ITEM   *Heap;
  int    Size;
  int    Capacity;
} HEAP;


double GetProfit (ITEM *Item) {
  return (double)(Item->Numerator + 1) / (double)(Item->Denominator + 1) - (double)Item->Numerator / (double)Item->Denominator;
}

void IntMaxAddHeap (HEAP    *Heap, int Numerator, int Denominator) {
   int   Child;
   int   Parent;
   ITEM  Item;

   Item.Numerator   = Numerator;
   Item.Denominator = Denominator;
   if (Heap->Size == 0) {
     Heap->Heap[0] = Item;
     Heap->Size++;
     return;
   }
   //
   // Add Min heap
   //
   Child = Heap->Size;
   while (true) {
     Parent = (Child - 1) / 2;
     if (GetProfit (&Item) > GetProfit (&Heap->Heap[Parent]))  {
       Heap->Heap[Child] = Heap->Heap[Parent];
       if (Child == 0) {
         break;
       }
     } else {
       break;
     }
     Child = Parent;
   }
   Heap->Heap[Child]   = Item;
   Heap->Size++;

}

void IntMaxDeleteHeap (HEAP    *Heap) {
  int  Child;
  int  Parent;
  ITEM  Temp;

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
        if (GetProfit (&Heap->Heap[Child + 1]) > GetProfit (&Heap->Heap[Child])) {
          Child++;
        }
      }
      if (GetProfit (&Heap->Heap[Child]) > GetProfit (&Heap->Heap[Parent])) {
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

void IntHeapCreate (HEAP  *Heap, int Capacity) {
  Heap->Capacity = Capacity;
  Heap->Size = 0;
  Heap->Heap = malloc (Capacity * sizeof (ITEM));
}

//
// There is a school that has classes of students and each class will be having a final exam. You are given a 2D integer array
// classes, where classes[i] = [passi, totali]. You know beforehand that in the ith class, there are totali total students,
// but only passi number of students will pass the exam.
//
// You are also given an integer extraStudents. There are another extraStudents brilliant students that are guaranteed to pass
// the exam of any class they are assigned to. You want to assign each of the extraStudents students to a class in a way that
// maximizes the average pass ratio across all the classes.
//
// The pass ratio of a class is equal to the number of students of the class that will pass the exam divided by the total number
// of students of the class. The average pass ratio is the sum of pass ratios of all the classes divided by the number of the classes.
//
// Return the maximum possible average pass ratio after assigning the extraStudents students. Answers within 10^-5 of the actual
// answer will be accepted.
//
// Constraints:
//
// 1 <= classes.length <= 10^5
// classes[i].length == 2
// 1 <= passi <= totali <= 10^5
// 1 <= extraStudents <= 10^5
//
double maxAverageRatio(int** classes, int classesSize, int* classesColSize, int extraStudents) {
  HEAP      Heap;
  ITEM      Cur;
  double    Result;

  //
  // Add data to max heap.
  // skip the all passed cases. if all of the cases are passed, reutrn 1 directly.
  //
  //
  // Step 1. add not all passed case to heap. if all of the cases are 100% passed return 1 directly.
  //
  IntHeapCreate (&Heap, classesSize);
  for (int i = 0; i < classesSize; i++) {
    if (classes[i][0] != classes[i][1]) {
      IntMaxAddHeap (&Heap, classes[i][0], classes[i][1]);
    }
  }
  if (Heap.Size == 0) {
    return 1;
  }
  //
  // Step 2. Add brilliant student to the class which can get maximum profit every loop.
  //
  for (int i = 0; i < extraStudents; i++) {
    Cur = Heap.Heap[0];
    Cur.Numerator += 1;
    Cur.Denominator += 1;
    IntMaxDeleteHeap (&Heap);
    IntMaxAddHeap (&Heap, Cur.Numerator, Cur.Denominator);
  }
  //
  // Step 3. calculate the result after all of the brilliant students are added to heap.
  //
  Result = Heap.Capacity - Heap.Size;
  for (int i = 0; i < Heap.Size; i++) {
    Result += (double)Heap.Heap[i].Numerator / (double)Heap.Heap[i].Denominator;
  }
  return Result / (double)classesSize;

}

int
main (
  void
  )
{
  double   Result;
  int      nums1[3][2] = {{1,2}, {3,5}, {2,2}};
  int      nums2[4][2] = {{2,4}, {3,9}, {4,5}, {2,10}};
  int      **nums;
  int      Row;
  int      Col;
  //
  // Example 1:
  //
  // Input: classes = [[1,2],[3,5],[2,2]], extraStudents = 2
  // Output: 0.78333
  // Explanation: You can assign the two extra students to the first class. The average pass ratio will be equal to (3/4 + 3/5 + 2/2) / 3 = 0.78333.
  // Example 2:
  //
  // Input: classes = [[2,4],[3,9],[4,5],[2,10]], extraStudents = 4
  // Output: 0.53485
  //
  printf ("\n\n");

  nums = malloc (3 * sizeof (int *));
  for (Row = 0; Row < 3; Row++) {
    nums[Row] = malloc (2 * sizeof (int));
    memcpy (nums[Row], nums1[Row], 2 * sizeof (int));
  }
  Col = 2;
  Result = maxAverageRatio (nums, 3, &Col, 2);
  if (Result >= 0.78333 - 0.00001 && Result <= 0.78333 + 0.00001) {
    printf ("The test reuslt is passed and the result is %llf\n", Result);
  } else {
    printf ("The test reuslt is failed. The epected result is %llf but the result is %llf\n", 0.78333, Result);
  }

  nums = malloc (4 * sizeof (int *));
  for (Row = 0; Row < 4; Row++) {
    nums[Row] = malloc (2 * sizeof (int));
    memcpy (nums[Row], nums2[Row], 2 * sizeof (int));
  }
  Col = 2;
  Result = maxAverageRatio (nums, 4, &Col, 4);
  if (Result >= 0.53485 - 0.00001 && Result <= 0.53485 + 0.00001) {
    printf ("The test reuslt is passed and the result is %llf\n", Result);
  } else {
    printf ("The test reuslt is failed. The epected result is %llf but the result is %llf\n", 0.53485, Result);
  }

  return 0;
}