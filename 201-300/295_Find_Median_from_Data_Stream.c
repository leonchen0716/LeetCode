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
  int  Heap[30000];
  int  Size;
  int  Capacity;
  bool IsMaxHeap;
} HEAP;

typedef struct {
  HEAP     MinHeap;
  HEAP     MaxHeap;
} MedianFinder;

PrintHeap (MedianFinder *Finder) {
  int Index;

  printf ("\nThe Min Headp is....\n");
  for (Index = 0; Index < Finder->MinHeap.Size; Index++) {
    printf ("  %d  ", Finder->MinHeap.Heap[Index]);
  }
  printf ("\nThe Max Headp is....\n");
  for (Index = 0; Index < Finder->MaxHeap.Size; Index++) {
    printf ("  %d  ", Finder->MaxHeap.Heap[Index]);
  }
  printf ("\n");
}

void AddHeap (HEAP    *Heap, int num) {
   int Child;
   int Parent;

   if (Heap->Size == 0) {
     Heap->Heap[Heap->Size] = num;
     Heap->Size++;
     return;
   }

   if (Heap->IsMaxHeap) {
     //
     // Add Max heap
     //
     Child = Heap->Size;
     while (true) {
       Parent = (Child - 1) / 2;
       if (num > Heap->Heap[Parent]) {
         Heap->Heap[Child] = Heap->Heap[Parent];
         if (Child == 0) {
           break;
         }
       } else {
         break;
       }
       Child = Parent;
     }
   } else {
     //
     // Add Min heap
     //
     Child = Heap->Size;
     while (true) {
       Parent = (Child - 1) / 2;
       if (num < Heap->Heap[Parent]) {
         Heap->Heap[Child] = Heap->Heap[Parent];
         if (Child == 0) {
           break;
         }
       } else {
         break;
       }
       Child = Parent;
     }
   }
   Heap->Heap[Child] = num;
   Heap->Size++;
}

void DeleteHeap (HEAP    *Heap) {
  int Child;
  int Parent;

  if (Heap->Size == 1) {
    Heap->Size = 0;
    return;
  }
  //
  // Move last item to first item and minus size 1 to remove first item first.
  //
  Heap->Heap[0] = Heap->Heap[Heap->Size - 1];
  Heap->Size--;

  if (Heap->IsMaxHeap) {
    //
    // Handle Max heap case:
    // Move parenet to child if parent is smaller than child.
    // Need do this again and again. Until the first item is larger
    // than both of 2 children.
    //
//    while (true) {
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
//      if (Parent == 0) {
//        break;
//      }
//    }
  } else {
    //
    // Handle Min heap case:
    // Move parenet to child if parent is larger than child.
    // Need do this again and again. Until the first item is smaller
    // than both of 2 children.
    //
//    while (true) {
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
            SWAP (Heap->Heap[Child], Heap->Heap[Parent]);
          } else {
            break;
          }
        } else {
          break;
        }
        Parent = Child;
      }
//      if (Parent == 0) {
//        break;
//      }
//    }
  }
}


void AddMinHeap (MedianFinder* obj, int num) {
  AddHeap (&obj->MinHeap, num);
}

void AddMaxHeap (MedianFinder* obj, int num) {
  AddHeap (&obj->MaxHeap, num);
}

void ShiftMinToMax (MedianFinder* obj) {
  int   Temp;

  Temp = obj->MinHeap.Heap[0];
  AddHeap (&obj->MaxHeap, Temp);
  DeleteHeap (&obj->MinHeap);
}

void ShiftMaxToMin (MedianFinder* obj) {
  int   Temp;

  Temp = obj->MaxHeap.Heap[0];
  AddHeap (&obj->MinHeap, Temp);
  DeleteHeap (&obj->MaxHeap);
}


MedianFinder* medianFinderCreate() {
  MedianFinder   *Finder;

  Finder = (MedianFinder *)malloc (sizeof (MedianFinder));
  Finder->MinHeap.Size      = 0;
  Finder->MinHeap.Capacity  = 30000;
  Finder->MinHeap.IsMaxHeap = false;
  Finder->MaxHeap.Size      = 0;
  Finder->MaxHeap.Capacity  = 30000;
  Finder->MaxHeap.IsMaxHeap = true;

  return Finder;
}

void medianFinderAddNum(MedianFinder* obj, int num) {
  if (obj->MinHeap.Size == obj->MaxHeap.Size) {
    if (obj->MinHeap.Size == 0) {
      AddMinHeap (obj, num);
    } else if (obj->MaxHeap.Heap[0] > num) {
      AddMaxHeap (obj, num);
    } else {
      AddMinHeap (obj, num);
    }
  } else if (obj->MinHeap.Size > obj->MaxHeap.Size) {
    if (obj->MinHeap.Heap[0] < num) {
      ShiftMinToMax (obj);
      AddMinHeap (obj, num);
    } else {
      AddMaxHeap (obj, num);
    }
  } else {
    if (obj->MaxHeap.Heap[0] > num) {
      ShiftMaxToMin (obj);
      AddMaxHeap (obj, num);
    } else {
      AddMinHeap (obj, num);
    }
  }
//  PrintHeap (obj);
}

double medianFinderFindMedian(MedianFinder* obj) {
  if (obj->MinHeap.Size == obj->MaxHeap.Size) {
    return (obj->MinHeap.Heap[0] + obj->MaxHeap.Heap[0]) / 2.0;
  } else if (obj->MinHeap.Size > obj->MaxHeap.Size) {
    return obj->MinHeap.Heap[0];
  }
  return obj->MaxHeap.Heap[0];
}

void medianFinderFree(MedianFinder* obj) {
  free (obj);
}

/**
 * Your MedianFinder struct will be instantiated and called as such:
 * MedianFinder* obj = medianFinderCreate();
 * medianFinderAddNum(obj, num);

 * double param_2 = medianFinderFindMedian(obj);

 * medianFinderFree(obj);
*/
//
// The median is the middle value in an ordered integer list. If the size of the list is even,
//   there is no middle value and the median is the mean of the two middle values.
//
// For example, for arr = [2,3,4], the median is 3.
// For example, for arr = [2,3], the median is (2 + 3) / 2 = 2.5.
// Implement the MedianFinder class:
//
// MedianFinder() initializes the MedianFinder object.
// void addNum(int num) adds the integer num from the data stream to the data structure.
// double findMedian() returns the median of all elements so far. Answers within 10-5 of the
// actual answer will be accepted.
//
// Input
// ["MedianFinder", "addNum", "addNum", "findMedian", "addNum", "findMedian"]
// [[], [1], [2], [], [3], []]
// Output
// [null, null, null, 1.5, null, 2.0]
//
// Explanation
// MedianFinder medianFinder = new MedianFinder();
// medianFinder.addNum(1);    // arr = [1]
// medianFinder.addNum(2);    // arr = [1, 2]
// medianFinder.findMedian(); // return 1.5 (i.e., (1 + 2) / 2)
// medianFinder.addNum(3);    // arr[1, 2, 3]
// medianFinder.findMedian(); // return 2.0
//
// Runtime: 519 ms
// Memory Usage: 80.9 MB
//
void
main (
  void
  )
{
  MedianFinder  *Finder;

  Finder = medianFinderCreate ();
  medianFinderAddNum (Finder, 1);
  medianFinderAddNum (Finder, 2);
  printf ("The Median is %lf\n", medianFinderFindMedian(Finder));
  medianFinderAddNum (Finder, 3);
  printf ("The Median is %lf\n", medianFinderFindMedian(Finder));
  medianFinderAddNum (Finder, 13);
  printf ("The Median is %lf\n", medianFinderFindMedian(Finder));
  medianFinderAddNum (Finder, 29);
  printf ("The Median is %lf\n", medianFinderFindMedian(Finder));
  medianFinderAddNum (Finder, 18);
  printf ("The Median is %lf\n", medianFinderFindMedian(Finder));
  medianFinderAddNum (Finder, 23);
  printf ("The Median is %lf\n", medianFinderFindMedian(Finder));
  Finder = medianFinderCreate ();
  medianFinderAddNum (Finder, -1);
  printf ("The Median is %lf\n", medianFinderFindMedian(Finder));
  medianFinderAddNum (Finder, -2);
  printf ("The Median is %lf\n", medianFinderFindMedian(Finder));
  medianFinderAddNum (Finder, -3);
  printf ("The Median is %lf\n", medianFinderFindMedian(Finder));
  medianFinderAddNum (Finder, -4);
  printf ("The Median is %lf\n", medianFinderFindMedian(Finder));
  medianFinderAddNum (Finder, -5);
  printf ("The Median is %lf\n", medianFinderFindMedian(Finder));

}



