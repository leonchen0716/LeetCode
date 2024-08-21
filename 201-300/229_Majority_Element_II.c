#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#if 0
//
// Given an integer array of size n, find all elements that appear more than n/3 times.
//
// Input: nums = [3,2,3]
// Output: [3]
//
// Input: nums = [1]
// Output: [1]
//
// Input: nums = [1,2]
// Output: [1,2]
//
// Runtime: 12 ms
// Memory Usage: 7.6 MB
//
int* majorityElement(int* nums, int numsSize, int* returnSize){
  int  Cnt1;
  int  Cnt2;
  int  Num1;
  int  Num2;
  int  *ReturnBuffer;
  int  Index;

  //
  // This question want to find all of the elements which are larger than 1/3 of items.
  // The item should be larger than n/3 + 1. Therefore , thee most of the items are larger than
  // 1/3 must be 2. n/3 + 1 + n/3 + 1 = 2n/3 + 2 (The remaing part should be n/3 - 2 and smaller than 1/3
  //
  // We can try to remove all of the items which must be smaller than 1/3. and then check the 2 items to make sure
  // they are really larger than 1/3 items.
  //
  //

  //
  // the value must be between -10^9 to 10^9 so set a value is larger than 10^9 as initial value.
  //
  *returnSize = 0;
  Num1 = 2000000000;
  Num2 = 2000000000;
  Cnt1 = 0;
  Cnt2 = 0;

  for (Index = 0; Index < numsSize; Index++) {
    if (Num1 == nums[Index]) {
      Cnt1++;
    } else if (Num2 == nums[Index]) {
      Cnt2++;
    } else if (Cnt1 == 0) {
      Cnt1++;
      Num1 = nums[Index];
    } else if (Cnt2 == 0) {
      Cnt2++;
      Num2 = nums[Index];
    } else {
      Cnt1--;
      Cnt2--;
    }
  }
  Cnt1 = 0;
  Cnt2 = 0;
  for (Index = 0; Index < numsSize; Index++) {
    if (Num1 == nums[Index]) {
      Cnt1++;
    }
    if (Num2 == nums[Index]) {
      Cnt2++;
    }
  }

  ReturnBuffer = (int *)malloc (2 * sizeof (int));
  if (Cnt1 * 3 > numsSize) {
    ReturnBuffer[(*returnSize)++] = Num1;
  }
  if (Cnt2 * 3 > numsSize) {
    ReturnBuffer[(*returnSize)++] = Num2;
  }
  return ReturnBuffer;
}
#endif

//
// Given an integer array of size n, find all elements that appear more than n/3 times.
//
// Input: nums = [3,2,3]
// Output: [3]
//
// Input: nums = [1]
// Output: [1]
//
// Input: nums = [1,2]
// Output: [1,2]
//
// Runtime: 12 ms
// Memory Usage: 7.6 MB
//
int* majorityElement(int* nums, int numsSize, int* returnSize){
  int  *RetBuffer;
  int  Cnt1;
  int  Cnt2;
  int  Num1;
  int  Num2;
  int  Index;
  bool  NeedFound2;

  RetBuffer = NULL;
  *returnSize = 0;

  if (numsSize == 0) {
    return RetBuffer;
  }
  RetBuffer = (int *)malloc (2 * sizeof (int));

  Cnt1 = -1;
  Num1 = 0;
  Cnt2 = -1;
  Num2 = 0;

  for (Index = 0; Index < numsSize; Index++) {
    if (Cnt1 == -1) {
      Cnt1 = 1;
      Num1 = nums[Index];
    } else if (Num1 == nums[Index]) {
      Cnt1++;
    } else if (Cnt2 == -1) {
      Cnt2 = 1;
      Num2 = nums[Index];
    } else if (Num2 == nums[Index]) {
      Cnt2++;
    } else if (Cnt1 == 0) {
      Cnt1 = 1;
      Num1 = nums[Index];
    } else if (Cnt2 == 0) {
      Cnt2 = 1;
      Num2 = nums[Index];
    } else {
      Cnt1--;
      Cnt2--;
    }
  }
  NeedFound2  = Cnt2 == -1 ? false : true;
  Cnt1        = 0;
  Cnt2        = 0;

  for (Index = 0; Index < numsSize; Index++) {
    if (Num1 == nums[Index]) {
      Cnt1++;
    }
    if (NeedFound2 && Num2 == nums[Index]) {
      Cnt2++;
    }
  }
  if (Cnt1 * 3 > numsSize) {
    RetBuffer[(*returnSize)++] = Num1;
  }
  if (Cnt2 * 3 > numsSize) {
    RetBuffer[(*returnSize)++] = Num2;
  }
  return RetBuffer;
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

int
main (
  void
  )
{

  int Nums1[3] = {3,2,3};
  int Nums2[1] = {1};
  int Nums3[2] = {1,2};
  int Nums4[2] = {2,2};
  int Nums5[4] = {4,2,1,1};

  int ReturnSize;
  int *ReturBuffer;

  ReturBuffer = majorityElement (Nums1, 3, &ReturnSize);
  PrintArray (ReturBuffer, ReturnSize);
  ReturBuffer = majorityElement (Nums2, 1, &ReturnSize);
  PrintArray (ReturBuffer, ReturnSize);
  ReturBuffer = majorityElement (Nums3, 2, &ReturnSize);
  PrintArray (ReturBuffer, ReturnSize);
  ReturBuffer = majorityElement (Nums4, 2, &ReturnSize);
  PrintArray (ReturBuffer, ReturnSize);
  ReturBuffer = majorityElement (Nums5, 4, &ReturnSize);
  PrintArray (ReturBuffer, ReturnSize);
  return 0;
}


