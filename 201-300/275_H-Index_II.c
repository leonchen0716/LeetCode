#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

//
// Given an array of integers citations where citations[i] is the number of citations a researcher
// received for their ith paper and citations is sorted in an ascending order, return compute
// the researcher's h-index.
//
// According to the definition of h-index on Wikipedia: A scientist has an index h if h of
// their n papers have at least h citations each, and the other n-h papers have no more than
// h citations each.
//
// If there are several possible values for h, the maximum
// one is taken as the h-index.
//
// You must write an algorithm that runs in logarithmic time.
//
// Input: citations = [0,1,3,5,6]
// Output: 3
// Explanation: [0,1,3,5,6] means the researcher has 5 papers in total and each of them had received 0, 1, 3, 5, 6 citations respectively.
// Since the researcher has 3 papers with at least 3 citations each and the remaining two with no more than 3 citations each, their h-index is 3.
//
// Input: citations = [1,2,100]
// Output: 2
// Runtime: 16 ms
// Memory Usage: 9.6 MB
//
int hIndex(int* citations, int citationsSize){

  if (citationsSize < 50) {

    int  Count;
    int  Publish;
    int  Index;

    Count = 0;
    Publish = citationsSize;
    Index = citationsSize - 1;
    while (Index >= 0) {
      while (citations[Index] >= Publish) {
        Count++;
        if (Count >= Publish) {
          return Publish;
        }
        Index--;
      }
      Publish--;
      if (Count >= Publish) {
        return Publish;
      }
    }
  } else {
    int left = 0;
    int right = citationsSize;

    while (left < right){
        int mid = (left+right) / 2;
//        printf ("left is %d, right is %d and mid is %d, h is %d\n",left,  right, mid, cSize - mid);
        int h = citationsSize -mid;
        if(citations[mid] >= h){
            right =mid;
        }else{
            left=mid+1;
        }
    }
    return citationsSize-right;
  }
  return 0;
}

int hIndex2(int* citations, int citationsSize){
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


int hIndex3(int* c, int cSize){
    int left = 0;
    int right = cSize;

    while (left < right){
        int mid = (left+right) / 2;
//        printf ("left is %d, right is %d and mid is %d, h is %d\n",left,  right, mid, cSize - mid);
        int h = cSize -mid;
        if(c[mid] >= h){
            right =mid;
        }else{
            left=mid+1;
        }
    }
    return cSize-right;
}

int
main (
  void
  )
{
  int Nums1[5] = {0,1,3,5,6};
  int Nums2[3] = {1,2,100};
  int Nums3[3] = {0,0,0};
  int Nums4[1] = {1};
  int Nums5[7] = {1, 2, 3, 5, 7, 9, 13};

  printf ("The hIndex is %d\n", hIndex(Nums5, 7));
  printf ("The hIndex is %d\n", hIndex2(Nums5, 7));
  printf ("The hIndex is %d\n", hIndex3(Nums5, 7));

  printf ("The hIndex is %d\n", hIndex2(Nums1, 5));
  printf ("The hIndex is %d\n", hIndex2(Nums2, 3));
  printf ("The hIndex is %d\n", hIndex2(Nums3, 3));
  printf ("The hIndex is %d\n", hIndex2(Nums4, 1));

  printf ("The hIndex is %d\n", hIndex(Nums1, 5));
  printf ("The hIndex is %d\n", hIndex(Nums2, 3));
  printf ("The hIndex is %d\n", hIndex(Nums3, 3));
  printf ("The hIndex is %d\n", hIndex(Nums4, 1));
}



