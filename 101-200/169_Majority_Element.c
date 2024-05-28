#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
//
//Given an array nums of size n, return the majority element.
//
//The majority element is the element that appears more than n / 2 times.
//You may assume that the majority element always exists in the array.
//
//Follow-up: Could you solve the problem in linear time and in O(1) space?
//
//Input: nums = [3,2,3]
//Output: 3
//
//Input: nums = [2,2,1,1,1,2,2]
//Output: 2
//
// 1.
// Runtime: 16 ms
// Memory Usage: 7.7 MB
// 2.
// Runtime: 16 ms
// Memory Usage: 7.8 MB
//
// The two algorithm are the same. the tricky part is secnond solution
// uses memory size is larger than first solution.
//
int majorityElement(int* nums, int numsSize){

//
//  This is  Boyer-Moore Majority Vote Algorithm
//  http://www.cs.utexas.edu/~moore/best-ideas/mjrty/
//  majority element is the element that appears more than n / 2.so we
//  can group the array to two categories. one is X and another one is not X.
//  if X is majority element
//


#if 0
  int Found;
  int Count;
  int Index;

  Found = nums[0];
  Count = 1;
  //
  // Because the majority element is the element that appears more than n / 2.
  // We just need make sure Count is larger than 0. and than the value is what we want.
  //
  for (Index = 1; Index < numsSize; Index++) {
    if (Found == nums[Index]) {
      Count++;
    } else {
      Count--;
    }
    if (Count == 0) {
      Found = nums[Index];
      Count = 1;
    }
  }
  return Found;
#endif
  int Found;
  int Count;
  int Index;

  Found = nums[0];
  Count = 1;

  for (Index = 1; Index < numsSize; Index++) {
    if (Found == nums[Index]) {
      Count++;
    } else if (Count > 0) {
      Count--;
    } else {
      Found = nums[Index];
      Count = 1;
    }
  }
  return Found;

}

void
main (
  void
  )
{
  int nums1[3] = {3,2,3};
  int nums2[7] = {2,2,1,1,1,2,2};

  printf ("The majorityElement is %d\n", majorityElement (nums1, 3));
  printf ("The majorityElement is %d\n", majorityElement (nums2, 7));

}
