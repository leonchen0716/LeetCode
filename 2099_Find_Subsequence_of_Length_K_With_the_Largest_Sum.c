#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %d", matrix[Row]);
  }
  printf ("\n");
}
#if 0
//
// You are given an integer array nums and an integer k. You want to find a subsequence of nums of length k that has the largest sum.
//
// Return any such subsequence as an integer array of length k.
//
// A subsequence is an array that can be derived from another array by deleting some or no elements without changing the order of the remaining elements.
//
// Constraints:
//
// 1 <= nums.length <= 1000
// -10^5 <= nums[i] <= 10^5
// 1 <= k <= nums.length
//
// Runtime 7     ms Beats 25.00%
// Memory  11.46 MB Beats 78.57%
//
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* maxSubsequence(int* nums, int numsSize, int k, int* returnSize) {
  int   *Res;
  int   i, Index;
  int   *Record;
  int   Max;
  int   MaxIndex;
  //
  // It is possible to use max heap and min heap to do this.
  // But I think this is easy problem. Assume using brute force to find them directly is enough.
  //

  //
  // Mark all of the first K max value first.
  //
  Record = calloc (numsSize, sizeof( int));
  for (i = 0; i < k; i++) {
    Max = INT_MIN;
    for (Index = 0; Index < numsSize; Index++) {
      if (Record[Index] != 0) {
        continue;
      }
      if (Max < nums[Index]) {
        Max = nums[Index];
        MaxIndex = Index;
      }
    }
    Record[MaxIndex] = 1;
  }

  //
  // Put all of these first k max value to Result buffer and keep their original order.
  //
  Res = malloc (k * sizeof (int));
  i = 0;
  for (Index = 0; Index < numsSize; Index++) {
    if (Record[Index] == 0) {
      continue;
    }
    Res[i++] = nums[Index];
  }
  *returnSize = k;
  return Res;

}
#endif


typedef struct {
  int       Index;
  int       Value;
} NODE;

typedef struct {
  NODE  *Heap;
  int   Size;
  int   Capacity;
} HEAP;


void AddMaxHeap (HEAP    *Heap, NODE *Node) {
   int   Child;
   int   Parent;
   NODE  *TempNode;

   if (Heap->Size == 0) {
     memcpy (&Heap->Heap[0], Node, sizeof (NODE));
     Heap->Size++;
     return;
   }
   //
   // Add Max heap
   //
   Child = Heap->Size;
   while (true) {
     Parent = (Child - 1) / 2;
     if (Node->Value > Heap->Heap[Parent].Value) {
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

void DeleteMaxHeap (HEAP    *Heap) {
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
  // Handle Max heap case:
  // Move parenet to child if parent is larger than child.
  // Need do this again and again. Until the first item is smaller
  // than both of 2 children.
  //
  Parent = 0;
  while (true) {
    Child = Parent * 2 + 1;
    if (Child < Heap->Size) {
      if (Child + 1 < Heap->Size) {
        if (Heap->Heap[Child + 1].Value >  Heap->Heap[Child].Value) {
          Child++;
        }
      }
      if (Heap->Heap[Child].Value > Heap->Heap[Parent].Value) {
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


void AddMinHeap (HEAP    *Heap, NODE *Node) {
   int   Child;
   int   Parent;
   NODE  *TempNode;

   if (Heap->Size == 0) {
     memcpy (&Heap->Heap[0], Node, sizeof (NODE));
     Heap->Size++;
     return;
   }
   //
   // Add Max heap
   //
   Child = Heap->Size;
   while (true) {
     Parent = (Child - 1) / 2;
     if (Node->Index < Heap->Heap[Parent].Index) {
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

void DeleteMinHeap (HEAP    *Heap) {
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
  // Handle Max heap case:
  // Move parenet to child if parent is larger than child.
  // Need do this again and again. Until the first item is smaller
  // than both of 2 children.
  //
  Parent = 0;
  while (true) {
    Child = Parent * 2 + 1;
    if (Child < Heap->Size) {
      if (Child + 1 < Heap->Size) {
        if (Heap->Heap[Child + 1].Index <  Heap->Heap[Child].Index) {
          Child++;
        }
      }
      if (Heap->Heap[Child].Index < Heap->Heap[Parent].Index) {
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
// You are given an integer array nums and an integer k. You want to find a subsequence of nums of length k that has the largest sum.
//
// Return any such subsequence as an integer array of length k.
//
// A subsequence is an array that can be derived from another array by deleting some or no elements without changing the order of the remaining elements.
//
// Constraints:
//
// 1 <= nums.length <= 1000
// -10^5 <= nums[i] <= 10^5
// 1 <= k <= nums.length
//
// Runtime 2     ms Beats 67.86%
// Memory  13.12 MB Beats 14.29%
//
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* maxSubsequence(int* nums, int numsSize, int k, int* returnSize) {
  //
  // Now, it's time to use max heap + min heap to do this.
  //
  HEAP  MaxHeap;
  HEAP  MinHeap;
  int   Index;
  NODE  Node;
  int   *Record;

  //
  // Max Heap is the max value heap
  // Min Heap is the min Index heap.
  // 1. Put all of the data to max value heap.
  // 2. Pop first k members of max value form max vlaue heap and put them to min Index heap.
  // 3. Pop all of Min Index heap and put them to result buffer.
  //
  HeapCreate (&MaxHeap, numsSize);
  for (Index = 0; Index < numsSize; Index++) {
    Node.Value = nums[Index];
    Node.Index = Index;
    AddMaxHeap (&MaxHeap, &Node);
  }
  HeapCreate (&MinHeap, k);
  for (Index = 0; Index < k; Index++) {
    AddMinHeap (&MinHeap, &MaxHeap.Heap[0]);
    DeleteMaxHeap (&MaxHeap);
  }

  Record = malloc (k * sizeof(int));

  for (Index = 0; Index < k; Index++) {
    Record[Index] = MinHeap.Heap[0].Value;
    DeleteMinHeap (&MinHeap);
  }
  *returnSize = k;
  return Record;
}

int
main (
  void
  )
{
  int nums1[] = {2,1,3,3};
  int nums2[] = {-1,-2,3,4};
  int nums3[] = {3,4,3,3};
  int Res1[] = {3,3};
  int Res2[] = {-1,3,4};
  int Res3[] = {3,4};
  int RetSize;
  int *Buffer;
  //
  // Example 1:
  //
  // Input: nums = [2,1,3,3], k = 2
  // Output: [3,3]
  // Explanation:
  // The subsequence has the largest sum of 3 + 3 = 6.
  // Example 2:
  //
  // Input: nums = [-1,-2,3,4], k = 3
  // Output: [-1,3,4]
  // Explanation:
  // The subsequence has the largest sum of -1 + 3 + 4 = 6.
  // Example 3:
  //
  // Input: nums = [3,4,3,3], k = 2
  // Output: [3,4]
  // Explanation:
  // The subsequence has the largest sum of 3 + 4 = 7.
  // Another possible subsequence is [4, 3].
  //

  Buffer = maxSubsequence (nums1, sizeof (nums1) / sizeof (int), 2, &RetSize);
  if (RetSize == 2 && memcmp (Buffer, Res1, RetSize * sizeof (int)) == 0) {
    printf ("The result is passed and the result is :\n");
    PrintArray (Buffer, RetSize);

  } else {
    printf ("The result is failed and the expeced result is :\n");
    PrintArray (Res1, sizeof (Res1) / sizeof (int));
    printf ("But the Result is:\n");
    PrintArray (Buffer, RetSize);
  }

  Buffer = maxSubsequence (nums2, sizeof (nums2) / sizeof (int), 3, &RetSize);
  if (RetSize == 3 && memcmp (Buffer, Res2, RetSize * sizeof (int)) == 0) {
    printf ("The result is passed and the result is :\n");
    PrintArray (Buffer, RetSize);
  } else {
    printf ("The result is failed and the expeced result is :\n");
    PrintArray (Res2, sizeof (Res2) / sizeof (int));
    printf ("But the Result is:\n");
    PrintArray (Buffer, RetSize);
  }

  Buffer = maxSubsequence (nums3, sizeof (nums3) / sizeof (int), 2, &RetSize);
  if (RetSize == 2 && memcmp (Buffer, Res3, RetSize * sizeof (int)) == 0) {
    printf ("The result is passed and the result is :\n");
    PrintArray (Buffer, RetSize);
  } else {
    printf ("The result is failed and the expeced result is :\n");
    PrintArray (Res3, sizeof (Res3) / sizeof (int));
    printf ("But the Result is:\n");
    PrintArray (Buffer, RetSize);
  }
}