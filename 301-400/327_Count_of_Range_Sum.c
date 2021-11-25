#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

void Merge (long long *Sums, int Start, int End, long long *Tmp, int *Count, int Lower, int Upper) {
  int  Mid;
  int  Left;
  int  Right;
  int  Low;
  int  High;
  int  Index;

  Mid = (Start + End) / 2;
  Low   = Mid + 1;
  High  = Mid + 1;
  Right = Mid + 1;
  Index = Start;

  for (Left = Start; Left <= Mid; Left++) {

    while (Low <= End && Sums[Low] - Sums[Left] < Lower) {
      Low++;
    }
    while (High <= End && Sums[High] - Sums[Left] <= Upper) {
      High++;
    }
    while (Right <= End && Sums[Right] < Sums[Left]) {
      Tmp[Index++] = Sums[Right++];
    }
    Tmp[Index++] = Sums[Left];
//    printf ("Before adding....%d Start is %d and End is %d\n", *Count, Start, End);
    *Count += (High - Low);
//    printf ("After adding....%d Start is %d and End is %d\n", *Count, Start, End);
  }
  while (Right <= End) {
    Tmp[Index++] = Sums[Right++];
  }

  for (Index = Start; Index <= End; Index++) {
    Sums[Index] = Tmp[Index];
  }
}

int MergeSortAndCount (long long  *Sums, int Start, int End, long long *Tmp, int Lower, int Upper) {
  int  Count;
  int  Mid;

  if (Start >= End) {
    return 0;
  }
  Count = 0;
  Mid   = (Start + End) / 2;
  Count = MergeSortAndCount (Sums, Start,   Mid, Tmp, Lower, Upper) +
          MergeSortAndCount (Sums, Mid + 1, End, Tmp, Lower, Upper);

  Merge (Sums, Start, End, Tmp, &Count, Lower, Upper);
  return Count;
}

//
// Given an integer array nums and two integers lower and upper, return the number of
// range sums that lie in [lower, upper] inclusive.
//
// Range sum S(i, j) is defined as the sum of the elements in nums between indices i and j
// inclusive, where i <= j.
//
// Input: nums = [-2,5,-1], lower = -2, upper = 2
// Output: 3
// Explanation: The three ranges are: [0,0], [2,2], and [0,2] and their respective sums are: -2, -1, 2.
//
// Input: nums = [0], lower = 0, upper = 0
// Output: 1
//
// Runtime: 348 ms
// Memory Usage: 23 MB
//
int countRangeSum(int* nums, int numsSize, int lower, int upper){
  long long     *Sums;
  long long     *Tmp;
  int           Index;
  int           Count;

  //
  // The idea is calculating all of the accumulate array first and then
  // we can calculate the amount in standard merger sort algorithm.
  // ex: [-2, 5, - 1] -> [0, -2, 3, 2] sort to [-2, 0, 2, 3]
  // 1.  [0, -2]  -> Count 1 sort to [-2, 0]
  // 2.  [3, 2]   -> Count 1, sort to [2, 3]
  // 3   [-2, 0, 2, 3] Count 3 ( 2 + 1) sort to [-2, 0, 2, 3]
  //
  // Adding count while merging two array to prevent from calculating
  // multiple times.
  //
  Sums = (long long *) calloc (numsSize + 1, sizeof (long long));
  Tmp = (long long *) malloc ((numsSize + 1) * sizeof (long long));



  Sums[0] = 0;
  for (Index = 1; Index <= numsSize; Index++) {
    Sums[Index] = Sums[Index - 1] + nums[Index - 1];
  }

  Count = MergeSortAndCount (Sums, 0, numsSize, Tmp, lower, upper);
  free (Sums);
  free (Tmp);

  return Count;
}

int
main (
  void
  )
{
  int  Nums1[3] = {-2, 5, -1};
  int  Nums2[1] = {0};


  printf ("The count of range sum is %d\n", countRangeSum(Nums1, 3, -2 , 2));
  printf ("The count of range sum is %d\n", countRangeSum(Nums2, 1, 0 , 0));
}








