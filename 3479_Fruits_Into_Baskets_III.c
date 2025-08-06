#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"


void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}
#if 0
//
// You are given two arrays of integers, fruits and baskets, each of length n, where fruits[i] represents
// the quantity of the ith type of fruit, and baskets[j] represents the capacity of the jth basket.
//
// From left to right, place the fruits according to these rules:
//
// Each fruit type must be placed in the leftmost available basket with a capacity greater than or equal to
// the quantity of that fruit type.
// Each basket can hold only one type of fruit.
// If a fruit type cannot be placed in any basket, it remains unplaced.
// Return the number of fruit types that remain unplaced after all possible allocations are made.
//
// Constraints:
//
// n == fruits.length == baskets.length
// 1 <= n <= 10^5
// 1 <= fruits[i], baskets[i] <= 10^9
//
// Runtime  440   ms  Beats  44.44%
// Memory   21.94 MB  Beats  66.67%
//
//
int numOfUnplacedFruits(int* fruits, int fruitsSize, int* baskets, int basketsSize) {
  //
  // Using Square Root Decomposition to speed up. but still TLE at case 737
  //
  int   BlockSize;
  int   BlockCnt;
  int   BasIndex;
  int   BloIndex;
  int   BasEnd;
  int   FIndex;
  int   Index;
  int   Cnt;
  int   *Record;
  bool  Found;

  BlockSize = (int)sqrt (fruitsSize);
  BlockCnt = (fruitsSize + BlockSize - 1) / BlockSize;
  Record = calloc (BlockCnt, sizeof (int));
  for (Index = 0; Index < basketsSize; Index++) {
    BloIndex = Index / BlockSize;
    if (Record[BloIndex] < baskets[Index]) {
      Record[BloIndex] = baskets[Index];
    }
  }

  Cnt = fruitsSize;
  for (FIndex = 0; FIndex < fruitsSize; FIndex++) {
    Found = false;
    for (BloIndex = 0; BloIndex < BlockCnt; BloIndex++) {
      if (Record[BloIndex] < fruits[FIndex]) {
        continue;
      }
      BasEnd = (BloIndex + 1) * BlockSize;
      if (BasEnd > fruitsSize) {
        BasEnd = fruitsSize;
      }
      Record[BloIndex] = 0;
      for (BasIndex = BloIndex * BlockSize; BasIndex < BasEnd; BasIndex++) {
        if (!Found && baskets[BasIndex] >= fruits[FIndex]) {
          Cnt--;
          baskets[BasIndex] = 0;
          Found = true;
        }
        if (Record[BloIndex] < baskets[BasIndex]) {
          Record[BloIndex] = baskets[BasIndex];
        }
      }

      if (Found) {
        break;
      }
    }
  }
  return Cnt;

#if 0
  int   BIndex;
  int   FIndex;
  int   Cnt ;

  //
  // Original method is TLE. at case 734
  //
  Cnt = fruitsSize;
  for (FIndex = 0; FIndex < fruitsSize; FIndex++) {
    for (BIndex = 0; BIndex < basketsSize; BIndex++) {
      if (baskets[BIndex] >= fruits[FIndex]) {
        Cnt--;
        baskets[BIndex] = 0;
        break;
      }
    }
  }
  return Cnt;
#endif
}
#endif

#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))

typedef struct {
  int  Size;
  int  *Nums;
} NUM_ARRAY;


int GetNumArraySize (int n) {
  int index = 0;
  int Cnt = 0;

  while (n > 1) {
    n >>= 1;
    index++;
    Cnt++;
  }
  return Cnt == 0 ? 1 << index : 1 << (index + 1);
}

void numArrayUpdate(NUM_ARRAY* obj, int index, int val) {
  int  Left;
  int  Right;

  index += obj->Size;
  obj->Nums[index] = val;

  while (index > 1) {
    index /= 2;
    obj->Nums[index] = MAX (obj->Nums[index * 2], obj->Nums[index * 2 + 1]);
  }
}

NUM_ARRAY* numArrayCreate(int* nums, int numsSize) {
  NUM_ARRAY   *Array;
  int        Index;
  //
  // Build segment tree.
  //
  Array = (NUM_ARRAY *)malloc (sizeof (NUM_ARRAY));

  Array->Size = GetNumArraySize (numsSize);

  Array->Nums = (int *)calloc (Array->Size * 2, sizeof (int));
  for (Index = Array->Size; Index < Array->Size + numsSize; Index++) {
    Array->Nums[Index] = nums[Index - Array->Size];
    numArrayUpdate (Array, Index - Array->Size, nums[Index - Array->Size]);
  }

  return Array;
}

int Find (NUM_ARRAY* obj, int val) {
  int   Index;

  if (obj->Nums[1] < val) {
    return -1;
  }
  Index = 1;
  while (Index < obj->Size) {
    if (obj->Nums[Index * 2] >= val) {
      Index = Index * 2;
    } else {
      Index = Index * 2 + 1;
    }
  }

  return Index - obj->Size;
}
//
// You are given two arrays of integers, fruits and baskets, each of length n, where fruits[i] represents
// the quantity of the ith type of fruit, and baskets[j] represents the capacity of the jth basket.
//
// From left to right, place the fruits according to these rules:
//
// Each fruit type must be placed in the leftmost available basket with a capacity greater than or equal to
// the quantity of that fruit type.
// Each basket can hold only one type of fruit.
// If a fruit type cannot be placed in any basket, it remains unplaced.
// Return the number of fruit types that remain unplaced after all possible allocations are made.
//
// Constraints:
//
// n == fruits.length == baskets.length
// 1 <= n <= 10^5
// 1 <= fruits[i], baskets[i] <= 10^9
//
// Runtime  67    ms  Beats  88.89%
// Memory   29.26 MB  Beats  11.11%
//
//
int numOfUnplacedFruits(int* fruits, int fruitsSize, int* baskets, int basketsSize) {
  //
  // Refer to https://leetcode.com/problems/fruits-into-baskets-iii/solutions/6515885/easy-to-understand-segment-tree-solution/?envType=daily-question&envId=2025-08-06
  // using binary search + segment tree to implement solution.
  // Time Complex: O (n * log n).
  //
  NUM_ARRAY   *NumArray;
  int         Res;
  int         FIndex;
  int         Index;

  NumArray = numArrayCreate (baskets, basketsSize);
  Res = 0;
  //
  //  Using basket [] = {3,5,4} as example to build segment tree
  //
  //                    1 (5)
  //                    |
  //             |---------------|
  //             2(5)            3(4)
  //        |----|----|     |----|----|
  //        4(3)      5(5)  6(4)      7(0) not use
  //
  for (FIndex = 0; FIndex < fruitsSize; FIndex++) {
    Index = Find (NumArray, fruits[FIndex]);
    if (Index == -1) {
      Res++;
    } else {
      numArrayUpdate (NumArray, Index, -1);
    }
  }

  return Res;

}



int
main (
  void
  )
{
  int  fruits1[]  = {4,2,5};
  int  baskets1[] = {3,5,4};
  int  fruits2[]  = {3,6,1};
  int  baskets2[] = {6,4,7};
  int  fruits3[]  = {55,100,10,88};
  int  baskets3[] = {34,20,10,74};
  int  fruits4[]  = {2,16,53,100,61};
  int  baskets4[] = {46,7,78,30,30};
  int  Result;
  //
  // Example 1:
  //
  // Input: fruits = [4,2,5], baskets = [3,5,4]
  //
  // Output: 1
  //
  // Explanation:
  //
  // fruits[0] = 4 is placed in baskets[1] = 5.
  // fruits[1] = 2 is placed in baskets[0] = 3.
  // fruits[2] = 5 cannot be placed in baskets[2] = 4.
  // Since one fruit type remains unplaced, we return 1.
  //
  // Example 2:
  //
  // Input: fruits = [3,6,1], baskets = [6,4,7]
  //
  // Output: 0
  //
  // Explanation:
  //
  // fruits[0] = 3 is placed in baskets[0] = 6.
  // fruits[1] = 6 cannot be placed in baskets[1] = 4 (insufficient capacity) but can be placed in the next available basket, baskets[2] = 7.
  // fruits[2] = 1 is placed in baskets[1] = 4.
  // Since all fruits are successfully placed, we return 0.
  //
  printf ("\n\n");




  Result = numOfUnplacedFruits (fruits1, sizeof (fruits1) / sizeof (int), baskets1, sizeof (baskets1) / sizeof (int));
  if (Result == 1) {
    printf ("The test reuslt is passed and the result is %d.\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 1, Result);
  }

  Result = numOfUnplacedFruits (fruits2, sizeof (fruits2) / sizeof (int), baskets2, sizeof (baskets2) / sizeof (int));
  if (Result == 0) {
    printf ("The test reuslt is passed and the result is %d.\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 0, Result);
  }

  Result = numOfUnplacedFruits (fruits3, sizeof (fruits3) / sizeof (int), baskets3, sizeof (baskets3) / sizeof (int));
  if (Result == 2) {
    printf ("The test reuslt is passed and the result is %d.\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 2, Result);
  }

  Result = numOfUnplacedFruits (fruits4, sizeof (fruits4) / sizeof (int), baskets4, sizeof (baskets4) / sizeof (int));
  if (Result == 3) {
    printf ("The test reuslt is passed and the result is %d.\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 3, Result);
  }

  return 0;
}