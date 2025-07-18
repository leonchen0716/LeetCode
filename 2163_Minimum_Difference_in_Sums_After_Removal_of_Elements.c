#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

void
PrintArray (long long  *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("Row=%d  %lld\n", Row, matrix[Row]);
  }
  printf ("\n");
}

void
PrintintArray (int  *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("Row=%d  %d\n", Row, matrix[Row]);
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


typedef struct {
  int   *Heap;
  int   Size;
  int   Capacity;
} HEAP;


bool CheckMinHeapValid (HEAP    *Heap)  {
  int   Index;

  for (Index = 1; Index < Heap->Size; Index++) {
    if (Heap->Heap[0] > Heap->Heap[Index]) {
      return false;
    }
  }
  return true;
}

bool CheckMaxHeapValid (HEAP    *Heap)  {
  int   Index;

  for (Index = 1; Index < Heap->Size; Index++) {
    if (Heap->Heap[0] < Heap->Heap[Index]) {
      return false;
    }
  }
  return true;
}

void IntMinAddHeap (HEAP    *Heap, int Num) {
   int   Child;
   int   Parent;

   if (Heap->Size == 0) {
     Heap->Heap[0] = Num;
     Heap->Size++;
     return;
   }
   //
   // Add Min heap
   //
   Child = Heap->Size;
   while (true) {
     Parent = (Child - 1) / 2;
     if (Num < Heap->Heap[Parent]) {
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

void IntMinDeleteHeap (HEAP    *Heap) {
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

void IntMaxAddHeap (HEAP    *Heap, int Num) {
   int   Child;
   int   Parent;

   if (Heap->Size == 0) {
     Heap->Heap[0] = Num;
     Heap->Size++;
     return;
   }
   //
   // Add Min heap
   //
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

void IntMaxDeleteHeap (HEAP    *Heap) {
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
        if (Heap->Heap[Child + 1] > Heap->Heap[Child]) {
          Child++;
        }
      }
      if (Heap->Heap[Child] > Heap->Heap[Parent]) {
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
  Heap->Heap = malloc (Capacity * sizeof (int));
}


//
// You are given a 0-indexed integer array nums consisting of 3 * n elements.
//
// You are allowed to remove any subsequence of elements of size exactly n from nums. The
// remaining 2 * n elements will be divided into two equal parts:
//
// The first n elements belonging to the first part and their sum is sumfirst.
// The next n elements belonging to the second part and their sum is sumsecond.
// The difference in sums of the two parts is denoted as sumfirst - sumsecond.
//
// For example, if sumfirst = 3 and sumsecond = 2, their difference is 1.
// Similarly, if sumfirst = 2 and sumsecond = 3, their difference is -1.
// Return the minimum difference possible between the sums of the two parts after the removal of n elements.
//
// Constraints:
//
// nums.length == 3 * n
// 1 <= n <= 10^5
// 1 <= nums[i] <= 10^5
//
// Runtime  81    ms  Beats  100.00%
// Memory   33.33 MB  Beats  -%
//
long long minimumDifference(int* nums, int numsSize) {
  int   Index;
  int   Cnt;
  long long   *LeftMin;
  long long   *RightMax;
  long long   TotalMin;
  long long   TotalMax;
  HEAP  MinHeap;
  HEAP  MaxHeap;
  long long Result;

  Cnt = numsSize / 3;
  LeftMin  = malloc ((Cnt + 1) * sizeof (long long));
  RightMax = malloc ((Cnt + 1) * sizeof (long long));

  LeftMin[0] = 0;

  IntHeapCreate (&MaxHeap, Cnt);
  for (Index = 0; Index < Cnt; Index++) {
    LeftMin[0] += nums[Index];
    IntMaxAddHeap (&MaxHeap, nums[Index]);
  }

  for (Index = Cnt; Index < 2 * Cnt; Index++) {
    if (nums[Index] < MaxHeap.Heap[0]) {
      LeftMin[Index - Cnt + 1] = LeftMin[Index - Cnt] - MaxHeap.Heap[0] + nums[Index];
      IntMaxDeleteHeap (&MaxHeap);
      IntMaxAddHeap (&MaxHeap, nums[Index]);
    } else {
      LeftMin[Index - Cnt + 1] = LeftMin[Index - Cnt];
    }
  }
  RightMax[Cnt] = 0;
  IntHeapCreate (&MinHeap, Cnt);
  for (Index = numsSize - 1; Index > 2 * Cnt - 1; Index--) {
    RightMax[Cnt] += nums[Index];
    IntMinAddHeap (&MinHeap, nums[Index]);
  }

  for (Index = 2 * Cnt - 1; Index > Cnt - 1; Index--) {
    if (nums[Index] > MinHeap.Heap[0]) {
      RightMax[Index - Cnt] = RightMax[Index - Cnt + 1] - MinHeap.Heap[0] + nums[Index];
      IntMinDeleteHeap (&MinHeap);
      IntMinAddHeap (&MinHeap, nums[Index]);
    } else {
      RightMax[Index - Cnt] = RightMax[Index - Cnt + 1];
    }
  }
  Result = LeftMin[0] - RightMax[0];
  for (Index = 1; Index <= Cnt; Index++) {
    if (Result > LeftMin[Index] - RightMax[Index]) {
      Result = LeftMin[Index] - RightMax[Index];
    }
  }
  return Result;
}

#if 0
//
// You are given a 0-indexed integer array nums consisting of 3 * n elements.
//
// You are allowed to remove any subsequence of elements of size exactly n from nums. The
// remaining 2 * n elements will be divided into two equal parts:
//
// The first n elements belonging to the first part and their sum is sumfirst.
// The next n elements belonging to the second part and their sum is sumsecond.
// The difference in sums of the two parts is denoted as sumfirst - sumsecond.
//
// For example, if sumfirst = 3 and sumsecond = 2, their difference is 1.
// Similarly, if sumfirst = 2 and sumsecond = 3, their difference is -1.
// Return the minimum difference possible between the sums of the two parts after the removal of n elements.
//
// Constraints:
//
// nums.length == 3 * n
// 1 <= n <= 10^5
// 1 <= nums[i] <= 10^5
//
long long minimumDifference(int* nums, int numsSize) {
  int   Index;
  int   Cnt;
  long long   *LeftMin;
  long long   *RightMax;
  long long   TotalMin;
  long long   TotalMax;
  HEAP  MinHeap;
  HEAP  MaxHeap;
  long long Result;

  Cnt = numsSize / 3;
  LeftMin  = malloc ((Cnt + 1) * sizeof (long long));
  RightMax = malloc ((Cnt + 1) * sizeof (long long));
  IntHeapCreate (&MinHeap, Cnt);
  IntHeapCreate (&MaxHeap, Cnt);
  TotalMin = 0;
  TotalMax = 0;
  for (Index = 0; Index < Cnt; Index++) {
    TotalMin += nums[Index];
    IntMaxAddHeap (&MaxHeap, nums[Index]);
    TotalMax += nums[numsSize - 1 - Index];
    IntMinAddHeap (&MinHeap, nums[numsSize - 1 - Index]);
  }
  LeftMin[0]    = TotalMin;
  RightMax[Cnt] = TotalMax;
//  printf ("TotalMax is %lld, RightMax[%d] = %lld\n", TotalMax, Cnt, RightMax[Cnt]);
  for (Index = Cnt; Index < 2 * Cnt; Index++) {
    if (nums[Index] < MaxHeap.Heap[0]) {
      LeftMin[Index - Cnt + 1] = LeftMin[Index - Cnt] - MaxHeap.Heap[0] + nums[Index];
      IntMaxDeleteHeap (&MaxHeap);
      IntMaxAddHeap (&MaxHeap, nums[Index]);
    } else {
      LeftMin[Index - Cnt + 1] = LeftMin[Index - Cnt];
    }
    if (nums[numsSize - 1 - Index] > MinHeap.Heap[0]) {
      RightMax[2 * Cnt - Index - 1] = RightMax[2 * Cnt - Index] - MinHeap.Heap[0] + nums[numsSize - 1 - Index];
//      printf ("RightMax[%d] = %lld\n", 2 * Cnt - Index - 1, RightMax[2 * Cnt - Index - 1]);
      IntMinDeleteHeap (&MinHeap);
      IntMinAddHeap (&MinHeap, nums[numsSize - 1 - Index]);
    } else {
      RightMax[2 * Cnt - Index - 1] = RightMax[2 * Cnt - Index];
    }
//    printf ("RightMax[2] = %lld\n", RightMax[2]);
  }
//  PrintArray (LeftMin, Cnt + 1);
//  PrintArray (RightMax, Cnt + 1);
  Result = LeftMin[0] - RightMax[0];
  for (Index = 1; Index < Cnt + 1; Index++) {
    if (Result > LeftMin[Index] - RightMax[Index]) {
      Result = LeftMin[Index] - RightMax[Index];
    }
  }
  return Result;
}
#endif

int
main (
  void
  )
{
  int          nums1[] = {3,1,2};
  int          nums2[] = {7,9,5,8,1,3};
  int          nums3[] = {47,26,21,40,3,20,12,19,1,11,37,49,50,29,23,32,27,10,49,24,44,43,46,27,2,3,41,35,10,49,38,44,6,27,27,43,5,36,37,16,5,30,12,15,6,50,44,40,17,45,24,33,32,4,35,37,15,17,13,2};
  int          nums4[] = {3,5,2,2,1,7,3,6,1};
  long long    Result;
  //
  // Example 1:
  //
  // Input: nums = [3,1,2]
  // Output: -1
  // Explanation: Here, nums has 3 elements, so n = 1.
  // Thus we have to remove 1 element from nums and divide the array into two equal parts.
  // - If we remove nums[0] = 3, the array will be [1,2]. The difference in sums of the two parts will be 1 - 2 = -1.
  // - If we remove nums[1] = 1, the array will be [3,2]. The difference in sums of the two parts will be 3 - 2 = 1.
  // - If we remove nums[2] = 2, the array will be [3,1]. The difference in sums of the two parts will be 3 - 1 = 2.
  // The minimum difference between sums of the two parts is min(-1,1,2) = -1.
  // Example 2:
  //
  // Input: nums = [7,9,5,8,1,3]
  // Output: 1
  // Explanation: Here n = 2. So we must remove 2 elements and divide the remaining array into two parts containing two elements each.
  // If we remove nums[2] = 5 and nums[3] = 8, the resultant array will be [7,9,1,3]. The difference in sums will be (7+9) - (1+3) = 12.
  // To obtain the minimum difference, we should remove nums[1] = 9 and nums[4] = 1. The resultant array becomes [7,5,8,3]. The difference in sums of the two parts is (7+5) - (8+3) = 1.
  // It can be shown that it is not possible to obtain a difference smaller than 1.
  //
  printf ("\n\n");

  Result = minimumDifference (nums1, sizeof (nums1) / sizeof (int));
  if (Result == -1) {
    printf ("The test reuslt is passed and the value is %lld.\n", Result);
  } else {
    printf ("The test result is failed. The expected value is %lld but the value is %lld\n", -1LL, Result);
  }

  Result = minimumDifference (nums2, sizeof (nums2) / sizeof (int));
  if (Result == 1) {
    printf ("The test reuslt is passed and the value is %lld.\n", Result);
  } else {
    printf ("The test result is failed. The expected value is %lld but the value is %lld\n", 1LL, Result);
  }
  Result = minimumDifference (nums3, sizeof (nums3) / sizeof (int));
  if (Result == -337) {
    printf ("The test reuslt is passed and the value is %lld.\n", Result);
  } else {
    printf ("The test result is failed. The expected value is %lld but the value is %lld\n", -337LL, Result);
  }

  Result = minimumDifference (nums4, sizeof (nums4) / sizeof (int));
  if (Result == -11) {
    printf ("The test reuslt is passed and the value is %lld.\n", Result);
  } else {
    printf ("The test result is failed. The expected value is %lld but the value is %lld\n", -11LL, Result);
  }
  return 0;
}