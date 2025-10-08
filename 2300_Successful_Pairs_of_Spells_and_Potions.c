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

int cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}

#if 0
bool IsValid (long long a, long long b, long long c) {
  if (a * b >= c) {
    return true;
  }
  return false;
}
//
// You are given two positive integer arrays spells and potions, of length n and m respectively, where spells[i] represents the strength
// of the ith spell and potions[j] represents the strength of the jth potion.
//
// You are also given an integer success. A spell and potion pair is considered successful if the product of their strengths is at least
// success.
//
// Return an integer array pairs of length n where pairs[i] is the number of potions that will form a successful pair with the ith spell.
//
// Constraints:
//
// n == spells.length
// m == potions.length
// 1 <= n, m <= 10^5
// 1 <= spells[i], potions[i] <= 10^5
// 1 <= success <= 10^10
//
// Runtime  75    ms  Beats  6.52%
// Memory   70.03 MB  Beats  41.30%
//
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* successfulPairs(int* spells, int spellsSize, int* potions, int potionsSize, long long success, int* returnSize) {
  int  Left;
  int  Right;
  int  Mid;
  int  *Res;

  //
  // Sort potions and use binary to calcualte every result.
  //
  qsort(potions, potionsSize, sizeof(int), cmp);
  Res = malloc (spellsSize * sizeof (int));
  *returnSize = spellsSize;

  for (int i = 0; i < spellsSize; i++) {
    Left  = 0;
    Right = potionsSize - 1;
    while (Left <= Right) {
      Mid = Right - (Right - Left) / 2;
      if (IsValid (potions[Mid], spells[i], success)) {
        Right = Mid - 1;
      } else {
        Left = Mid + 1;
      }
    }
    Res[i] = potionsSize - Left;
  }
  return Res;
}
#endif

//
// You are given two positive integer arrays spells and potions, of length n and m respectively, where spells[i] represents the strength
// of the ith spell and potions[j] represents the strength of the jth potion.
//
// You are also given an integer success. A spell and potion pair is considered successful if the product of their strengths is at least
// success.
//
// Return an integer array pairs of length n where pairs[i] is the number of potions that will form a successful pair with the ith spell.
//
// Constraints:
//
// n == spells.length
// m == potions.length
// 1 <= n, m <= 10^5
// 1 <= spells[i], potions[i] <= 10^5
// 1 <= success <= 10^10
//
// Runtime 55    ms  Beats  58.70%
// Memory  69.98 MB  Beats  71.74%
//
/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* successfulPairs(int* spells, int spellsSize, int* potions, int potionsSize, long long success, int* returnSize) {
  int         Left;
  int         Right;
  int         Mid;
  int         *Res;
  long long   MatchValue;

  //
  // Sort potions and use binary to calcualte every result.
  // To improve performance, divide the value to get match value first.
  // If so, we need calcualte the value every loop.
  //
  qsort(potions, potionsSize, sizeof(int), cmp);
  Res = malloc (spellsSize * sizeof (int));
  *returnSize = spellsSize;

  for (int i = 0; i < spellsSize; i++) {
    Left  = 0;
    Right = potionsSize - 1;
    MatchValue = (success + spells[i] - 1) / spells[i];
    while (Left <= Right) {
      Mid = Right - (Right - Left) / 2;
      if (MatchValue <= potions[Mid]) {
        Right = Mid - 1;
      } else {
        Left = Mid + 1;
      }
    }
    Res[i] = potionsSize - Left;
  }
  return Res;
}

bool IsMatch (int *R1, int *R2, int Size) {

  for (int i = 0; i < Size; i++) {
    if (R1[i] != R2[i]) {
      return false;
    }
  }
  return true;
}

int
main (
  void
  )
{
  int  *Result;
  int  ResSize;
  int  spell1[] = {5,1,3};
  int  spell2[] = {3,1,2};
  int  potions1[] = {1,2,3,4,5};
  int  potions2[] = {8,5,8};
  int  res1[] = {4,0,3};
  int  res2[] = {2,0,2};



  //
  // Example 1:
  //
  // Input: spells = [5,1,3], potions = [1,2,3,4,5], success = 7
  // Output: [4,0,3]
  // Explanation:
  // - 0th spell: 5 * [1,2,3,4,5] = [5,10,15,20,25]. 4 pairs are successful.
  // - 1st spell: 1 * [1,2,3,4,5] = [1,2,3,4,5]. 0 pairs are successful.
  // - 2nd spell: 3 * [1,2,3,4,5] = [3,6,9,12,15]. 3 pairs are successful.
  // Thus, [4,0,3] is returned.
  // Example 2:
  //
  // Input: spells = [3,1,2], potions = [8,5,8], success = 16
  // Output: [2,0,2]
  // Explanation:
  // - 0th spell: 3 * [8,5,8] = [24,15,24]. 2 pairs are successful.
  // - 1st spell: 1 * [8,5,8] = [8,5,8]. 0 pairs are successful.
  // - 2nd spell: 2 * [8,5,8] = [16,10,16]. 2 pairs are successful.
  // Thus, [2,0,2] is returned.
  //
  printf ("\n\n");
  Result = successfulPairs (spell1, sizeof (spell1) / sizeof (int), potions1, sizeof (potions1) / sizeof (int), 7, &ResSize);
  if (ResSize == 3 && IsMatch (Result, res1, ResSize)) {
    printf ("The test reuslt is passed and the result is..\n");
    PrintArray (Result, ResSize);
  } else {
    printf ("The test reuslt is failed and the expected result is..\n");
    PrintArray (res1, sizeof (res1) / sizeof (int));
    printf ("But the result is..\n");
    PrintArray (Result, ResSize);
  }

  Result = successfulPairs (spell2, sizeof (spell2) / sizeof (int), potions2, sizeof (potions2) / sizeof (int), 16, &ResSize);
  if (ResSize == 3 && IsMatch (Result, res2, ResSize)) {
    printf ("The test reuslt is passed and the result is..\n");
    PrintArray (Result, ResSize);
  } else {
    printf ("The test reuslt is failed and the expected result is..\n");
    PrintArray (res2, sizeof (res2) / sizeof (int));
    printf ("But the result is..\n");
    PrintArray (Result, ResSize);
  }


  return 0;
}