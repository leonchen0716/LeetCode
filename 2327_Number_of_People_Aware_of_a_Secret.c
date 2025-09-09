#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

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

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

int BitCount (long long Value) {
  int   Cnt;

  Cnt = 0;
  while (Value != 0) {
    if ((Value & 1) != 0) {
      Cnt++;
    }
    Value >>= 1;
  }
  return Cnt;
}

#define MODULO 1000000007

//
// You are given an integer delay, which means that each person will share the secret with a new person every day,
// starting from delay days after discovering the secret. You are also given an integer forget, which means that each person
// will forget the secret forget days after discovering it. A person cannot share the secret on the same day they forgot it,
// or on any day afterwards.
//
// Given an integer n, return the number of people who know the secret at the end of day n. Since the answer may be very large,
// return it modulo 109 + 7.
//
// Constraints:
//
// 2 <= n <= 1000
// 1 <= delay < forget <= n
//
// Runtime  18   ms  Beats  -%
// Memory   8.60 MB  Beats  55.56%
//
//
int peopleAwareOfSecret(int n, int delay, int forget) {
#if 0
  int  *Record;
  int  Sum;

  Record = calloc ((n + 1), sizeof (int));
  Record[1] = 1;
  for (int i = delay + 1; i <= n; i++) {
    for (int j = i - delay; j >= 1 && j > i - forget; j--) {
      Record[i] += Record[j];
      Record[i] %= MODULO;
    }
  }
  PrintArray (Record, n + 1);
  Sum = 0;
  for (int i = n; i >= 1 && i > n - forget; i--) {
    Sum += Record[i];
    Sum %= MODULO;
  }
  free (Record);
  return Sum;
#endif
#if 1
  //
  //Runtime  0    ms  Beats  100.00%
  //Memory   8.57 MB  Beats  55.56%
  //
  int   *Record;
  int   Sum;
  int   Share;
  //
  // Not only using DP to calcualte the result.
  // Using sliding window to reduce redundant calcuation.
  //
  Record = calloc ((n + 1), sizeof (long long));
  Record[1] = 1;
  Share = 0;
  for (int i = delay + 1; i <= n; i++) {
    Record[i] = Share;
    if (i - forget >= 1) {
      Record[i] -= Record[i - forget];
    }
    Record[i] += Record[i - delay];
    Record[i] %= MODULO;
    Record[i] = (Record[i] + MODULO) % MODULO;
    Share = Record[i];
  }
  Sum = 0;
  for (int i = n; i >= 1 && i > n - forget; i--) {
    Sum += Record[i];
    Sum %= MODULO;
  }
  free (Record);
  return (int)Sum;
#endif
}
int
main (
  void
  )
{
  int  Result;
  //
  //Example 1:
  //
  //Input: n = 6, delay = 2, forget = 4
  //Output: 5
  //Explanation:
  //Day 1: Suppose the first person is named A. (1 person)
  //Day 2: A is the only person who knows the secret. (1 person)
  //Day 3: A shares the secret with a new person, B. (2 people)
  //Day 4: A shares the secret with a new person, C. (3 people)
  //Day 5: A forgets the secret, and B shares the secret with a new person, D. (3 people)
  //Day 6: B shares the secret with E, and C shares the secret with F. (5 people)
  //Example 2:
  //
  //Input: n = 4, delay = 1, forget = 3
  //Output: 6
  //Explanation:
  //Day 1: The first person is named A. (1 person)
  //Day 2: A shares the secret with B. (2 people)
  //Day 3: A and B share the secret with 2 new people, C and D. (4 people)
  //Day 4: A forgets the secret. B, C, and D share the secret with 3 new people. (6 people)
  //
  printf ("\n\n");

  Result = peopleAwareOfSecret (6, 2, 4);
  if (Result  == 5) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 5, Result);
  }

  Result = peopleAwareOfSecret (4, 1, 3);
  if (Result  == 6) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 6, Result);
  }

  Result = peopleAwareOfSecret (289, 7, 23);
  if (Result  == 790409951) {
    printf ("The test reuslt is passed and the result is %d\n", Result);
  } else {
    printf ("The test reuslt is failed. The expected result is %d but the result is %d\n", 790409951, Result);
  }
  return 0;
}