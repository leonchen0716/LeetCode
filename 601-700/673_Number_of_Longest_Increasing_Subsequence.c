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
//
// Given an integer array nums, return the number of longest increasing subsequences.
//
// Notice that the sequence has to be strictly increasing.
//
// Runtime: 86 ms
// Memory Usage: 6.4 MB
//
int findNumberOfLIS(int* nums, int numsSize){
  int   *Len;
  int   *Cnt;
  int   Res;
  int   MaxLen;
  int   End;
  int   Start;

  Len = malloc (numsSize * sizeof (int));
  Cnt = malloc (numsSize * sizeof (int));
  MaxLen = 0;
  Res    = 0;
  for (End = 0; End < numsSize; End++) {
    Len[End] = 1;
    Cnt[End] = 1;
    for (Start = 0; Start < End; Start++) {
      if (nums[End] <= nums[Start]) {
        continue;
      }
      if (Len[End] == Len[Start] + 1) {
        Cnt[End] += Cnt[Start];
      } else if (Len[End] < Len[Start] + 1) {
        Len[End] = Len[Start] + 1;
        Cnt[End] = Cnt[Start];
      }
    }
    if (MaxLen == Len[End]) {
      Res += Cnt[End];
    }
    if (MaxLen < Len[End]) {
      MaxLen = Len[End];
      Res = Cnt[End];
    }
  }
  free (Len);
  free (Cnt);

  return Res;
}
//
// Example 1:
// Input: nums = [1,3,5,4,7]
// Output: 2
// Explanation: The two longest increasing subsequences are [1, 3, 4, 7] and [1, 3, 5, 7].
//
// Example 2:
// Input: nums = [2,2,2,2,2]
// Output: 5
// Explanation: The length of longest continuous increasing subsequence is 1, and there are 5 subsequences' length is 1, so output 5.
//
void
main (
  void
  )
{
  int Nums1[] = {1,3,5,4,7};
  int Nums2[] = {2,2,2,2,2};
  int Nums3[] = {1, 3, 5, 7};

  printf ("findNumberOfLIS is %d\n", findNumberOfLIS (Nums1, 5));
  printf ("findNumberOfLIS is %d\n", findNumberOfLIS (Nums2, 5));

}


