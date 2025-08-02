#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

#if 0
typedef struct {
  int   *Heap;
  int   Size;
  int   Capacity;
} HEAP;

void MinAddHeap (HEAP  *Heap, int Num) {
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

void MinDeleteHeap (HEAP    *Heap) {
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

void HeapFree (HEAP  *Heap) {

  free (Heap->Heap);
  Heap->Heap = NULL;
}

//
// You have two fruit baskets containing n fruits each. You are given two 0-indexed integer arrays
// basket1 and basket2 representing the cost of fruit in each basket. You want to make both baskets
// equal. To do so, you can use the following operation as many times as you want:
//
// Chose two indices i and j, and swap the ith fruit of basket1 with the jth fruit of basket2.
// The cost of the swap is min(basket1[i],basket2[j]).
// Two baskets are considered equal if sorting them according to the fruit cost makes them exactly the same baskets.
//
// Return the minimum cost to make both the baskets equal or -1 if impossible.
//
// Constraints:
//
// basket1.length == basket2.length
// 1 <= basket1.length <= 10^5
// 1 <= basket1[i],basket2[i] <= 10^9
//
//Runtime  131   ms  Beats  -%
//Memory   22.79 MB  Beats  100.00%
//
//
long long minCost(int* basket1, int basket1Size, int* basket2, int basket2Size) {
  long long   Result;
  int         Min;
  HEAP        B1;
  HEAP        B2;
  HEAP        Total;
  HEAP        Final;
  int         Index;
  bool        Match;
  int         Temp;
  int         LastIndex;


  //
  // Add two baskets to min heap.
  //
  HeapCreate (&B1, basket1Size);
  HeapCreate (&B2, basket2Size);
  HeapCreate (&Total,  basket1Size * 2);
  for (Index = 0; Index < basket1Size; Index++) {
    MinAddHeap (&B1, basket1[Index]);
    MinAddHeap (&B2, basket2[Index]);
  }
  //
  // Record min value becaue we may hvae to swap method.
  // Direct swap:   a <-> b, the cost is min (a, b).
  // Indirect swap: a <-> x, x <->b. If 2 * x < min (a, b)
  // the x is min value so record it to make we can use it in the future.
  //
  Min = B1.Heap[0] < B2.Heap[0] ? B1.Heap[0] : B2.Heap[0];
  //
  // Put the data to Total heap if the value is not pair in B1 and B2.
  //
  while (B1.Size != 0 && B2.Size != 0) {
    if (B1.Heap[0] == B2.Heap[0]) {
      MinDeleteHeap (&B1);
      MinDeleteHeap (&B2);
    } else if (B1.Heap[0] < B2.Heap[0]) {
      MinAddHeap (&Total, B1.Heap[0]);
      MinDeleteHeap (&B1);
    } else {
      MinAddHeap (&Total, B2.Heap[0]);
      MinDeleteHeap (&B2);
    }
  }
  while (B1.Size != 0) {
    MinAddHeap (&Total, B1.Heap[0]);
    MinDeleteHeap (&B1);
  }
  while (B2.Size != 0) {
    MinAddHeap (&Total, B2.Heap[0]);
    MinDeleteHeap (&B2);
  }
  HeapFree (&B1);
  HeapFree (&B2);
  //
  // Check the value is multiple of 4. if not is impossible to get right answer.
  //
  if (Total.Size % 4 != 0) {
    return -1;
  }
  //
  // Check the data is possible to get pair. If not, return -1 ASAP.
  //
  Match = true;
  HeapCreate (&Final,  Total.Size);
  while (Total.Size != 0) {
    Temp = Total.Heap[0];
    MinAddHeap (&Final, Total.Heap[0]);
    MinDeleteHeap (&Total);
    if (Temp != Total.Heap[0]) {
      Match = false;
      break;
    }
    MinAddHeap (&Final, Total.Heap[0]);
    MinDeleteHeap (&Total);
  }
  HeapFree (&Total);
  if (!Match) {
    HeapFree (&Final);
    return -1;
  }
  //
  // Calculate the minimum value.
  //
  Result = 0;
  LastIndex = Final.Size / 4;
  for (Index = 0; Index < LastIndex; Index++) {
    if (Final.Heap[0] <= Min * 2) {
      Result += Final.Heap[0];
    } else {
      Result += Min * 2;
    }
    MinDeleteHeap (&Final);
    MinDeleteHeap (&Final);
  }

  HeapFree (&Final);
  return Result;
}
#endif


typedef struct {
  int   *Heap;
  int   Size;
  int   Capacity;
} HEAP;

void MinAddHeap (HEAP  *Heap, int Num) {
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

void MinDeleteHeap (HEAP    *Heap) {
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

void HeapFree (HEAP  *Heap) {

  free (Heap->Heap);
  Heap->Heap = NULL;
}

typedef struct {
  int            Id;
  int            Cnt;
  UT_hash_handle hh;
} HASH_DATA;

HASH_DATA    *t;

HASH_DATA *FindValue (int Value) {
    HASH_DATA     *Data;
    HASH_FIND_INT(t, &Value, Data);
    return Data;
}


void AddValue (int Value, int Cnt) {
  HASH_DATA *Data;
  Data = FindValue(Value);
  if(Data == NULL){
     Data = (HASH_DATA *)malloc (sizeof(HASH_DATA));
     Data->Id  = Value;
     Data->Cnt = 0;
     HASH_ADD_INT(t, Id, Data);
  }
  Data->Cnt += Cnt;
}

void FreeHash (void) {
  HASH_DATA   *Data;
  HASH_DATA   *Temp;

  HASH_ITER(hh, t, Data, Temp) {
    HASH_DEL(t, Data);
    free(Data);
  }
}


//
// You have two fruit baskets containing n fruits each. You are given two 0-indexed integer arrays
// basket1 and basket2 representing the cost of fruit in each basket. You want to make both baskets
// equal. To do so, you can use the following operation as many times as you want:
//
// Chose two indices i and j, and swap the ith fruit of basket1 with the jth fruit of basket2.
// The cost of the swap is min(basket1[i],basket2[j]).
// Two baskets are considered equal if sorting them according to the fruit cost makes them exactly the same baskets.
//
// Return the minimum cost to make both the baskets equal or -1 if impossible.
//
// Constraints:
//
// basket1.length == basket2.length
// 1 <= basket1.length <= 10^5
// 1 <= basket1[i],basket2[i] <= 10^9
//
// Runtime  88    ms  Beats  -%
// Memory   34.92 MB  Beats  100.00%
//
long long minCost(int* basket1, int basket1Size, int* basket2, int basket2Size) {
  long long   Result;
  int         Min;
  int         Index;
  int         LastIndex;
  HASH_DATA   *Data;
  HASH_DATA   *Temp;
  HEAP        Total;

  t = NULL;
  for (Index = 0; Index < basket1Size; Index++) {
    AddValue (basket1[Index], 1);
  }
  for (Index = 0; Index < basket2Size; Index++) {
    AddValue (basket2[Index], -1);
  }

  Min = INT_MAX;
  HeapCreate (&Total, basket1Size);
  HASH_ITER(hh, t, Data, Temp) {
    if (Data->Cnt % 2 != 0) {
      return -1;
    }
    if (Min > Data->Id) {
      Min = Data->Id;
    }
    LastIndex = abs (Data->Cnt) / 2;
    for (Index = 0; Index < LastIndex; Index++) {
      MinAddHeap (&Total, Data->Id);
    }
  }
  LastIndex = Total.Size / 2;
  Result = 0;
  for (Index = 0; Index < LastIndex; Index++) {
    if (Total.Heap[0] <= Min * 2) {
      Result +=
 Total.Heap[0];
    } else {
      Result += Min * 2;
    }
    MinDeleteHeap (&Total);
  }
  FreeHash();
  HeapFree (&Total);
  return Result;
}



int
main (
  void
  )
{
  int          basket11[] = {4,2,2,2};
  int          basket12[] = {1,4,1,2};
  int          basket21[] = {2,3,4,1};
  int          basket22[] = {3,2,5,1};
  int          basket31[] = {3350,1104,2004,1577,1365,2088,2249,1948,2621,750,31,2004,1749,3365,3350,3843,3365,1656,3168,3106,2820,3557,1095,2446,573,2464,2172,1326,2712,467,1104,1446,1577,53,2492,2638,1200,2997,3454,2492,1926,1452,2712,446,2997,2820,750,2529,3847,656,272,3873,530,1749,1743,251,3847,31,251,515,2858,126,2491};
  int          basket32[] = {530,1920,2529,2317,1969,2317,1095,2249,2858,2636,3772,53,3106,2638,1267,1926,2882,515,3772,1969,3454,2446,656,2621,1365,1743,3557,1656,3447,446,1098,1446,467,2636,1088,1098,2882,1088,1326,644,3873,3843,3926,1920,2464,2088,205,1200,1267,272,925,925,2172,2491,3168,644,1452,573,1948,3926,205,126,3447};
  long long    Result;
  //
  // Example 1:
  //
  // Input: basket1 = [4,2,2,2], basket2 = [1,4,1,2]
  // Output: 1
  // Explanation: Swap index 1 of basket1 with index 0 of basket2, which has cost 1. Now basket1 = [4,1,2,2] and basket2 = [2,4,1,2]. Rearranging both the arrays makes them equal.
  // Example 2:
  //
  // Input: basket1 = [2,3,4,1], basket2 = [3,2,5,1]
  // Output: -1
  // Explanation: It can be shown that it is impossible to make both the baskets equal.
  //
  printf ("\n\n");

  Result = minCost (basket11, sizeof (basket11) / sizeof (int), basket12, sizeof (basket12) / sizeof (int));
  if (Result == 1) {
    printf ("The test reuslt is passed and the result is %lld\n", Result);
  } else {
    printf ("The test reuslt is failed and the expected result is %lld but the result is %lld\n", 1LL, Result);
  }

  Result = minCost (basket21, sizeof (basket21) / sizeof (int), basket22, sizeof (basket22) / sizeof (int));
  if (Result == -1) {
    printf ("The test reuslt is passed and the result is %lld\n", Result);
  } else {
    printf ("The test reuslt is failed and the expected result is %lld but the result is %lld\n", -1LL, Result);
  }
  Result = minCost (basket31, sizeof (basket31) / sizeof (int), basket32, sizeof (basket32) / sizeof (int));
  if (Result == 837) {
    printf ("The test reuslt is passed and the result is %lld\n", Result);
  } else {
    printf ("The test reuslt is failed and the expected result is %lld but the result is %lld\n", 837LL, Result);
  }

}