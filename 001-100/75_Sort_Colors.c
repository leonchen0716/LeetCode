#include <stdio.h>
#include <stdLib.h>
#include <stdbool.h>

#define SWAP(x, y) \
    int tmp = x;\
    x = y;\
    y = tmp;

//
// Given an array nums with n objects colored red, white, or blue, sort them in-place so that objects of the same color are adjacent, with the colors in the order red, white, and blue.
//
// We will use the integers 0, 1, and 2 to represent the color red, white, and blue, respectively.
//
// You must solve this problem without using the library's sort function.
//  Ex:
// Input: nums = [2,0,2,1,1,0]
// Output: [0,0,1,1,2,2]
//
// For the first skim, I think use quick sort is suitable and it is O(n logn)
// However, the value in the array only can be 0, 1 or 2. Maybe we can use
// O (3n) or O(2n) even O (n) to implement this function.
//
// Runtime  0    ms  Beats  100.00%
// Memory  10.04 MB  Beats  3.14%
//
void sortColors(int* nums, int numsSize){
  int  Low;
  int  Mid;
  int  High;

  Low  = 0;
  Mid  = 0;
  High = numsSize - 1;

  while (Mid <= High) {
    if (nums[Mid] == 0) {
      SWAP (nums[Low], nums[Mid]);
      Low++;
      Mid++;
    } else if (nums[Mid] == 1) {
      Mid++;
    } else {
     SWAP (nums[High], nums[Mid]);
     High--;
    }
  }

}


void
main (
  void
  )
{
  int nums[6] = {2,0,2,0,1,0};
  int Index;

  printf ("\n");
  for (Index = 0; Index < 6; Index++) {
    printf ("  %3d", nums[Index]);
  }
  printf ("\n");

  sortColors (nums, 6);

  printf ("\n");
  for (Index = 0; Index < 6; Index++) {
    printf ("  %3d", nums[Index]);
  }
  printf ("\n");

}