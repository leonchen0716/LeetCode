#include <stdio.h>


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