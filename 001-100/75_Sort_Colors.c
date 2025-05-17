#include <stdio.h>
#include <stdLib.h>
#include <stdbool.h>

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

#define SWAP(a,b) {int c; c = a; a = b; b = c;}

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
// Constraints:
//
// n == nums.length
// 1 <= n <= 300
// nums[i] is either 0, 1, or 2.
//
//
// Follow up: Could you come up with a one-pass algorithm using only constant extra space?
//
//
// Runtime  0    ms  Beats  100.00%
// Memory  10.04 MB  Beats  3.14%
//
void sortColors(int* nums, int numsSize){
  int Low;
  int High;
  int Mid;

  Low = 0;
  Mid = 0;
  High = numsSize - 1;

  while (Mid <= High) {
    if (nums[Mid] == 0) {
      SWAP (nums[Mid], nums[Low]);
      Low++;
      Mid++;
    } else if (nums[Mid] == 1) {
      Mid++;
    } else {
      SWAP (nums[Mid], nums[High]);
      High--;
    }
  }

}


void
main (
  void
  )
{
  int nums1[] = {2,0,2,1,1,0};
  int results1[] = {0,0,1,1,2,2};
  int nums2[] = {2,0,1};
  int results2[] = {0,1,2};
  int Index;
  //
  // Example 1:
  //
  // Input: nums = [2,0,2,1,1,0]  printf ("\n");
  // Output: [0,0,1,1,2,2]        for (Index = 0; Index < 6; Index++) {
  // Example 2:                     printf ("  %3d", nums[Index]);
  //                              }
  // Input: nums = [2,0,1]        printf ("\n");
  // Output: [0,1,2]
  //
  sortColors (nums1, sizeof(nums1) / sizeof(int));
  if (memcmp (nums1, results1, sizeof (nums1)) == 0) {
    printf ("The Result is passed:\n");
    PrintArray (results1, sizeof(results1) / sizeof(int));
  } else {
    printf ("The Result is failed:\n");
    printf ("The expected result is:\n");
    PrintArray (results1, sizeof(results1) / sizeof(int));
    printf ("But the result is:\n");
    PrintArray (nums1, sizeof(nums1) / sizeof(int));
  }

  sortColors (nums2, sizeof(nums2) / sizeof(int));
  if (memcmp (nums2, results2, sizeof (nums2)) == 0) {
    printf ("The Result is passed:\n");
    PrintArray (results2, sizeof(results2) / sizeof(int));
  } else {
    printf ("The Result is failed:\n");
    printf ("The expected result is:\n");
    PrintArray (results2, sizeof(results2) / sizeof(int));
    printf ("But the result is:\n");
    PrintArray (nums2, sizeof(nums2) / sizeof(int));
  }
}