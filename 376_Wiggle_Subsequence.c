#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
//
// For every position in the array, there are only three possible statuses for it.
//
// up position, it means nums[i] > nums[i-1]
// down position, it means nums[i] < nums[i-1]
// equals to position, nums[i] == nums[i-1]
// So we can use two arrays up[] and down[] to record the max wiggle sequence length so far at index i.
// If nums[i] > nums[i-1], that means it wiggles up. the element before it must be a down position. so up[i] = down[i-1] + 1; down[i] keeps the same with before.
// If nums[i] < nums[i-1], that means it wiggles down. the element before it must be a up position. so down[i] = up[i-1] + 1; up[i] keeps the same with before.
// If nums[i] == nums[i-1], that means it will not change anything becasue it didn't wiggle at all. so both down[i] and up[i] keep the same.
//
// In fact, we can reduce the space complexity to O(1), but current way is more easy to understanding.
//
#define MAX(X, Y) (((X) > (Y)) ? (X) : (Y))
//
// A wiggle sequence is a sequence where the differences between successive numbers strictly alternate
// between positive and negative. The first difference (if one exists) may be either positive or negative.
//   A sequence with one element and a sequence with two non-equal elements are trivially wiggle sequences.
//
// For example, [1, 7, 4, 9, 2, 5] is a wiggle sequence because the differences (6, -3, 5, -7, 3)
// alternate between positive and negative.
// In contrast, [1, 4, 7, 2, 5] and [1, 7, 4, 5, 5] are not wiggle sequences. The first is not because
// its first two differences are positive, and the second is not because its last difference is zero.
// A subsequence is obtained by deleting some elements (possibly zero) from the original sequence, leaving
// the remaining elements in their original order.
//
// Given an integer array nums, return the length of the longest wiggle subsequence of nums.
//
// Runtime: 0 ms
// Memory Usage: 6.1 MB
int wiggleMaxLength(int* nums, int numsSize){
#if 0
  int  *Up;
  int  *Down;
  int  Index;

  Up   = (int *)malloc (numsSize * sizeof (int));
  Down = (int *)malloc (numsSize * sizeof (int));

  Up[0]   = 1;
  Down[0] = 1;
  //
  // For every position in the array, there are only three possible statuses for it.
  //
  // up position, it means nums[i] > nums[i-1]
  // down position, it means nums[i] < nums[i-1]
  // equals to position, nums[i] == nums[i-1]
  // So we can use two arrays up[] and down[] to record the max wiggle sequence length so far at index i.
  // If nums[i] > nums[i-1], that means it wiggles up. the element before it must be a down position. so up[i] = down[i-1] + 1; down[i] keeps the same with before.
  // If nums[i] < nums[i-1], that means it wiggles down. the element before it must be a up position. so down[i] = up[i-1] + 1; up[i] keeps the same with before.
  // If nums[i] == nums[i-1], that means it will not change anything becasue it didn't wiggle at all. so both down[i] and up[i] keep the same.
  //
  // In fact, we can reduce the space complexity to O(1), but current way is more easy to understanding.
  //

  for (Index = 1; Index < numsSize; Index++) {
    if (nums[Index] > nums[Index - 1]) {
      Up[Index]   = Down[Index - 1] + 1;
      Down[Index] = Down[Index - 1];
    } else if (nums[Index] < nums[Index - 1]) {
      Down[Index] = Up[Index - 1] + 1;
      Up[Index]   = Up[Index - 1];
    } else {
      Up[Index]   = Up[Index - 1];
      Down[Index] = Down[Index - 1];
    }
  }
  return MAX (Down[numsSize - 1], Up[numsSize - 1]);
#endif
  //
  //  Runtime: 0 ms
  //  Memory Usage: 6 MB
  //
  int  Up;
  int  Down;
  int  Index;

  //
  // Try to not use extra space.
  //
  Up   = 1;
  Down = 1;
  for (Index = 1; Index < numsSize; Index++) {
    if (nums[Index] > nums[Index - 1]) {
      Up   = Down + 1;
    } else if (nums[Index] < nums[Index - 1]) {
      Down = Up + 1;
    }
  }
  return MAX (Down, Up);

}
//
// Example 1:
//
// Input: nums = [1,7,4,9,2,5]
// Output: 6
// Explanation: The entire sequence is a wiggle sequence with differences (6, -3, 5, -7, 3).
// Example 2:
//
// Input: nums = [1,17,5,10,13,15,10,5,16,8]
// Output: 7
// Explanation: There are several subsequences that achieve this length.
// One is [1, 17, 10, 13, 10, 16, 8] with differences (16, -7, 3, -3, 6, -8).
// Example 3:
//
// Input: nums = [1,2,3,4,5,6,7,8,9]
// Output: 2
//
void
main (
  void
  )
{
  int Num1[6] = {1,7,4,9,2,5};
  int Num2[10] = {1,17,5,10,13,15,10,5,16,8};
  int Num3[9] = {1,2,3,4,5,6,7,8,9};


  printf ("The Value is %d\n", wiggleMaxLength (Num1, 6));
  printf ("The Value is %d\n", wiggleMaxLength (Num2, 10));
  printf ("The Value is %d\n", wiggleMaxLength (Num3, 7));

}



