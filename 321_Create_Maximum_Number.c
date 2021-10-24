#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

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
// Create Max Number sub array. ex:
// [9,1,2,5,8,3], Result 1 -> [9]
// [9,1,2,5,8,3], Result 2 -> [9, 8]
// [9,1,2,5,8,3], Result 3 -> [9, 5, 8]
// [9,1,2,5,8,3], Result 4 -> [9, 5, 8, 3]
// [9,1,2,5,8,3], Result 5 -> [9, 2, 5, 8, 3]
// [9,1,2,5,8,3], Result 6 -> [9, 1, 2, 5, 8, 3]
//
void MaxNumberToSubArray (int *Num, int NumSize, int *Result, int ResultSize) {
  int  Index;
  int  RIndex;

  RIndex = 0;
  for (Index = 0; Index < NumSize; Index++) {
    while (RIndex > 0 && ResultSize - RIndex < NumSize - Index &&
           Result[RIndex - 1] < Num[Index]){
      RIndex--;
    }
    if (RIndex < ResultSize) {
      Result[RIndex++] = Num[Index];
    }
  }
}

//
// return true if Max is larger or equal than current value.
// otherwise, return false.
//
int CompareTwoArray (int *Num1, int Size1, int *Num2, int Size2) {
  int  Index;
  int  Size;

  Size = Size1;
  if (Size > Size2) {
    Size = Size2;
  }
  for (Index = 0; Index < Size; Index++) {
    if (Num1[Index] < Num2[Index]) {
      return -1;
    }
    if (Num1[Index] > Num2[Index]) {
      return 1;
    }
  }
  if (Size1 > Size2) {
    return 1;
  } else if (Size1 < Size2)  {
    return -1;
  }

  return 0;
}

void MergeArray (int *Num1, int Num1Size, int *Num2, int Num2Size, int *Result) {
  int Index1;
  int Index2;
  int RIndex;
  int TotalSize;

  TotalSize = Num1Size + Num2Size;
  Index1 = 0;
  Index2 = 0;
  for (RIndex = 0; RIndex < TotalSize; RIndex++) {
    if (Index1 >= Num1Size) {
      Result[RIndex] = Num2[Index2++];
    } else if (Index2 >= Num2Size) {
      Result[RIndex] = Num1[Index1++];
    } else {
      if (Num1[Index1] > Num2[Index2]) {
        Result[RIndex] = Num1[Index1++];
      } else if (Num1[Index1] < Num2[Index2]) {
        Result[RIndex] = Num2[Index2++];
      } else {
        //
        // In equal case, need check next member to find which one is larger.
        //
        if (CompareTwoArray (&Num1[Index1], Num1Size - Index1, &Num2[Index2], Num2Size - Index2) == 1) {
          Result[RIndex] = Num1[Index1++];
        } else {
          Result[RIndex] = Num2[Index2++];
        }
      }
    }
  }
}

//
// return true if Max is larger or equal than current value.
// otherwise, return false.
//
bool CompareArray (int *Max, int *Current, int Size) {
  int  Index;

  for (Index = 0; Index < Size; Index++) {
    if (Max[Index] < Current[Index]) {
      return false;
    }
    if (Max[Index] > Current[Index]) {
      return true;
    }
  }
  return true;
}

//
// You are given two integer arrays nums1 and nums2 of lengths m and n respectively. nums1 and nums2
// represent the digits of two numbers. You are also given an integer k.
//
// Create the maximum number of length k <= m + n from digits of the two numbers. The relative order of
// the digits from the same array must be preserved.
//
// Return an array of the k digits representing the answer.
//
// Input: nums1 = [3,4,6,5], nums2 = [9,1,2,5,8,3], k = 5
// Output: [9,8,6,5,3]
//
// Input: nums1 = [6,7], nums2 = [6,0,4], k = 5
// Output: [6,7,6,0,4]
//
// Input: nums1 = [3,9], nums2 = [8,9], k = 3
// Output: [9,8,9]
//
// Runtime: 16 ms
// Memory Usage: 6.9 MB
//
int* maxNumber(int* nums1, int nums1Size, int* nums2, int nums2Size, int k, int* returnSize){
  int  *Current;
  int  *Max;
  int  *Temp;
  int  Index;
  int  Size1;
  int  Size2;
  int  TotalSize;
  int  *Nums1Temp;
  int  *Nums2Temp;

  TotalSize = k;
  *returnSize = TotalSize;

  Nums1Temp = (int *)malloc (nums1Size * sizeof (int));
  Nums2Temp = (int *)malloc (nums2Size * sizeof (int));
  Current   = (int *)malloc (TotalSize * sizeof (int));
  Max       = (int *)calloc (TotalSize,  sizeof (int));

  //
  // Collect all of possible num1 and num2 arrays which can generate Result array.
  // 1. make the num1 and num2 is the maximum array.
  // 2. merge two of them to generate result array.
  // 3. choose the maximum array of the result and it is the result.
  //
  for (Index = 0; Index <= TotalSize; Index++) {
    Size1 = Index;
    Size2 = TotalSize - Index;
    if (Size1 > nums1Size || Size2 > nums2Size) {
      continue;
    }
    MaxNumberToSubArray (nums1, nums1Size, Nums1Temp, Size1);
    MaxNumberToSubArray (nums2, nums2Size, Nums2Temp, Size2);
    MergeArray (Nums1Temp, Size1, Nums2Temp, Size2, Current);
    if (!CompareArray (Max, Current, TotalSize)) {
      Temp = Max;
      Max = Current;
      Current = Temp;
    }
  }
  free (Nums1Temp);
  free (Nums2Temp);
  free (Current);
  return Max;
}

int
main (
  void
  )
{

// Input: nums1 = [3,4,6,5], nums2 = [9,1,2,5,8,3], k = 5
// Output: [9,8,6,5,3]
//
// Input: nums1 = [6,7], nums2 = [6,0,4], k = 5
// Output: [6,7,6,0,4]
//
// Input: nums1 = [3,9], nums2 = [8,9], k = 3
// Output: [9,8,9]
//
// Input: nums1 = [8,1,8,8,6], nums2 = [4], k = 2
// Output: [8, 8]
//
  int Nums1[6] = {9,1,2,5,8,3};
  int Nums2[4] = {3,4,6,5};
  int Nums3[2] = {6,7};
  int Nums4[3] = {6,0,4};
  int Nums5[2] = {3,9};
  int Nums6[2] = {8,9};
  int Nums7[5] = {8,1,8,8,6};
  int Nums8[1] = {4};
  int Nums1Temp[6];
  int Nums2Temp[4];
  int Result[100];
  int Index;
  int ReturnSize;
  int *ReturnBuffer;

  ReturnBuffer = maxNumber (Nums1, 6, Nums2, 4, 5, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = maxNumber (Nums3, 2, Nums4, 3, 5, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = maxNumber (Nums5, 2, Nums6, 2, 3, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = maxNumber (Nums7, 5, Nums8, 1, 2, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);


////  for (Index = 1; Index <=6; Index++) {
////    MaxNumberToSubArray (Nums1, 6, Result, Index);
////    PrintArray (Result, Index);
////  }
//    MaxNumberToSubArray (Nums1, 6, Nums1Temp, 3);
//    PrintArray (Nums1Temp, 3);
//    MaxNumberToSubArray (Nums2, 4, Nums2Temp, 2);
//    PrintArray (Nums2Temp, 2);
//    MergeArray (Nums1Temp, 3, Nums2Temp, 2, Result);
//    PrintArray (Result, 2 + 3);
}








