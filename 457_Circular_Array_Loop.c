#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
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

bool IsMatch (int *Buffer) {
  int  Index;

  for (Index = 'a'; Index <= 'z'; Index++) {
    if (Buffer[Index] != 0) {
      return false;
    }
  }
  return true;
}
//
// You are playing a game involving a circular array of non-zero integers nums. Each nums[i]
// denotes the number of indices forward/backward you must move if you are located at index i:
//
// If nums[i] is positive, move nums[i] steps forward, and
// If nums[i] is negative, move nums[i] steps backward.
// Since the array is circular, you may assume that moving forward from the last element puts
// you on the first element, and moving backwards from the first element puts you on the last
// element.
//
// A cycle in the array consists of a sequence of indices seq of length k where:
//
// Following the movement rules above results in the repeating index sequence
// seq[0] -> seq[1] -> ... -> seq[k - 1] -> seq[0] -> ...
// Every nums[seq[j]] is either all positive or all negative.
// k > 1
// Return true if there is a cycle in nums, or false otherwise.
//
bool circularArrayLoop(int* nums, int numsSize){
  char  Circular;
  int  Index;
  char *Record;
  int  Start;
  int  Cur;
  int  Next;
  int  Len;

  Record = malloc (numsSize * sizeof (char));

  for (Index = 0; Index < numsSize; Index++) {
    memset (Record, 0, numsSize);
    Start       = Index;
    Cur         = Index;
    Circular    = 0;
    Record[Cur] = 1;
    Len = 1;
    while (true) {
      Next = Cur + nums[Cur];
//      printf ("Next is %d\n", Next);
      if (Next >= numsSize) {
        Next %= numsSize;
        Circular++;
      } else if (Next < 0) {
        Next = (Next % numsSize);
        if (Next != 0) {
          Next += numsSize;
        }
        Circular--;
      }
      if ((nums[Cur] < 0 &&  nums[Next] > 0) ||
          (nums[Cur] > 0 &&  nums[Next] < 0)){
        break;
      }
      if (Next == Start && Circular != 0) {
        if (Len != 1) {
          free (Record);
          return true;
        } else {
          break;
        }
      }
      Len++;
      if (Record[Next] != 0) {
        break;
      }
      Record[Next] = 1;
      Cur = Next;
    }
  }
  free (Record);
  return false;
}
//
// Example 1:
//
// Input: nums = [2,-1,1,2,2]
// Output: true
// Explanation:
// There is a cycle from index 0 -> 2 -> 3 -> 0 -> ...
// The cycle's length is 3.
// Example 2:
//
// Input: nums = [-1,2]
// Output: false
// Explanation:
// The sequence from index 1 -> 1 -> 1 -> ... is not a cycle because the sequence's length is 1.
// By definition the sequence's length must be strictly greater than 1 to be a cycle.
// Example 3:
//
// Input: nums = [-2,1,-1,-2,-2]
// Output: false
// Explanation:
// The sequence from index 1 -> 2 -> 1 -> ... is not a cycle because nums[1] is positive, but nums[2] is negative.
// Every nums[seq[j]] must be either all positive or all negative.
//
void
main (
  void
  )
{
  int Nums1[5] = {2,-1,1,2,2};
  int Nums2[2] = {-1,2};
  int Nums3[5] = {-2,1,-1,-2,-2};
  int Nums4[3] = {1, 1, 2};
  int Nums5[4] = {1, 2, 2, -1};
  int Nums6[1] = {-1};
  printf ("circularArrayLoop is true ? %d\n", circularArrayLoop (Nums1, 5));
  printf ("circularArrayLoop is true ? %d\n", circularArrayLoop (Nums2, 2));
  printf ("circularArrayLoop is true ? %d\n", circularArrayLoop (Nums3, 5));
  printf ("circularArrayLoop is true ? %d\n", circularArrayLoop (Nums4, 3));
  printf ("circularArrayLoop is true ? %d\n", circularArrayLoop (Nums5, 4));
  printf ("circularArrayLoop is true ? %d\n", circularArrayLoop (Nums6, 1));
}
