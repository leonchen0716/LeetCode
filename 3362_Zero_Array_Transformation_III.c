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
#define SWAP(a,b) {int c; c = a; a = b; b = c;}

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



typedef struct {
  int  *Heap;
  int   Size;
  int   Capacity;
} HEAP;

void AddMaxHeap (HEAP  *Heap, int Value) {
   int   Child;
   int   Parent;

   if (Heap->Size == 0) {
     Heap->Heap[0] = Value;
     Heap->Size++;
     return;
   }
   Child = Heap->Size;
   while (true) {
     Parent = (Child - 1) / 2;
     if (Value > Heap->Heap[Parent]) {
       Heap->Heap[Child] = Heap->Heap[Parent];
       if (Child == 0) {
         break;
       }
     } else {
       break;
     }
     Child = Parent;
   }
   Heap->Heap[Child] = Value;
   Heap->Size++;
}

void DeleteMaxHeap (HEAP    *Heap) {
  int  Child;
  int  Parent;


  if (Heap->Size == 1) {
    Heap->Size = 0;
    return;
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
        if (Heap->Heap[Child + 1] >  Heap->Heap[Child]) {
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
}


void AddMinHeap (HEAP  *Heap, int Value) {
   int   Child;
   int   Parent;

   if (Heap->Size == 0) {
     Heap->Heap[0] = Value;
     Heap->Size++;
     return;
   }
   Child = Heap->Size;
   while (true) {
     Parent = (Child - 1) / 2;
     if (Value < Heap->Heap[Parent]) {
       Heap->Heap[Child] = Heap->Heap[Parent];
       if (Child == 0) {
         break;
       }
     } else {
       break;
     }
     Child = Parent;
   }
   Heap->Heap[Child] = Value;
   Heap->Size++;
}

void DeleteMinHeap (HEAP    *Heap) {
  int  Child;
  int  Parent;


  if (Heap->Size == 1) {
    Heap->Size = 0;
    return;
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
}

void HeapCreate (HEAP  *Heap, int Capacity) {
  Heap->Capacity = Capacity;
  Heap->Size = 0;
  Heap->Heap = malloc (Capacity * sizeof (int));
}



PrintHeap (HEAP  *Heap) {

  int Row;


  printf ("The heap size is %d...\n", Heap->Size);
  for (Row = 0; Row < Heap->Size; Row++) {
    printf ("  %3d", Heap->Heap[Row]);
  }
  printf ("\n");

}

int Cmp(const void *a, const void *b)
{
 //
 // The data will be added to max heap. If the
 // the first item is the same, the second item is
 // sorted from large to small to improve performance.
 //
 int *A = *(int **)a;
 int *B = *(int **)b;

 if (A[0] != B[0]) {
   return A[0] - B[0];
 }
 return B[1] - A[1];
}

//
// You are given an integer array nums of length n and a 2D array queries where queries[i] = [li, ri].
//
// Each queries[i] represents the following action on nums:
//
// Decrement the value at each index in the range [li, ri] in nums by at most 1.
// The amount by which the value is decremented can be chosen independently for each index.
// A Zero Array is an array with all its elements equal to 0.
//
// Return the maximum number of elements that can be removed from queries, such that nums can still
// be converted to a zero array using the remaining queries. If it is not possible to convert nums to a zero array, return -1.
//
// Constraints:
//
// 1 <= nums.length <= 10^5
// 0 <= nums[i] <= 10^5
// 1 <= queries.length <= 10^5
// queries[i].length == 2
// 0 <= li <= ri < nums.length
//
// Runtime 78    ms Beats 100.00%
// Memory  51.82 MB Beats 42.86%
 //
int maxRemoval(int* nums, int numsSize, int** queries, int queriesSize, int* queriesColSize) {
  int   Index;
  int   QIndex;
  int   NIndex;
  HEAP  Candidate;
  HEAP  Work;

  //
  // Sort queries from low to high.
  //
  qsort (queries, queriesSize, sizeof(int *), Cmp);

  HeapCreate (&Candidate, queriesSize);
  HeapCreate (&Work, queriesSize);
  QIndex = 0;
  for (Index = 0; Index < numsSize; Index++) {
    //
    // Add the data to candidate max heap because we need get the largest right value
    // in all of candidates.
    //
    for ( ; QIndex < queriesSize && queries[QIndex][0] == Index; QIndex++) {
      AddMaxHeap (&Candidate, queries[QIndex][1]);
    }
    //
    // Some nubmer can be reduced by the member in Work heap, reduce it first.
    // Also check the Candidate.Size must be larger than nums[Index] to return -1
    // as soon as possible.
    //
    nums[Index] -= Work.Size;
    if (Candidate.Size < nums[Index]) {
      return -1;
    }

    //
    // 1. Check the data in Candidate is whether suitable, if not return -1 as soon as possible.
    // 2. Move data from candidate max heap to work min heap if this member can reduce data in nums[Index].
    //
    for (NIndex = 0; NIndex < nums[Index]; NIndex++) {
      if (Candidate.Heap[0] < Index) {
        return -1;
      }
      AddMinHeap (&Work, Candidate.Heap[0]);
      DeleteMaxHeap (&Candidate);
    }
    //
    // Delete member in work min heap if it can not reduce data in nums[Index] in next loop.
    //
    while (Work.Size > 0 && Work.Heap[0] < Index + 1) {
      DeleteMinHeap (&Work);
    }
  }
  //
  // The remaining candidates are the queries can be removed.
  //
  return Candidate.Size;
}


int
main (
  void
  )
{
  int  Nums1[] = {2,0,2};
  int  Queries1[3][2] = {{0,2},{0,2},{1,1}};
  int  Nums2[] = {1,1,1,1};
  int  Queries2[4][2] = {{1,3}, {0,2}, {1,3}, {1,2}};
  int  Nums3[] = {1,2,3,4};
  int  Queries3[1][2] = {{0,3}};
  int  Nums4[] = {0,0,3};
  int  Queries4[4][2] = {{0,2}, {1,1}, {0,0}, {0,0}};
  int  **Queries;
  int  Col;
  int  Result;
  int  Row;
  //
  // Test case: 713 / 824
  // nums =
  // [0,0,3]
  // queries =
  // [[0,2],[1,1],[0,0],[0,0]]
  //
  // Use Testcase
  // Output
  // 1
  // Expected
  // -1
  //
  //
  // Example 1:
  //
  // Input: nums = [2,0,2], queries = [[0,2],[0,2],[1,1]]
  //
  // Output: 1
  //
  // Explanation:
  //
  // After removing queries[2], nums can still be converted to a zero array.
  //
  // Using queries[0], decrement nums[0] and nums[2] by 1 and nums[1] by 0.
  // Using queries[1], decrement nums[0] and nums[2] by 1 and nums[1] by 0.
  // Example 2:
  //
  // Input: nums = [1,1,1,1], queries = [[1,3],[0,2],[1,3],[1,2]]
  //
  // Output: 2
  //
  // Explanation:
  //
  // We can remove queries[2] and queries[3].
  //
  // Example 3:
  //
  // Input: nums = [1,2,3,4], queries = [[0,3]]
  //
  // Output: -1
  //
  // Explanation:
  //
  // nums cannot be converted to a zero array even after using all the queries.
  //

  printf ("\n\n");

  Queries = malloc (3 * sizeof (int *));
  for (Row = 0; Row < 3; Row++) {
    Queries[Row] = malloc (2 * sizeof (int));
    memcpy (Queries[Row], Queries1[Row], sizeof(int) * 2);
  }

  Col = 2;
  Result = maxRemoval (Nums1, sizeof(Nums1) / sizeof(int), Queries, 3, &Col);
  if (Result == 1) {
    printf ("The maxRemoval () is %d and result is passed.\n", Result);
  } else {
    printf ("The maxRemoval () expected result is 1. But it is %d so the result is failed\n", Result);
  }

  Queries = malloc (4 * sizeof (int *));
  for (Row = 0; Row < 4; Row++) {
    Queries[Row] = malloc (2 * sizeof (int));
    memcpy (Queries[Row], Queries2[Row], sizeof(int) * 2);
  }

  Col = 2;
  Result = maxRemoval (Nums2, sizeof(Nums2) / sizeof(int), Queries, 4, &Col);
  if (Result == 2) {
    printf ("The maxRemoval () is %d and result is passed.\n", Result);
  } else {
    printf ("The maxRemoval () expected result is 2. But it is %d so the result is failed\n", Result);
  }

  Queries = malloc (1 * sizeof (int *));
  for (Row = 0; Row < 1; Row++) {
    Queries[Row] = malloc (2 * sizeof (int));
    memcpy (Queries[Row], Queries3[Row], sizeof(int) * 2);
  }

  Col = 2;
  Result = maxRemoval (Nums3, sizeof(Nums3) / sizeof(int), Queries, 1, &Col);
  if (Result == -1) {
    printf ("The maxRemoval () is %d and result is passed.\n", Result);
  } else {
    printf ("The maxRemoval () expected result is -1. But it is %d so the result is failed\n", Result);
  }

  Queries = malloc (4 * sizeof (int *));
  for (Row = 0; Row < 4; Row++) {
    Queries[Row] = malloc (2 * sizeof (int));
    memcpy (Queries[Row], Queries4[Row], sizeof(int) * 2);
  }

  Col = 2;
  Result = maxRemoval (Nums4, sizeof(Nums4) / sizeof(int), Queries, 4, &Col);
  if (Result == -1) {
    printf ("The maxRemoval () is %d and result is passed.\n", Result);
  } else {
    printf ("The maxRemoval () expected result is -1. But it is %d so the result is failed\n", Result);
  }

}