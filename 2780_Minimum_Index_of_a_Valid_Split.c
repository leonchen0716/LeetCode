#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
// 
// An element x of an integer array arr of length m is dominant if more than half the elements 
//   of arr have a value of x.
// 
// You are given a 0-indexed integer array nums of length n with one dominant element.
// 
// You can split nums at an index i into two arrays nums[0, ..., i] and nums[i + 1, ..., n - 1], 
// but the split is only valid if:
// 
// 0 <= i < n - 1
// nums[0, ..., i], and nums[i + 1, ..., n - 1] have the same dominant element.
// Here, nums[i, ..., j] denotes the subarray of nums starting at index i and ending at index j, both ends being inclusive. 
// Particularly, if j < i then nums[i, ..., j] denotes an empty subarray.
// 
// Return the minimum index of a valid split. If no valid split exists, return -1.
// 
// Constraints:
// 
// 1 <= nums.length <= 10^5
// 1 <= nums[i] <= 10^9
// nums has exactly one dominant element.
//
// Runtime  7     ms    Beats 100.00%
// Memory   16.54 MB    Beats 100.00%
//
// 
int minimumIndex(int* nums, int numsSize) {
  int  Index;
  int  Cnt;
  int  MajorityValue;
  int  MajorityCnt;
  
  //
  // Using Boyer Moore algorithm to find majority value first.
  //  
  MajorityValue = nums[0];
  Cnt = 1;
  for (Index = 1; Index < numsSize; Index++) {
    if (MajorityValue != nums[Index]) {
      Cnt--;
      if (Cnt == 0) {
        Cnt = 1;
        MajorityValue = nums[Index];
      }
    } else {
      Cnt++;
    } 
  } 
  //
  // Calulate majorify count and reurn ASAP if the count is too small.
  //
  MajorityCnt = 0;
  for (Index = 0; Index < numsSize; Index++) {
    if (MajorityValue == nums[Index]) {
      MajorityCnt++;
    } 
  }  
  if (MajorityCnt <=  numsSize / 2) {
    return -1;
  }
  
  Cnt = 0;
  for (Index = 0; Index < numsSize; Index++) {
    if (MajorityValue == nums[Index]) {
      Cnt++;
    }
    //
    // Make sure the majority value in left and right side are more than half.
    //
    if (Cnt * 2 > Index + 1 && (MajorityCnt - Cnt) * 2 > numsSize - Index - 1) {
      return Index;
    }
  }
  
  return -1;  
}
int
main (
  void
  )
{
  int  Result;
  int  Logs1[4] = {1,2,2,2};
  int  Logs2[10] = {2,1,3,1,1,1,7,1,2,1};
  int  Logs3[7] = {3,3,3,3,7,2,2};



  printf ("\n\n");

  Result = minimumIndex (Logs1, sizeof (Logs1) / sizeof (int));
  if (Result == 2) {
    printf ("The minum split index is %d and result is passed.\n", Result);
  } else {
    printf ("The minum split index is 2 but it shows %d, the result is failed.\n", Result);
  }

  Result = minimumIndex (Logs2, sizeof (Logs2) / sizeof (int));
  if (Result == 4) {
    printf ("The minum split index is %d and result is passed.\n", Result);
  } else {
    printf ("The minum split index is 4 but it shows %d, the result is failed.\n", Result);
  }
  
  Result = minimumIndex (Logs3, sizeof (Logs3) / sizeof (int));
  if (Result == -1) {
    printf ("Cannot split the array to two part and the result is passed.\n", Result);
  } else {
    printf ("Cannot split the array to two part but it shows %d, the result is failed.\n", Result);
  }  



  
}