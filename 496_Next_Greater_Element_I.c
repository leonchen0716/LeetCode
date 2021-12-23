#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include "uthash.h"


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
// The next greater element of some element x in an array is the first greater element
// that is to the right of x in the same array.
//
// You are given two distinct 0-indexed integer arrays nums1 and nums2, where nums1 is a subset of nums2.
//
// For each 0 <= i < nums1.length, find the index j such that nums1[i] == nums2[j] and determine the next
// greater element of nums2[j] in nums2. If there is no next greater element, then the answer for this query is -1.
//
// Return an array ans of length nums1.length such that ans[i] is the next greater element as described above.
//
// Runtime: 12 ms
// Memory Usage: 6.6 MB
//
int* nextGreaterElement(int* nums1, int nums1Size, int* nums2, int nums2Size, int* returnSize){
  int  *ReturnBuffer;
  int  Index1;
  int  Index2;
  bool Found;

  //
  // The question is set as easy so just use brute force to resolve it.
  //
  *returnSize = nums1Size;
  ReturnBuffer = malloc (nums1Size * sizeof (int));
  for (Index1 = 0; Index1 < nums1Size; Index1++) {
    Found = false;
    for (Index2 = 0; Index2 < nums2Size; Index2++) {
      if (Found) {
        if (nums2[Index2] > nums1[Index1]) {
          ReturnBuffer[Index1] = nums2[Index2];
          break;
        }
      } else if (nums1[Index1] == nums2[Index2]) {
        Found = true;
      }
    }
    if (Index2 == nums2Size) {
      ReturnBuffer[Index1] = -1;
    }
  }
  return ReturnBuffer;
}
//
// Example 1:
//
// Input: nums1 = [4,1,2], nums2 = [1,3,4,2]
// Output: [-1,3,-1]
// Explanation: The next greater element for each value of nums1 is as follows:
// - 4 is underlined in nums2 = [1,3,4,2]. There is no next greater element, so the answer is -1.
// - 1 is underlined in nums2 = [1,3,4,2]. The next greater element is 3.
// - 2 is underlined in nums2 = [1,3,4,2]. There is no next greater element, so the answer is -1.
// Example 2:
//
// Input: nums1 = [2,4], nums2 = [1,2,3,4]
// Output: [3,-1]
// Explanation: The next greater element for each value of nums1 is as follows:
// - 2 is underlined in nums2 = [1,2,3,4]. The next greater element is 3.
// - 4 is underlined in nums2 = [1,2,3,4]. There is no next greater element, so the answer is -1
//

void
main (
  void
  )
{
  int Nums11[3] = {4,1,2};
  int Nums12[4] = {1,3,4,2};
  int Nums21[2] = {2,4};
  int Nums22[4] = {1,2,3,4};
  int ReturnSize;
  int *ReturnBuffer;

  ReturnBuffer = nextGreaterElement (Nums11, 3, Nums12, 4, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
  ReturnBuffer = nextGreaterElement (Nums21, 2, Nums22, 4, &ReturnSize);
  PrintArray (ReturnBuffer, ReturnSize);
}



