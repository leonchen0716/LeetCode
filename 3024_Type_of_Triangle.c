#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"
#define EQUILATERAL   "equilateral"
#define ISOSCELES     "isosceles"
#define SCALENE       "scalene"
#define NONE          "none"

#define SWAP(a,b) {int c; c = a; a = b; b = c;};
//
//
// You are given a 0-indexed integer array nums of size 3 which can form the sides of a triangle.
//
// A triangle is called equilateral if it has all sides of equal length.
// A triangle is called isosceles if it has exactly two sides of equal length.
// A triangle is called scalene if all its sides are of different lengths.
// Return a string representing the type of triangle that can be formed or "none" if it cannot form a triangle.
//
// Constraints:
//
// nums.length == 3
// 1 <= nums[i] <= 100
//
Runtime 0     ms    Beats  100.00%
Memory  8.21  MB    Beats  26.87%

char* triangleType(int* nums, int numsSize) {
  int  Sames;
  int  MaxIndex;

  //
  // Check if it is possible to form a triangle first.
  //
  MaxIndex = nums[0] > nums[1] ? 0 : 1;
  MaxIndex = nums[MaxIndex] > nums[2] ? MaxIndex : 2;
  SWAP(nums[MaxIndex], nums[2]);
  if (nums[2] >= nums[0] + nums[1]) {
    return NONE;
  }

  //
  // Calculate the same side counts.
  // 0 -> scalene
  // 1 -> isosceles
  // 3 -> equilateral
  //
  Sames = 0;
  if (nums[0] == nums[1]) {
    Sames++;
  }
  if (nums[0] == nums[2]) {
    Sames++;
  }
  if (nums[1] == nums[2]) {
    Sames++;
  }

 if (Sames == 0) {
    return SCALENE;
  } else if (Sames == 1) {
    return ISOSCELES;
  }
  return EQUILATERAL;
}

int
main (
  void
  )
{
  int  Nums1[] = {3,3,3};
  char *Result1 = EQUILATERAL;
  int  Nums2[] = {3,4,5};
  char *Result2 = SCALENE;
  int  Nums3[] = {8,4,2};
  char *Result3 = NONE;
  char *Result;

  //
  // Code
  // Testcase
  // Test Result
  // Test Result
  // 3024. Type of Triangle
  // Easy
  // Topics
  // Companies
  // Hint
  // You are given a 0-indexed integer array nums of size 3 which can form the sides of a triangle.
  //
  // A triangle is called equilateral if it has all sides of equal length.
  // A triangle is called isosceles if it has exactly two sides of equal length.
  // A triangle is called scalene if all its sides are of different lengths.
  // Return a string representing the type of triangle that can be formed or "none" if it cannot form a triangle.
  //
  //
  //
  // Example 1:
  //
  // Input: nums = [3,3,3]
  // Output: "equilateral"
  // Explanation: Since all the sides are of equal length, therefore, it will form an equilateral triangle.
  // Example 2:
  //
  // Input: nums = [3,4,5]
  // Output: "scalene"
  // Explanation:
  // nums[0] + nums[1] = 3 + 4 = 7, which is greater than nums[2] = 5.
  // nums[0] + nums[2] = 3 + 5 = 8, which is greater than nums[1] = 4.
  // nums[1] + nums[2] = 4 + 5 = 9, which is greater than nums[0] = 3.
  // Since the sum of the two sides is greater than the third side for all three cases, therefore, it can form a triangle.
  // As all the sides are of different lengths, it will form a scalene triangle.
  //
  printf ("\n\n");

//  Result = triangleType (Nums1, sizeof(Nums1) / sizeof(int));
//  if (strcmp (Result, Result1) == 0) {
//    printf ("The triangleType is \"%s\" and result is passed\n", Result);
//
//  } else {
//    printf ("The triangleType expected string is \"%s\". But it is \"%s\" and result is failed\n", Result1, Result);
//  }
//
//  Result = triangleType (Nums2, sizeof(Nums2) / sizeof(int));
//  if (strcmp (Result, Result2) == 0) {
//    printf ("The triangleType is \"%s\" and result is passed\n", Result);
//
//  } else {
//    printf ("The triangleType expected string is \"%s\". But it is \"%s\" and result is failed\n", Result2, Result);
//  }


  Result = triangleType (Nums3, sizeof(Nums3) / sizeof(int));
  if (strcmp (Result, Result3) == 0) {
    printf ("The triangleType is \"%s\" and result is passed\n", Result);

  } else {
    printf ("The triangleType expected string is \"%s\". But it is \"%s\" and result is failed\n", Result3, Result);
  }

}