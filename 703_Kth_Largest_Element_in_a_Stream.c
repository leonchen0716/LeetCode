#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <limits.h>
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


typedef struct {
  int  *Record;
  int  Size;
} KthLargest;

int cmp(const void *a, const void *b)
{
 return *(int *)b - *(int *)a;
}

KthLargest* kthLargestCreate(int k, int* nums, int numsSize) {
  KthLargest   *Obj;
  int          Index;
  int          Min;

  Obj = malloc (sizeof (KthLargest));
  Obj->Record = malloc ((k + 1) * sizeof (int));

  Obj->Size = k;

  for (Index = 0; Index < k; Index ++) {
    Obj->Record[Index] = INT_MIN;
  }
  if (numsSize != 0) {
    qsort (nums, numsSize, sizeof (int), cmp);
    Min = numsSize < k ? numsSize : k;
    for (Index = 0; Index < Min; Index++) {
      Obj->Record[Index] = nums[Index];
    }
  }
  return Obj;

}

int kthLargestAdd(KthLargest* obj, int val) {
  int   Index;
  bool  Flag;

  if (val <= obj->Record[obj->Size - 1]) {
    return obj->Record[obj->Size - 1];
  }

  for (Index = obj->Size - 1; Index >= 0; Index--) {
     if (val > obj->Record[Index]) {
       obj->Record[Index + 1] = obj->Record[Index];
     } else {
       obj->Record[Index + 1] = val;
       break;
     }
  }
  if (Index < 0) {
    obj->Record[0] = val;
  }
  return obj->Record[obj->Size - 1];
}

void kthLargestFree(KthLargest* obj) {
  free (obj->Record);
  free (obj);
}
//
// Design a class to find the kth largest element in a stream. Note that it is the kth largest element in the sorted order, not the kth distinct element.
//
// Implement KthLargest class:
//
// KthLargest(int k, int[] nums) Initializes the object with the integer k and the stream of integers nums.
// int add(int val) Appends the integer val to the stream and returns the element representing the kth largest element in the stream.
//
// Runtime: 364 ms
// Memory Usage: 14.5 MB
//
// Example 1:
//
// Input
// ["KthLargest", "add", "add", "add", "add", "add"]
// [[3, [4, 5, 8, 2]], [3], [5], [10], [9], [4]]
// Output
// [null, 4, 5, 5, 8, 8]
//
// Explanation
// KthLargest kthLargest = new KthLargest(3, [4, 5, 8, 2]);
// kthLargest.add(3);   // return 4
// kthLargest.add(5);   // return 5
// kthLargest.add(10);  // return 5
// kthLargest.add(9);   // return 8
// kthLargest.add(4);   // return 8
//
void
main (
  void
  )
{
  int         Nums1[] = {4, 5, 8, 2};
  KthLargest  *Obj;

  Obj = kthLargestCreate (3, Nums1, 4);
//  PrintArray (Obj->Record, Obj->Size);
  printf ("The value is %d\n", kthLargestAdd (Obj, 3));
//  PrintArray (Obj->Record, Obj->Size);
  printf ("The value is %d\n", kthLargestAdd (Obj, 5));
//  PrintArray (Obj->Record, Obj->Size);
  printf ("The value is %d\n", kthLargestAdd (Obj, 10));
//  PrintArray (Obj->Record, Obj->Size);
  printf ("The value is %d\n", kthLargestAdd (Obj, 9));
//  PrintArray (Obj->Record, Obj->Size);
  printf ("The value is %d\n", kthLargestAdd (Obj, 4));
//  PrintArray (Obj->Record, Obj->Size);

}


