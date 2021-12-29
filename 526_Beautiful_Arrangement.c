#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"

void DfsHelper (int n, int *Map, int *Count, int Num, int UsedCount) {
  int  Index;

  if (Num % UsedCount == 0 || UsedCount % Num == 0) {
    if (UsedCount == n) {
       (*Count)++;
       return;
    }
    Map[Num] = 1;

    for (Index = 1; Index <= n; Index++) {
      if (Map[Index] != 1) {
        DfsHelper (n, Map, Count, Index, UsedCount + 1);
      }
    }
    Map[Num] = 0;

  }
}

//
// Suppose you have n integers labeled 1 through n. A permutation of those n integers
// perm (1-indexed) is considered a beautiful arrangement if for every i (1 <= i <= n),
//   either of the following is true:
//
// perm[i] is divisible by i.
// i is divisible by perm[i].
// Given an integer n, return the number of the beautiful arrangements that you can construct.
//
int countArrangement(int n){
  int  Map[16] = {0};
  int  Count;
  int  Index;

  Count = 0;
  for (Index = 1; Index <= n; Index++) {
    DfsHelper (n, Map, &Count, Index, 1);
  }

  return Count;
}
//
// Example 1:
//
// Input: n = 2
// Output: 2
// Explanation:
// The first beautiful arrangement is [1,2]:
//     - perm[1] = 1 is divisible by i = 1
//     - perm[2] = 2 is divisible by i = 2
// The second beautiful arrangement is [2,1]:
//     - perm[1] = 2 is divisible by i = 1
//     - i = 2 is divisible by perm[2] = 1
// Example 2:
//
// Input: n = 1
// Output: 1
//
void
main (
  void
  )
{
 //{1, 2, 3, 8, 10, 36, 41, 132, 250, 700, 750, 4010, 4237, 10680, 24679};

  int Index;

  for (Index = 1; Index <= 15; Index++) {
    printf ("countArrangement is %d\n", countArrangement (Index));
  }

}



