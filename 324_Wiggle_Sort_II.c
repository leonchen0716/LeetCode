#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

void
PrintArray (int *matrix, int Size) {

  int Row;

  printf ("\n");
  for (Row = 0; Row < Size; Row++) {
    printf ("  %3d", matrix[Row]);
  }
  printf ("\n");
}

int cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}

//
// Given an integer array nums, reorder it such that nums[0] < nums[1] > nums[2] < nums[3]....
//
// You may assume the input array always has a valid answer.
//
// Input: nums = [1,5,1,1,6,4]
// Output: [1,6,1,5,1,4]
// Explanation: [1,4,1,5,1,6] is also accepted.
//
// Input: nums = [1,3,2,2,3,1]
// Output: [2,3,1,3,1,2]
//
// 1 <= nums.length <= 5 * 104
// 0 <= nums[i] <= 5000
// It is guaranteed that there will be an answer for the given input nums.
//
//
// Follow Up: Can you do it in O(n) time and/or in-place with O(1) extra space?
//
// Runtime: 95 ms
// Memory Usage: 13.1 MB
//
void wiggleSort(int* nums, int numsSize){
  //
  // No idea to use O(n) time and O(1) space to implement the solution.
  // The best way that I can think is using qsort to sort the array.
  // and then using a temp array to insert the array ((n + 1) / 2 -1, n - 1, (n + 1) / 2 - 2,  n - 2....)
  //
  //
  int   *Temp;
  int   Index;
  int   Left;
  int   Right;

  Temp = (int *)malloc (numsSize * sizeof (int));
  for (Index = 0; Index < numsSize; Index++) {
    Temp[Index] = nums[Index];
  }
  qsort(Temp, numsSize, sizeof(int), cmp);

  Right = numsSize;
  Left = (numsSize + 1) / 2;
  for (Index = 0; Index < numsSize; Index++) {
    if (Index & 1) {
      nums[Index] = Temp[--Right];
    } else {
      nums[Index] = Temp[--Left];
    }
  }
  free (Temp);
}

int
main (
  void
  )
{

  int Nums1[6] = {1,5,1,1,6,4};
  int Nums2[6] = {1,3,2,2,3,1};
  int Nums3[7] = {1,3,2,2,3,1,4};

  PrintArray (Nums1, 6);
  wiggleSort (Nums1, 6);
  PrintArray (Nums1, 6);

  PrintArray (Nums2, 6);
  wiggleSort (Nums2, 6);
  PrintArray (Nums2, 6);

  PrintArray (Nums3, 7);
  wiggleSort (Nums3, 7);
  PrintArray (Nums3, 7);

}








