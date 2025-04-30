#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "uthash.h"

typedef struct {
  int   Value;
  int   Cnt;
} PAIR;

int Cmp(const void *a, const void *b)
{
 return *(int *)a - *(int *)b;
}
//
// Given an array of integers nums and a positive integer k, check whether it is possible to divide this array into sets of k consecutive numbers.
//
// Return true if it is possible. Otherwise, return false.
//
// Constraints:
//
// 1 <= k <= nums.length <= 10^5
// 1 <= nums[i] <= 10^9
// Runtime  39     ms  Beats -%
// Memory   17.86  MB  Beats -%
//
//
bool isPossibleDivide(int* nums, int numsSize, int k) {
  int   Index;
  PAIR   *Record;
  int   Cnt;
  int   Start;
  int   End;
  int  Freq;

  if (numsSize % k != 0) {
    return false;
  }
  //
  // sort from small to large.
  //
  qsort (nums, numsSize, sizeof (int), Cmp);

  //
  // Recrod the informtion to value - cnt information.
  //
  Record = calloc (numsSize, sizeof (PAIR));
  Record[0].Value = nums[0];
  Record[0].Cnt   = 1;
  Cnt = 1;

  for (Index = 1; Index < numsSize; Index++) {
    if (nums[Index] == nums[Index - 1]) {
      Record[Cnt - 1].Cnt++;
    } else {
      Record[Cnt].Value = nums[Index];
      Record[Cnt].Cnt   = 1;
      Cnt++;
    }
  }
  //
  // Check the information to make sure all of the sets are consecutive numbers
  //
  Start = 0;
  for (Index = 0; Index < numsSize / k; Index += Freq) {
    while (Record[Start].Cnt == 0) {
      Start++;
    }
    Freq = Record[Start].Cnt;
    Record[Start].Cnt = 0;
    for (End = Start + 1; End < Start + k ; End++) {
      if (Record[End].Cnt < Freq || Record[End].Value - Record[End - 1].Value != 1) {
        return false;
      }
      Record[End].Cnt -= Freq;
    }
  }

  return true;
}

int
main (
  void
  )
{
  bool        Result;
  int         Logs1[8] =   {1,2,3,3,4,4,5,6};
  int         Logs2[12] =   {3,2,1,2,3,4,3,4,5,9,10,11};
  int         Logs3[4] =   {1,2,3,4};
  //
  // Example 1:
  //
  // Input: nums = [1,2,3,3,4,4,5,6], k = 4
  // Output: true
  // Explanation: Array can be divided into [1,2,3,4] and [3,4,5,6].
  // Example 2:
  //
  // Input: nums = [3,2,1,2,3,4,3,4,5,9,10,11], k = 3
  // Output: true
  // Explanation: Array can be divided into [1,2,3] , [2,3,4] , [3,4,5] and [9,10,11].
  // Example 3:
  //
  // Input: nums = [1,2,3,4], k = 3
  // Output: false
  // Explanation: Each array should be divided in subarrays of size 3.
  //
  printf ("\n\n");

  Result = isPossibleDivide (Logs1, sizeof (Logs1) / sizeof (int), 4);
  if (Result) {
    printf ("The isPossibleDivide is TRUE and result is passed.\n");
  } else {
    printf ("The isPossibleDivide is TRUE but the result is FALSE so it is failed.\n");
  }

  Result = isPossibleDivide (Logs2, sizeof (Logs2) / sizeof (int), 3);
  if (Result) {
    printf ("The isPossibleDivide is TRUE and result is passed.\n");
  } else {
    printf ("The isPossibleDivide is TRUE but the result is FALSE so it is failed.\n");
  }

  Result = isPossibleDivide (Logs3, sizeof (Logs3) / sizeof (int), 3);
  if (!Result) {
    printf ("The isPossibleDivide is FALSE and result is passed.\n");
  } else {
    printf ("The isPossibleDivide is FALSE but the result is TRUE so it is failed.\n");
  }
}