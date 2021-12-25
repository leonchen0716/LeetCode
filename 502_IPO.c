#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

#define SWAP(x, y) \
    int tmp = x;\
    x = y;\
    y = tmp;

typedef struct {
  int  *Heap;
  int  Size;
  int  Capacity;
} HEAP;

typedef struct {
  int  Profit;
  int  Capital;
} IPO_INFO;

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

int cmp(const void *a, const void *b)
{
 return ((IPO_INFO *)a)->Capital - ((IPO_INFO *)b)->Capital;
}

void
PrintArray (IPO_INFO *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d,%3d", matrix[Row].Capital, matrix[Row].Profit);
  }
  printf ("\n");
}

//
// Suppose LeetCode will start its IPO soon. In order to sell a good price of its shares to
// Venture Capital, LeetCode would like to work on some projects to increase its capital before
// the IPO. Since it has limited resources, it can only finish at most k distinct projects before
// the IPO. Help LeetCode design the best way to maximize its total capital after finishing at most
// k distinct projects.
//
// You are given n projects where the ith project has a pure profit profits[i] and a minimum capital
// of capital[i] is needed to start it.
//
// Initially, you have w capital. When you finish a project, you will obtain its pure profit and the
// profit will be added to your total capital.
//
// Pick a list of at most k distinct projects from given projects to maximize your final capital, and
// return the final maximized capital.
//
// The answer is guaranteed to fit in a 32-bit signed integer.
//
// Runtime: 116 ms
// Memory Usage: 16.6 MB
//
int findMaximizedCapital(int k, int w, int* profits, int profitsSize, int* capital, int capitalSize){
  HEAP         *CanDoHeap;
  IPO_INFO     *CanNotDo;
  int          CanNotDoSize;
  int          Index;
  int          Cap;
  int          Start;

  //
  // This is a classic greedy algorithm question. using MAX heap and queue to improve performance.
  //
  CanDoHeap    = CreateHeap (profitsSize);
  CanNotDo      = malloc (profitsSize * sizeof (IPO_INFO));
  CanNotDoSize = 0;
  Cap          = w;
  for (Index = 0; Index < profitsSize; Index++) {
    if (capital[Index] <= Cap) {
      AddHeap (CanDoHeap, profits[Index]);
    } else {
      CanNotDo[CanNotDoSize].Profit  = profits[Index];
      CanNotDo[CanNotDoSize].Capital = capital[Index];
      CanNotDoSize++;
    }
  }
  if (CanNotDoSize != 0) {
    qsort(CanNotDo, CanNotDoSize, sizeof(IPO_INFO), cmp);
  }
  Start = 0;
  while (k > 0 && CanDoHeap->Size > 0) {
    Cap += PopHeap (CanDoHeap);
    k--;
    while (Start < CanNotDoSize) {
      if (CanNotDo[Start].Capital > Cap) {
        break;
      }
      AddHeap (CanDoHeap, CanNotDo[Start].Profit);
      Start++;
    }
  }
  FreeHeap (CanDoHeap);
  free (CanNotDo);
  return Cap;
}

//
// Example 1:
//
// Input: k = 2, w = 0, profits = [1,2,3], capital = [0,1,1]
// Output: 4
// Explanation: Since your initial capital is 0, you can only start the project indexed 0.
// After finishing it you will obtain profit 1 and your capital becomes 1.
// With capital 1, you can either start the project indexed 1 or the project indexed 2.
// Since you can choose at most 2 projects, you need to finish the project indexed 2 to get the maximum capital.
// Therefore, output the final maximized capital, which is 0 + 1 + 3 = 4.
// Example 2:
//
// Input: k = 3, w = 0, profits = [1,2,3], capital = [0,1,2]
// Output: 6
//
main (
  void
  )
{
  int  Profits1[3] = {1,2,3};
  int  Capitals1[3] = {0,1,1};
  int  Profits2[3] = {1,2,3};
  int  Capitals2[3] = {0,1,2};

  printf ("findMaximizedCapital is %d\n", findMaximizedCapital (2, 0, Profits1, 3, Capitals1, 3));
  printf ("findMaximizedCapital is %d\n", findMaximizedCapital (3, 0, Profits2, 3, Capitals2, 3));

}