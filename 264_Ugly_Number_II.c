#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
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
// An ugly number is a positive integer whose prime factors are limited to 2, 3, and 5.
//
// Given an integer n, return the nth ugly number.
//
// Input: n = 10
// Output: 12
// Explanation: [1, 2, 3, 4, 5, 6, 8, 9, 10, 12] is the sequence of the first 10 ugly numbers.
//
// Input: n = 1
// Output: 1
// Explanation: 1 has no prime factors, therefore all of its prime factors are limited to 2, 3, and 5.
//
// Runtime: 4 ms
// Memory Usage: 7.1 MB
//
int nthUglyNumber(int n){
  int *Record;
  int Count;
  int Factor2;
  int Factor3;
  int Factor5;
  int Index2;
  int Index3;
  int Index5;
  int Min;
  int Result;

  Record = (int *)malloc (n * sizeof (int));
  Count = 0;
  Record[Count++] = 1;
  //
  // Try to add next min ugly number to list
  // 1. 2, 3, 5. min is 2 so add 2 to array become 2. (array becomes [1, 2])
  //    because is chosen from 2. so factor 2 need to become 2 * 2 = 4.
  // 2. 4, 3, 5. min is 3 so add 3 to array become 3. (array becomes [1, 2, 3])
  //    because is chosen from 3. so factor 3 need to become 2 * 3 = 6.
  // 3. 4, 6, 5. min is 4 so add 4 to array become 4. (array becomes [1, 2, 3, 4])
  //    because is chosen from 2. so factor 2 need to become 3 * 2 = 6.
  // 4. 6, 6 , 5 min is 5 so add 4 to array become 4. (array becomes [1, 2, 3, 4, 5])
  //    because is chosen from 5. so factor 4 need to become 2 * 5 = 10.
  // 5. 6, 6 , 10 min is 6 so add 6 to array become 6. (array becomes [1, 2, 3, 4, 5, 6])
  //    because is chosen from 2 and 3. so factor 2 need to become 4 * 2 = 8.
  //    factor 3 need to become 3 * 3 = 9 (need handle multipel min case.
  //
  Factor2 = 2;
  Factor3 = 3;
  Factor5 = 5;
  Index2  = 0;
  Index3  = 0;
  Index5  = 0;
  while (Count < n) {
    Min = Factor2 < Factor3 ? Factor2 : Factor3;
    if (Min > Factor5) {
      Min = Factor5;
    }
    Record[Count++] = Min;

    if (Min == Factor2) {
      Factor2 = 2 * Record[++Index2];
    }
    if (Min == Factor3) {
      Factor3 = 3 * Record[++Index3];
    }
    if (Min == Factor5) {
      Factor5 = 5 * Record[++Index5];
    }
  }

  Result = Record[n - 1];
  free (Record);
  return Result;
}


int
main (
  void
  )
{
  printf ("Is nthUglyNumber ? %d\n", nthUglyNumber(10));
  printf ("Is nthUglyNumber ? %d\n", nthUglyNumber(1));
  printf ("Is nthUglyNumber ? %d\n", nthUglyNumber(300));

}



