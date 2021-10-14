#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"


//
// Given an array of integers citations where citationsi is the number of citations a researcher
// received for their ith paper, return compute the researcher's h-index.
//
// According to the definition of h-index on Wikipedia: A scientist has an index h if h of their n
// papers have at least h citations each, and the other n-h papers have no more than h citations each.
//
// If there are several possible values for h, the maximum one is taken as the h-index.
//
// Input: citations = [3,0,6,1,5]
// Output: 3
// Explanation: [3,0,6,1,5] means the researcher has 5 papers in total and each of them had received
// 3, 0, 6, 1, 5 citations respectively.
// Since the researcher has 3 papers with at least 3 citations each and the remaining two with no more
// than 3 citations each, their h-index is 3.
//
// Input: citations = [1,3,1]
// Output: 1
//
// Runtime: 0 ms
// Memory Usage: 6.1 MB
//
int hIndex(int* citations, int citationsSize){
  int   *Dp;
  int   Count;
  int   Index;

  Dp = calloc (citationsSize + 1, sizeof (int));

  //
  // Fill the count of number which is larger than or equal to the index.
  //
  for (Index = 0; Index < citationsSize; Index++) {
    if (citations[Index] > citationsSize) {
      Dp[citationsSize]++;
    } else {
      Dp[citations[Index]]++;
    }
  }

  //
  // Get the h-index from high to low.
  //
  Count = 0;
  for (Index = citationsSize; Index >= 0; Index--) {
    Count += Dp[Index];
    if (Count >= Index) {
      return Index;
    }
  }

  return 0;
}


int
main (
  void
  )
{
  int Nums1[5] = {3,0,6,1,5};
  int Nums2[3] = {1,3,1};

  printf ("The hIndex is %d\n", hIndex(Nums1, 5));
  printf ("The hIndex is %d\n", hIndex(Nums2, 3));
}



