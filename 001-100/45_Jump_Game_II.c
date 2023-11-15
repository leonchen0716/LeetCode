#include <stdio.h>
#include <stdbool.h>

#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))

#if 0
//
// Given an array of non-negative integers nums, you are initially positioned at the first index of the array.
// Each element in the array represents your maximum jump length at that position.
// Your goal is to reach the last index in the minimum number of jumps.
// You can assume that you can always reach the last index.
//
// Input: nums = [2,3,1,1,4]
// Output: 2
// Explanation: The minimum number of jumps to reach the last index is 2. Jump 1 step from index 0 to 1,
// then 3 steps to the last index.
//
int jump(int* nums, int numsSize){

  int  Count = 0;
  int  JumpValue;
  int  MaxNextJumpIndex;
  int  Index;
  int  CurrentIndex;

  if (numsSize <= 1) {
    return 0;
  }

  CurrentIndex = 0;
  Count = 0;
  while (true) {
    JumpValue = nums[CurrentIndex];
//    //
//    // The conition should never be true.
//    //
//    if (JumpValue == 0) {
//      return 0;
//    }
    if (JumpValue + CurrentIndex >= numsSize - 1) {
      return Count + 1;
    }
    MaxNextJumpIndex = CurrentIndex + 1;
    for (Index = CurrentIndex + 2; Index <= CurrentIndex + JumpValue; Index++) {
      if (nums[MaxNextJumpIndex] - (Index - CurrentIndex)  < nums[Index] - (MaxNextJumpIndex - CurrentIndex)) {
        MaxNextJumpIndex = Index;
      }
    }
    Count++;
    CurrentIndex = MaxNextJumpIndex;
  }

}
#endif
#if 1
//
// Given an array of non-negative integers nums, you are initially positioned at the first index of the array.
// Each element in the array represents your maximum jump length at that position.
// Your goal is to reach the last index in the minimum number of jumps.
// You can assume that you can always reach the last index.
//
// Input: nums = [2,3,1,1,4]
// Output: 2
// Explanation: The minimum number of jumps to reach the last index is 2. Jump 1 step from index 0 to 1,
// then 3 steps to the last index.
//
// Using greedy method to write this function again.
//
// Runtime
// Details
// 8ms
// Beats 90.55%of users with C
// Memory
// Details
// 7.15MB
// Beats 98.62%of users with C
//
int jump(int* nums, int numsSize){
  int  Index;
  int  Jumps;
  int  CurEnd;
  int  CurFarest;

  Jumps     = 0;
  CurEnd    = 0;
  CurFarest = 0;
  //
  // The destination is nums[numsSize - 1] so we needn't check
  // this postion. Therefore, the loop is from 0 to numsSize - 2
  //
  for (Index = 0; Index < numsSize - 1; Index++) {
     CurFarest = MAX (CurFarest, Index + nums[Index]);
     if (Index == CurEnd) {
       Jumps++;
       CurEnd = CurFarest;
     }
  }
  return Jumps;
}
#endif


void
main (
  void
  )
{
  int Nums1 [] = {2,3,1,1,4};
  int Nums2 [] = {2,3,0,1,4};
  int Nums3 [] = {1,2,1,1,1};

  //
  // expect 2
  //
  printf ("The minimum number of jumps is %d\n", jump (Nums1, sizeof (Nums1) / sizeof (int)));
  //
  // expect 2
  //
  printf ("The minimum number of jumps is %d\n", jump (Nums2, sizeof (Nums2) / sizeof (int)));
  //
  // expect 3
  //
  printf ("The minimum number of jumps is %d\n", jump (Nums3, sizeof (Nums3) / sizeof (int)));
}