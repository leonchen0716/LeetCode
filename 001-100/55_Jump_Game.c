#include <stdio.h>
#include <stdbool.h>

#if 0
//
// My solution performance is very bad, need check other solution.
//
// You are given an integer array nums. You are initially positioned at the array's first index,
// and each element in the array represents your maximum jump length at that position.
//
// Return true if you can reach the last index, or false otherwise.
// Input: nums = [2,3,1,1,4]
// Output: true
// Explanation: Jump 1 step from index 0 to 1, then 3 steps to the last index.
//
// Input: nums = [3,2,1,0,4]
// Output: false
// Explanation: You will always arrive at index 3 no matter what. Its maximum jump length is 0, which
// makes it impossible to reach the last index
//
bool canJump(int* nums, int numsSize){

  int  JumpValue;
  int  MaxNextJumpIndex;
  int  Index;
  int  CurrentIndex;

  if (numsSize <= 1) {
    return true;
  }

  CurrentIndex = 0;
  while (true) {
    JumpValue = nums[CurrentIndex];
    //
    // The conition should never be true.
    //
    if (JumpValue == 0) {
      return false;
    }
    if (JumpValue + CurrentIndex >= numsSize - 1) {
      return true;
    }
    MaxNextJumpIndex = CurrentIndex + 1;
    for (Index = CurrentIndex + 2; Index <= CurrentIndex + JumpValue; Index++) {
      if (nums[MaxNextJumpIndex] - (Index - CurrentIndex)  < nums[Index] - (MaxNextJumpIndex - CurrentIndex)) {
        MaxNextJumpIndex = Index;
      }
    }
    CurrentIndex = MaxNextJumpIndex;
  }
  return true;
}
#endif

#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
//
// My solution performance is very bad, need check other solution.
//
// You are given an integer array nums. You are initially positioned at the array's first index,
// and each element in the array represents your maximum jump length at that position.
//
// Return true if you can reach the last index, or false otherwise.
// Input: nums = [2,3,1,1,4]
// Output: true
// Explanation: Jump 1 step from index 0 to 1, then 3 steps to the last index.
//
// Input: nums = [3,2,1,0,4]
// Output: false
// Explanation: You will always arrive at index 3 no matter what. Its maximum jump length is 0, which
// makes it impossible to reach the last index
//
// Runtime
// Details
// 49ms
// Beats 47.28%of users with C
// Memory
// Details
// 9.24MB
// Beats 10.64%of users with C
//
bool canJump(int* nums, int numsSize){
  int  Index;
  int  CurFarest;

  CurFarest = 0;
  for (Index = 0; Index < numsSize; Index++) {
    if (Index > CurFarest) {
      return false;
    }
    CurFarest = MAX (CurFarest, Index + nums[Index]);
  }
  return true;
}

//
//
// Solution from leet code. and it is better than mine
//
//int max(int a,int b)
//{
//    if(a>b)
//        return a;
//    else
//        return b;
//}
//
//bool canJump(int* nums, int numsSize){
//
//    int reachable=0;
//
//    for(int i=0;i<numsSize;i++)
//    {
//        if(reachable<i)
//            return false;
//
//        reachable=max(reachable,i+nums[i]);
//    }
//
//    return true;
//}

void
main (
  void
  )
{
  int Nums1 [] = {2,3,1,1,4};
  int Nums2 [] = {2,3,0,1,4};
  int Nums3 [] = {1,2,1,1,1};
  int Nums4 [] = {3,2,1,0,4};
  //
  // expect 2
  //
  printf ("Can jump is %d\n", canJump (Nums1, sizeof (Nums1) / sizeof (int)));
  //
  // expect 2
  //
  printf ("Can jump is %d\n", canJump (Nums2, sizeof (Nums2) / sizeof (int)));
  //
  // expect 3
  //
  printf ("Can jump is %d\n", canJump (Nums3, sizeof (Nums3) / sizeof (int)));

  printf ("Can jump is %d\n", canJump (Nums4, sizeof (Nums4) / sizeof (int)));
}