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
//
//#define MAX_SIZE 400007
//
//int segTree[MAX_SIZE];
//int* baskets;
//
//int max(int a, int b) { return a > b ? a : b; }
//
//void build(int p, int l, int r) {
//    if (l == r) {
//        segTree[p] = baskets[l];
//        return;
//    }
//    int mid = (l + r) >> 1;
//    build(p << 1, l, mid);
//    build(p << 1 | 1, mid + 1, r);
//    segTree[p] = max(segTree[p << 1], segTree[p << 1 | 1]);
//}
//
//int query(int p, int l, int r, int ql, int qr) {
//    if (ql > r || qr < l) {
//        return INT_MIN;
//    }
//    if (ql <= l && r <= qr) {
//        return segTree[p];
//    }
//    int mid = (l + r) >> 1;
//    return max(query(p << 1, l, mid, ql, qr),
//               query(p << 1 | 1, mid + 1, r, ql, qr));
//}
//
//void update(int p, int l, int r, int pos, int val) {
//    if (l == r) {
//        segTree[p] = val;
//        return;
//    }
//    int mid = (l + r) >> 1;
//    if (pos <= mid) {
//        update(p << 1, l, mid, pos, val);
//    } else {
//        update(p << 1 | 1, mid + 1, r, pos, val);
//    }
//    segTree[p] = max(segTree[p << 1], segTree[p << 1 | 1]);
//}
//
//int numOfUnplacedFruits(int* fruits, int fruitsSize, int* basketsArr,
//                        int basketsSize) {
//    baskets = basketsArr;
//    int m = basketsSize;
//    int count = 0;
//    if (m == 0) {
//        return fruitsSize;
//    }
//    for (int i = 0; i < MAX_SIZE; i++) {
//        segTree[i] = INT_MIN;
//    }
//    build(1, 0, m - 1);
//    for (int i = 0; i < fruitsSize; i++) {
//        int l = 0, r = m - 1, res = -1;
//        while (l <= r) {
//            int mid = (l + r) >> 1;
//            if (query(1, 0, m - 1, 0, mid) >= fruits[i]) {
//                res = mid;
//                r = mid - 1;
//            } else {
//                l = mid + 1;
//            }
//        }
//        if (res != -1 && baskets[res] >= fruits[i]) {
//            update(1, 0, m - 1, res, INT_MIN);
//        } else {
//            count++;
//        }
//    }
//    return count;
//}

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

  return 0;
}