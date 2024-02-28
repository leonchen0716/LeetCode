#include <stdio.h>
#include <stdlib.h>
#if 0
double findMedianSortedArrays(int* nums1, int nums1Size, int* nums2, int nums2Size){

  int TotalNum;
  int TwoValue = 0;
  int StartIndex;
  int Index;
  int Nums1Index;
  int Nums2Index;
  int WhichList;
  int CurrentValue;


  TotalNum = nums1Size + nums2Size;
  if (TotalNum == 0) {
    return (float) 0;
  }
  if (TotalNum == 1) {
    return nums1Size == 1 ? (float) nums1[0] : (float) nums2[0];
  }
  TwoValue = TotalNum % 2 == 0 ? 1 : 0;
  StartIndex = TotalNum / 2;
  Nums1Index = 0;
  Nums2Index = 0;
  WhichList = 0;
  if (TwoValue == 0) {
    StartIndex++;
  }

  for (Index = 0; Index < StartIndex; Index++) {
    if (Nums1Index < nums1Size && Nums2Index < nums2Size ) {
      if (nums1 [Nums1Index] < nums2 [Nums2Index]) {
        Nums1Index++;
        WhichList = 1;

      } else {
        Nums2Index++;
        WhichList = 2;
      }
    } else if (Nums1Index < nums1Size) {
      WhichList = 1;
      Nums1Index++;
    } else if (Nums2Index < nums2Size) {
      Nums2Index++;
      WhichList = 2;
    }
  }
  CurrentValue = WhichList == 1 ? nums1 [Nums1Index - 1] : nums2 [Nums2Index - 1];
  if (TwoValue == 0) {
    return CurrentValue;
  }
  if (Nums1Index < nums1Size && Nums2Index < nums2Size ) {
    if (nums1 [Nums1Index] < nums2 [Nums2Index]) {
      return ((float)CurrentValue + (float)nums1 [Nums1Index]) / 2;
    } else {
      return ((float)CurrentValue + (float)nums2 [Nums2Index]) / 2;
    }
  } else if (Nums1Index < nums1Size) {
    return ((float)CurrentValue + (float)nums1 [Nums1Index]) / 2;
  } else {
    return ((float)CurrentValue + (float)nums2 [Nums2Index]) / 2;
  }
}
#endif
#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
#define MIN(X, Y) (((X) < (Y)) ? (X) : (Y))
//
// Given two sorted arrays nums1 and nums2 of size m and n respectively, return the median of the two sorted arrays.
// The overall run time complexity should be O(log (m+n)).
//
double findMedianSortedArrays(int* nums1, int nums1Size, int* nums2, int nums2Size){
  //
  //  The runtime compexity should be O(log (m+n)) so we need use binary search to implement this.
  //  refer to (https://www.youtube.com/watch?v=LPFhl65R7ww). it provide great explaination
  //  1. make sure nums1Size <= nums2Size to improve performance.
  //  2. Partition1 is (Start + End) / 2 (start = 0 and end = nums1Size). Partition2 is (nums1Size + nums2Size + 1) / 2 - Partion1
  //     In both of 2 cases:
  //     <1>. (Partion1 + Partion2) % 2 == 1, the median in the left side. it is max (nums1[Partion1 - 1], nums2[Partion2 -1])
  //     <2>. (Partion1 + Partion2) % 2 == 0, the median is the Avg (max (nums1[Partion1 - 1], nums2[Partion2 -1]), min (nums1[Partion1], nums2[Partion2])
  //  3. if found the pattern nums1[Partion1] >= nums2[Partion2 -1] &&  nums2[Partion2] >= nums1[Partion1 -1]. it indicates we found the result.
  //     if nums1[Partion1 -1] > nums2[Partion2], it indicates we are too far on right, move to left.
  //     otherwise, we are too far on left move to right.
  //     if left side is empty, the value is INT_MIN, if right side is empty, the value is INT_MAX.
  //
  int  Low;
  int  High;
  int  Partition1;
  int  Partition2;
  int  MaxLeft1;
  int  MinRight1;
  int  MaxLeft2;
  int  MinRight2;


  if (nums1Size >  nums2Size) {
    return findMedianSortedArrays (nums2, nums2Size, nums1, nums1Size);
  }

  Low  = 0;
  High = nums1Size;
  while (Low <= High) {
    Partition1 = (Low + High) / 2;
    Partition2 = (nums1Size + nums2Size + 1) / 2 - Partition1;
    MaxLeft1  = Partition1 > 0         ? nums1[Partition1 - 1] : INT_MIN;
    MinRight1 = Partition1 < nums1Size ? nums1[Partition1]     : INT_MAX;
    MaxLeft2  = Partition2 > 0         ? nums2[Partition2 - 1] : INT_MIN;
    MinRight2 = Partition2 < nums2Size ? nums2[Partition2]     : INT_MAX;
    if (MaxLeft1 <= MinRight2 && MaxLeft2 <= MinRight1) {
      //
      // Found median. exit the loop to return median.
      //
      break;
    } else if (MaxLeft1 > MinRight2){
      //
      // Too far on right so move the left
      //
      High = Partition1 - 1;
    } else {
      //
      // Too far on left so move the right
      //
      Low = Partition1 + 1;
    }

  }
  if ((nums1Size + nums2Size) % 2 == 1) {
    return MAX (MaxLeft1, MaxLeft2);
  } else {
    return ((float) MAX (MaxLeft1, MaxLeft2) + (float) MIN (MinRight1, MinRight2)) / 2;
  }
}


int
main (
  void
  )
{
  int nums1[2] = {1,2};
  int nums2[2] = {3, 4};
  int nums3[2] = {1,3};
  int nums4[1] = {2};
  int nums5[2] = {0,0};
  int nums6[2] = {0,0};

  printf ("The value is %f\n", findMedianSortedArrays (nums1, 2, nums2, 2));
  printf ("The value2 is %f\n", findMedianSortedArrays (nums3, 2, nums4, 1));
  printf ("The value2 is %f\n", findMedianSortedArrays (nums5, 2, nums6, 1));
  return 0;
}