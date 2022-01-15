#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define SWAP(x, y) \
    int tmp = x;\
    x = y;\
    y = tmp;

int cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}
//
// First version of the solution.
//
//void nextPermutation(int* nums, int numsSize){
//  int Index;
//  int Index1;
//  int LatestMaxValue;
//  int LatestMaxIndex;
//
//
//  if (nums == NULL || numsSize == 1) {
//    return;
//  }
//  //
//  // From End to find first item Index is larger than Item Index - 1
//  //
//  for (Index = numsSize - 1; Index > 0; Index--) {
//    if (nums[Index] > nums[Index - 1]) {
//      LatestMaxValue = nums[Index];
//      LatestMaxIndex = Index;
//      break;
//    }
//  }
//  //
//  // If find any nextPermutation
//  //
//  if (Index != 0) {
//    //
//    // Find the latest max vlaue and latest max Index in [Index - (numsSize - 1)]
//    //
//    for (Index1 = Index + 1; Index1 < numsSize; Index1++) {
//      if (nums[Index1] > nums[Index - 1] && LatestMaxValue > nums[Index1] ) {
//        LatestMaxValue = nums[Index1];
//        LatestMaxIndex = Index1;
//      }
//    }
//    //
//    // Swap the item and sort the the [Index - (numsSize - 1)] to sorted from small to large.
//    //
//    SWAP (nums[LatestMaxIndex], nums[Index - 1]);
//    qsort(&nums[Index], numsSize - Index, sizeof(int), cmp);
//    return;
//  }
//
//  //
//  // Not find nextPermutation so revert it.
//  //
//  for (Index = 0; Index < numsSize / 2; Index++) {
//    SWAP (nums[Index], nums[numsSize - 1 - Index]);
//  }
//  return;
//}

void ReverseNums (int* nums, int numsSize) {
  int Index;
  //
  // Not find nextPermutation so revert it.
  //
  for (Index = 0; Index < numsSize / 2; Index++) {
    SWAP (nums[Index], nums[numsSize - 1 - Index]);
  }

}
////
//// Solution 2, needn't do quick sort because it already sorted just need reverse
////
//void nextPermutation(int* nums, int numsSize){
//  int Index;
//  int Index1;
//  int LatestMaxIndex;
//
//
//  if (nums == NULL || numsSize == 1) {
//    return;
//  }
//  //
//  // From End to find first item Index is larger than Item Index - 1
//  //
//  for (Index = numsSize - 1; Index > 0; Index--) {
//    if (nums[Index] > nums[Index - 1]) {
//      LatestMaxIndex = Index;
//      break;
//    }
//  }
////  printf ("The LatestMaxIndex is %d and Index is %d\n", LatestMaxIndex, Index);
//  //
//  // If find any nextPermutation
//  //
//  if (Index != 0) {
//    //
//    // Find the latest max vlaue and latest max Index in [Index - (numsSize - 1)]
//    //
//    for (Index1 = Index + 1; Index1 < numsSize; Index1++) {
////      if (nums[Index1] > nums[Index - 1] && nums[LatestMaxIndex] >= nums[Index1] ) {
//      if (nums[Index1] > nums[Index - 1]) {
//        LatestMaxIndex = Index1;
//      }
////        if (nums[Index1] <= nums[Index - 1]) {
////          break;
////        }
////      printf ("The LatestMaxIndex is %d\n", LatestMaxIndex);
//    }
//    SWAP (nums[LatestMaxIndex], nums[Index - 1]);
//    ReverseNums (&nums[Index], numsSize - Index);
//    return;
//  }
//  ReverseNums (nums, numsSize);
//  return;
//}


//
// Solution 3, Remove the unnecessary logic.
//
void nextPermutation(int* nums, int numsSize){
  int Index;
  int Index1;

  if (nums == NULL || numsSize == 1) {
    return;
  }
  //
  // From End to find first item Index is larger than Item Index - 1
  //
  for (Index = numsSize - 1; Index > 0; Index--) {
    if (nums[Index] > nums[Index - 1]) {
      break;
    }
  }

  //
  // If find any nextPermutation
  //
  if (Index != 0) {
    //
    // Find the latest max vlaue and latest max Index in [Index - (numsSize - 1)]
    //
    for (Index1 = Index + 1; Index1 < numsSize; Index1++) {
      if (nums[Index1] <= nums[Index - 1]) {
        break;
      }
    }

    SWAP (nums[Index1 - 1], nums[Index - 1]);
    ReverseNums (&nums[Index], numsSize - Index);
    return;
  }
  ReverseNums (nums, numsSize);
  return;
}

main (
  void
  )
{
  int   Nums1[] = {1, 2, 3};
  int   Nums2[] = {3, 2, 1};
  int   Nums3[] = {1, 1, 5, 5};
  int   Nums4[] = {1, 3, 2};
  int   Nums5[] = {0, 1, 2, 5, 3, 3, 0};
  int   NumSize;
  int   Index;

  NumSize = sizeof (Nums1) / sizeof (int);
  printf ("\nPrint numbers before calling nextPermutation....\n");
  for (Index = 0; Index < NumSize; Index++) {
     printf ("%d   ", Nums1[Index]);
  }
  printf ("\n");
  nextPermutation (Nums1, NumSize);
  printf ("\nPrint numbers after calling nextPermutation....\n");
  for (Index = 0; Index < NumSize; Index++) {
     printf ("%d   ", Nums1[Index]);
  }
  printf ("\n");

  NumSize = sizeof (Nums2) / sizeof (int);
  printf ("\nPrint numbers before calling nextPermutation....\n");
  for (Index = 0; Index < NumSize; Index++) {
     printf ("%d   ", Nums2[Index]);
  }
  printf ("\n");
  nextPermutation (Nums2, NumSize);
  printf ("\nPrint numbers after calling nextPermutation....\n");
  for (Index = 0; Index < NumSize; Index++) {
     printf ("%d   ", Nums2[Index]);
  }
  printf ("\n");


  NumSize = sizeof (Nums3) / sizeof (int);
  printf ("\nPrint numbers before calling nextPermutation....\n");
  for (Index = 0; Index < NumSize; Index++) {
     printf ("%d   ", Nums3[Index]);
  }
  printf ("\n");
  nextPermutation (Nums3, NumSize);
  printf ("\nPrint numbers after calling nextPermutation....\n");
  for (Index = 0; Index < NumSize; Index++) {
     printf ("%d   ", Nums3[Index]);
  }
  printf ("\n");


  NumSize = sizeof (Nums4) / sizeof (int);
  printf ("\nPrint numbers before calling nextPermutation....\n");
  for (Index = 0; Index < NumSize; Index++) {
     printf ("%d   ", Nums4[Index]);
  }
  printf ("\n");
  nextPermutation (Nums4, NumSize);
  printf ("\nPrint numbers after calling nextPermutation....\n");
  for (Index = 0; Index < NumSize; Index++) {
     printf ("%d   ", Nums4[Index]);
  }
  printf ("\n");

  NumSize = sizeof (Nums5) / sizeof (int);
  printf ("\nPrint numbers before calling nextPermutation....\n");
  for (Index = 0; Index < NumSize; Index++) {
     printf ("%d   ", Nums5[Index]);
  }
  printf ("\n");
  nextPermutation (Nums5, NumSize);
  printf ("\nPrint numbers after calling nextPermutation....\n");
  for (Index = 0; Index < NumSize; Index++) {
     printf ("%d   ", Nums5[Index]);
  }
  printf ("\n");

}