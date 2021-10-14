#include <stdio.h>
#include <stdbool.h>

typedef struct {
  bool  Visible;
  int   Min;
  int   Max;
} BUCKET;

//
// Given an integer array nums, return the maximum difference between two successive
// elements in its sorted form. If the array contains less than two elements, return 0.
//
// You must write an algorithm that runs in linear time and uses linear extra space.
//
// Input: nums = [3,6,9,1]
// Output: 3
//
// Input: nums = [10]
// Output: 0
//
int maximumGap(int* nums, int numsSize){
  int        Min;
  int        Max;
  int        Index;
  int        AverageGap;
  int        BucketCount;
  BUCKET     *Buckets;
  int        Offset;
  int        MaxGap;
  int        PreMax;
  int        Gap;

  if (numsSize == 1) {
    return 0;
  }
  if (numsSize == 2) {
    if (nums[0] > nums[1]) {
      return nums[0] - nums[1];
    } else {
      return nums[1] - nums[0];
    }
  }
  //
  // You must write an algorithm that runs in linear time and uses linear extra space.
  // According to the restricton, we cannot use quick sort to sort the list because it
  // is O (n log n) time not O (n) time.  Also cannot use bucket sort algorithm, because it need use
  // max value count * sizeof (int). it is not linear extra space.
  // Is it possible to reduce the bucket count ? It should be possible.
  // We want to find the maximum difference between two successive elements in its sorted form.
  // The average gap should be (max - min) / (numsSize - 1). Therefore the maximum gap must be
  // larager or eqaul to (max - min) / (numsSize - 1) = AverageGap. We can set the bucket count to
  // (max - min) / AverageGap + 1 = BucketCount. Therefore, the maximum gap must in the different
  // BUCKET.
  //
  Min = nums[0];
  Max = nums[0];

  for (Index = 1; Index < numsSize; Index++) {
    if (Min > nums[Index]) {
      Min = nums[Index];
    }
    if (Max < nums[Index]) {
      Max = nums[Index];
    }
  }
  //
  // return as early as possible to return 0  if all of the items are the same.
  //
  if (Max == Min) {
    return 0;
  }
//  printf ("The max value is %d and min value is %d\n", Max, Min);
  //
  // Need handle the AverageGap is 0 case.
  //
  AverageGap  = (Max - Min) / (numsSize - 1);
  if (AverageGap == 0) {
    AverageGap = 1;
  }
  BucketCount = (Max - Min) / AverageGap + 1;
//  printf("The AverageGap is %d and BucketCount is %d\n", AverageGap, BucketCount);

  Buckets = (BUCKET *)calloc (BucketCount, sizeof (BUCKET));
  for (Index = 0; Index < numsSize; Index++) {
    Offset = (nums[Index] - Min) / AverageGap;
    if (!Buckets[Offset].Visible) {
      Buckets[Offset].Visible = true;
      Buckets[Offset].Min = nums[Index];
      Buckets[Offset].Max = nums[Index];
    } else {
      if (nums[Index] < Buckets[Offset].Min) {
        Buckets[Offset].Min = nums[Index];
      }
      if (nums[Index] > Buckets[Offset].Max) {
        Buckets[Offset].Max = nums[Index];
      }
    }
  }
  MaxGap = AverageGap;
  PreMax = Buckets[0].Max;
  for (Index = 1; Index < BucketCount; Index ++) {
    if (Buckets[Index].Visible) {
      Gap = Buckets[Index].Min - PreMax;
      if (Gap > MaxGap) {
        MaxGap = Gap;
      }
      PreMax = Buckets[Index].Max;
    }
  }

  free (Buckets);
  return MaxGap;
}

void
main (
  void
  )
{
  int nums[4] = {3,6,9,1};
  int nums1[1] = {10};
  int nums2[2] = {3, 9};

  int nums3[5] = {9999, 38432, 898888, 34, 9};

  int nums4[10] = {1,1,1,1,1,5,5,5,5,5};

  printf ("The maximum Gap is %d\n", maximumGap (nums, 4));
  printf ("The maximum Gap is %d\n", maximumGap (nums1, 1));
  printf ("The maximum Gap is %d\n", maximumGap (nums2, 2));
  printf ("The maximum Gap is %d\n", maximumGap (nums3, 5));
  printf ("The maximum Gap is %d\n", maximumGap (nums4, 10));

}
