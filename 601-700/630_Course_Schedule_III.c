#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

#define SWAP(x, y) \
    int tmp = x;\
    x = y;\
    y = tmp;

typedef struct {
  int  *Heap;
  int  Size;
  int  Capacity;
} HEAP;


HEAP* CreateHeap (int Cap) {
  HEAP   *Heap;

  Heap            = calloc (1, sizeof (HEAP));
  Heap->Heap      = malloc (Cap *  sizeof (int));
  Heap->Size      = 0;
  Heap->Capacity  = Cap;
  return Heap;
}

void AddHeap (HEAP* Heap, int Num) {
  int Child;
  int Parent;

  if (Heap->Size == 0) {
    Heap->Heap[Heap->Size] = Num;
    Heap->Size++;
    return;
  }
  Child = Heap->Size;
  while (true) {
    Parent = (Child - 1) / 2;
    if (Num > Heap->Heap[Parent]) {
      Heap->Heap[Child] = Heap->Heap[Parent];
      if (Child == 0) {
        break;
      }
    } else {
      break;
    }
    Child = Parent;
  }
  Heap->Heap[Child] = Num;
  Heap->Size++;
}

int PopHeap (HEAP* Heap) {
  int Child;
  int Parent;
  int Ret;

  Ret = Heap->Heap[0];

  if (Heap->Size == 1) {
    Heap->Size = 0;
    return Ret;
  }
  //
  // Move last item to first item and minus size 1 to remove first item first.
  //
  Heap->Heap[0] = Heap->Heap[Heap->Size - 1];
  Heap->Size--;

  Parent = 0;
  while (true) {
    Child = Parent * 2 + 1;
    if (Child < Heap->Size) {
      if (Child + 1 < Heap->Size) {
        if (Heap->Heap[Child + 1] > Heap->Heap[Child]) {
          Child++;
        }
      }
      if (Heap->Heap[Child] > Heap->Heap[Parent]) {
        SWAP (Heap->Heap[Child], Heap->Heap[Parent]);
      } else {
        break;
      }
    } else {
      break;
    }
    Parent = Child;
  }
  return Ret;
}

void FreeHeap (HEAP* Heap) {
  if (Heap->Heap != NULL) {
    free (Heap->Heap);
  }
  free (Heap);
}


int Cmp (const void *a, const void *b) {
  int *A;
  int *B;

  A = *(int **)a;
  B = *(int **)b;

  if (A[1] != B[1]) {
    return A[1] - B[1];
  }
  return A[0] - B[0];

}
//
// There are n different online courses numbered from 1 to n.
// You are given an array courses where courses[i] = [durationi, lastDayi]
// indicate that the ith course should be taken continuously for durationi
// days and must be finished before or on lastDayi.
//
// You will start on the 1st day and you cannot take two or more courses simultaneously.
//
// Return the maximum number of courses that you can take.
//
// Runtime: 202 ms
// Memory Usage: 17 MB
//
int scheduleCourse(int** courses, int coursesSize, int* coursesColSize){
  //
  // Greedy method:
  // Sort the courses by using lastDay to an ascending courses.
  // Put every cours to max heap (based on duration) from low to high (based on lastDay).
  // Once find the total time is larger than lastDay. Pop the max duration
  // from the max heap and total time subracts this duration.
  // Finally, the count in the heap is the result.
  //
  int   TotalTimes;
  HEAP  *Heap;
  int   Result;
  int   Index;


  qsort (courses, coursesSize, sizeof (int *), Cmp);
  Heap = CreateHeap (coursesSize);
  TotalTimes = 0;
  for (Index = 0; Index < coursesSize; Index++) {
    TotalTimes += courses[Index][0];
    AddHeap (Heap, courses[Index][0]);
    if (TotalTimes > courses[Index][1]) {
      TotalTimes -= PopHeap (Heap);
    }
  }
  Result = Heap->Size;
  FreeHeap (Heap);
  return Result;
}
//
// Example 1:
// Input: courses = [[100,200],[200,1300],[1000,1250],[2000,3200]]
// Output: 3
// Explanation:
// There are totally 4 courses, but you can take 3 courses at most:
// First, take the 1st course, it costs 100 days so you will finish it on the 100th day, and ready to take the next course on the 101st day.
// Second, take the 3rd course, it costs 1000 days so you will finish it on the 1100th day, and ready to take the next course on the 1101st day.
// Third, take the 2nd course, it costs 200 days so you will finish it on the 1300th day.
// The 4th course cannot be taken now, since you will finish it on the 3300th day, which exceeds the closed date.
//
// Example 2:
// Input: courses = [[1,2]]
// Output: 1
//
// Example 3:
// Input: courses = [[3,2],[4,3]]
// Output: 0
//
void
main (
  void
  )
{
  int Matrix1Temp[4][2] = {{100,200},{200,1300},{1000,1250},{2000,3200}};
  int **Matrix1;
  int Matrix2Temp[1][2] = {{1,2}};
  int **Matrix2;
  int Matrix3Temp[2][2] = {{3,2},{4,3}};
  int **Matrix3;
  int Index;
  int ColSize;

  ColSize = 2;
  Matrix1 = (int **)malloc (4 * sizeof (int *));
  for (Index = 0; Index < 4; Index++) {
    Matrix1[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Matrix1[Index], Matrix1Temp[Index], sizeof (int) * 2);
  }

  printf ("scheduleCourse is %d\n", scheduleCourse (Matrix1, 4, &ColSize));

  ColSize = 2;
  Matrix2 = (int **)malloc (1 * sizeof (int *));
  for (Index = 0; Index < 1; Index++) {
    Matrix2[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Matrix2[Index], Matrix2Temp[Index], sizeof (int) * 2);
  }

  printf ("scheduleCourse is %d\n", scheduleCourse (Matrix2, 1, &ColSize));

  ColSize = 2;
  Matrix3 = (int **)malloc (2 * sizeof (int *));
  for (Index = 0; Index < 2; Index++) {
    Matrix3[Index] = (int *)malloc (2 * sizeof (int));
    memcpy (Matrix3[Index], Matrix3Temp[Index], sizeof (int) * 2);
  }

  printf ("scheduleCourse is %d\n", scheduleCourse (Matrix3, 2, &ColSize));

}
