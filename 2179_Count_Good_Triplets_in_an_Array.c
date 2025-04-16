#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#if 0
//
// Refer to https://leetcode.com/problems/count-good-triplets-in-an-array/solutions/1783205/python-explanation-with-pictures-o-n-logn-time/?envType=daily-question&envId=2025-04-15
//
//
// You are given two 0-indexed arrays nums1 and nums2 of length n,
// both of which are permutations of [0, 1, ..., n - 1].
//
// A good triplet is a set of 3 distinct values which are present in increasing
// order by position both in nums1 and nums2. In other words, if we consider pos1v
// as the index of the value v in nums1 and pos2v as the index of the value v in
// nums2, then a good triplet will be a set (x, y, z) where 0 <= x, y, z <= n - 1,
// such that pos1x < pos1y < pos1z and pos2x < pos2y < pos2z.
//
// Return the total number of good triplets.
//
// Constraints:
//
// n == nums1.length == nums2.length
// 3 <= n <= 10^5
// 0 <= nums1[i], nums2[i] <= n - 1
// nums1 and nums2 are permutations of [0, 1, ..., n - 1].
//
long long goodTriplets(int* nums1, int nums1Size, int* nums2, int nums2Size) {
  long long Result;
  int       *PosNum2;
  int       *PreNum1;
  int       *SufNum1;
  int       Index1;
  int       Index2;

  //
  // Time Limit Exceeded
  //
  PosNum2 = calloc (nums1Size, sizeof (int));
  PreNum1 = calloc (nums1Size, sizeof (int));
  SufNum1 = calloc (nums1Size, sizeof (int));

  //
  // Fill Num2 Index to PosNum2
  //
  for (Index1 = 0; Index1 < nums1Size; Index1++) {
    for (Index2 = 0; Index2 < nums2Size; Index2++) {
      if (nums1[Index1] == nums2[Index2]) {
        PosNum2[Index1] = Index2;
        break;
      }
    }
  }
  //
  // Fill PreNum1
  //
  for (Index1 = 1; Index1 < nums1Size - 1; Index1++) {
    for (Index2 = Index1 - 1; Index2 >= 0; Index2--) {
      if (PosNum2[Index1] > PosNum2[Index2]) {
        PreNum1[Index1]++;
      }
    }
  }

  //
  // Fill SufNum1
  //
  for (Index1 = 1; Index1 < nums1Size - 1; Index1++) {
    for (Index2 = Index1 + 1; Index2 < nums1Size; Index2++) {
      if (PosNum2[Index1] < PosNum2[Index2]) {
        SufNum1[Index1]++;
      }
    }
  }
  //
  // Calculate results.
  //
  Result = 0;
  for (Index1 = 1; Index1 < nums1Size - 1; Index1++) {
    Result += ((long long)PreNum1[Index1] * (long long)SufNum1[Index1]);
    printf ("LeftSmall is %d and RightLarge is %d\n", PreNum1[Index1], SufNum1[Index1]);
  }

  return Result;
}
#endif

#if 1
int GetSum (int *Array, int Index) {
  int Sum = 0;

  Index++;
  while (Index > 0) {
    Sum +=  Array[Index];
    Index -= (Index & -Index);
  }
  return Sum;
}

void InitItem (int *Array, int ArraySize, int Index, int Value) {
  Index++;
  while (Index <= ArraySize) {
    Array[Index] += Value;
    //
    // a Trick to extract the lowest set bit of Index;
    // Index & -Index == Index & (~Index + 1)
    //
    Index += (Index & -Index);
  }
}

//
// Refer to https://leetcode.com/problems/count-good-triplets-in-an-array/solutions/1783205/python-explanation-with-pictures-o-n-logn-time/?envType=daily-question&envId=2025-04-15
//
//
// You are given two 0-indexed arrays nums1 and nums2 of length n,
// both of which are permutations of [0, 1, ..., n - 1].
//
// A good triplet is a set of 3 distinct values which are present in increasing
// order by position both in nums1 and nums2. In other words, if we consider pos1v
// as the index of the value v in nums1 and pos2v as the index of the value v in
// nums2, then a good triplet will be a set (x, y, z) where 0 <= x, y, z <= n - 1,
// such that pos1x < pos1y < pos1z and pos2x < pos2y < pos2z.
//
// Return the total number of good triplets.
//
// Constraints:
//
// n == nums1.length == nums2.length
// 3 <= n <= 10^5
// 0 <= nums1[i], nums2[i] <= n - 1
// nums1 and nums2 are permutations of [0, 1, ..., n - 1].
//
// Runtime  16    ms   Beats  50.00%
// Memory   18.05 MB   Beats  100.00%
//

long long goodTriplets(int* nums1, int nums1Size, int* nums2, int nums2Size) {
  long long Result;
  int       *PosNum2;
  int       *BIT;
  int       Index;
  int       Mid;
  int       LeftSmall;
  int       RightLarge;

  PosNum2 = calloc (nums1Size, sizeof (int));
  BIT     = calloc (nums1Size + 1, sizeof (int));
  //
  // Initialize the position of nums2.
  //
  for (Index = 0; Index < nums1Size; Index++) {
    PosNum2[nums2[Index]] = Index;
  }
  //
  // 1. Using binary index tree to get LeftSmall.
  // 2. Calculate RightLarge from LeftSmall
  // 3. Get result by LeftSmall * RightLarge
  //
  Result = 0;
  for (Index = 0; Index < nums1Size - 1; Index++) {
    Mid = PosNum2[nums1[Index]];
    LeftSmall = GetSum (BIT, Mid);
    //
    // In the middle, We have all nums1Size - 1 (not include middle) members.
    // some are larger than middle and some are smaller than middle.
    // Now, we know:
    // LeftSmall          -> we have index members and only LeftSmall members is smaller than nums1[Index] (Mid Index).
    // Index - LeftSmall  -> we have index members and only Index - LeftSmall members is larger than than nums1[Index](Mid Index).
    // Now, we are in Mid index. We have nums1Size - 1 - Mid possible members. But we already found (Index - LeftSmall) larger than
    // in left. Therefore, we can use "nums1Size - 1 - Mid - (Index - LeftSmall)" to get RightLarge.
    //
    RightLarge = nums1Size - 1 - Mid - (Index - LeftSmall);
    Result += (long long)LeftSmall * (long long)RightLarge;
    InitItem (BIT, nums1Size, Mid, 1);
  }
  free (PosNum2);
  free (BIT);
  return Result;
}
#endif
int
main (
  void
  )
{
  long long   Result;
  int         LogsA1[4] =   {2,0,1,3};
  int         LogsB1[4] =   {0,1,2,3};
  int         LogsA2[5] =   {4,0,1,3,2};
  int         LogsB2[5] =   {4,1,0,2,3};

  //
  //Example 1:
  //
  //Input: nums1 = [2,0,1,3], nums2 = [0,1,2,3]
  //Output: 1
  //Explanation:
  //There are 4 triplets (x,y,z) such that pos1x < pos1y < pos1z. They are (2,0,1), (2,0,3), (2,1,3), and (0,1,3).
  //Out of those triplets, only the triplet (0,1,3) satisfies pos2x < pos2y < pos2z. Hence, there is only 1 good triplet.
  //Example 2:
  //
  //Input: nums1 = [4,0,1,3,2], nums2 = [4,1,0,2,3]
  //Output: 4
  //Explanation: The 4 good triplets are (4,0,3), (4,0,2), (4,1,3), and (4,1,2).
  //
  printf ("\n\n");

  Result = goodTriplets (LogsA1, sizeof (LogsA1) / sizeof (int), LogsB1, sizeof (LogsB1) / sizeof (int));
  if (Result == 1) {
    printf ("The goodTriplets is 1 and result is passed.\n");
  } else {
    printf ("The goodTriplets is 1 but the result is %lld so it is failed.\n", Result);
  }

  Result = goodTriplets (LogsA2, sizeof (LogsA2) / sizeof (int), LogsB2, sizeof (LogsB2) / sizeof (int));
  if (Result == 4) {
    printf ("The goodTriplets is 4 and result is passed.\n");
  } else {
    printf ("The goodTriplets is 4 but the result is %lld so it is failed.\n", Result);
  }

}